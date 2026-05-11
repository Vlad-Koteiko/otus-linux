#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>

extern struct msgpool_ctx g_ctx;

/* ===================== SEND ===================== */

static int param_set_send(const char *val, const struct kernel_param *kp) {
  struct msg *m;
  int ret;

  if (!val)
    return MP_INVALID;

  m = msg_alloc(&g_ctx);
  if (!m)
    return MP_NOMEN;

  strscpy(m->text, val, MSG_TEXT_MAX);
  strreplace(m->text, '\n', '\0');
  m->enqueue_time = ktime_get();
  m->seq = g_ctx.seq_counter++;

  ret = queue_enqueue(&g_ctx, m);
  if (ret) {
    msg_free(&g_ctx, m);
    atomic_inc(&g_ctx.dropped_total);
    return MP_NOMEN;
  }

  atomic_inc(&g_ctx.sent_total);

  return MP_OK;
}

/* ===================== FLUSH ===================== */

static int param_set_flush(const char *val, const struct kernel_param *kp) {
  int v;
  int flushed;

  if (kstrtoint(val, 10, &v))
    return MP_INVALID;

  if (v == 0)
    return MP_INVALID;

  flushed = queue_flush(&g_ctx);
  atomic_add(flushed, &g_ctx.flushed_total);

  pr_info("flushed %d message(s)\n", flushed);

  return MP_OK;
}

/* ===================== INBOX ===================== */

static int param_get_inbox(char *buffer, const struct kernel_param *kp) {
  int len;

  spin_lock(&g_ctx.last_msg_lock);
  len = sprintf(buffer, "%s\n", g_ctx.last_msg);
  spin_unlock(&g_ctx.last_msg_lock);

  return len;
}

/* ===================== STATS ===================== */

static int param_get_stats(char *buffer, const struct kernel_param *kp) {
  const char *alloc = (g_ctx.alloc_type == 0) ? "kmem_cache" : "mempool";

  return sprintf(
      buffer,
      "sent=%d consumed=%d flushed=%d dropped=%d queued=%u alloc=%s "
      "interval_ms=%u\n",
      atomic_read(&g_ctx.sent_total), atomic_read(&g_ctx.consumed_total),
      atomic_read(&g_ctx.flushed_total), atomic_read(&g_ctx.dropped_total),
      g_ctx.queue.count, alloc, g_ctx.interval_ms);
}

static int param_set_uint_range(const char *val,
                                const struct kernel_param *kp) {
  unsigned int tmp;

  if (kstrtouint(val, 10, &tmp)) {
    pr_warn("invalid param\n");
    return MP_INVALID;
  }

  /* alloc_type: 0 = kmem_cache, 1 = mempool */
  if (kp->arg == &g_ctx.alloc_type) {

    if (tmp > 1) {
      pr_warn("alloc_type must be 0 or 1\n");
      return MP_INVALID;
    }

    if (g_ctx.queue.count != 0) {
      pr_warn("queue not empty\n");
      return MP_BUSY;
    }

    g_ctx.alloc_type = tmp;
    pr_info("alloc_type=%u\n", tmp);
  }

  /* pool_min_nr: 1..64 */
  if (kp->arg == &g_ctx.pool_min_nr) {

    if (tmp < 1 || tmp > 64) {
      pr_warn("pool_min_nr must be 1..64\n");
      return MP_INVALID;
    }

    if (g_ctx.alloc_type == 1) {
      pr_warn("cannot change pool while mempool active\n");
      return MP_BUSY;
    }

    g_ctx.pool_min_nr = tmp;
    pr_info("pool_min_nr=%u\n", tmp);
  }

  /* interval_ms: 100..60000 */
  if (kp->arg == &g_ctx.interval_ms) {

    if (tmp < 100 || tmp > 60000) {
      pr_warn("interval_ms must be 100..60000\n");
      return MP_INVALID;
    }

    g_ctx.interval_ms = tmp;

    pr_info("interval_ms=%u\n", tmp);
  }

  return MP_OK;
}

/* ===================== OPS ===================== */
/**/
static const struct kernel_param_ops send_ops = {
    .set = param_set_send,
};

static const struct kernel_param_ops flush_ops = {
    .set = param_set_flush,
};

static const struct kernel_param_ops stats_ops = {
    .get = param_get_stats,
};

static const struct kernel_param_ops inbox_ops = {
    .get = param_get_inbox,
};

static const struct kernel_param_ops uint_ops = {
    .set = param_set_uint_range,
};

/* ===================== REGISTRATION ===================== */

module_param_cb(send, &send_ops, NULL, 0200);
module_param_cb(stats, &stats_ops, NULL, 0444);
module_param_cb(inbox, &inbox_ops, NULL, 0444);
module_param_cb(flush, &flush_ops, NULL, 0200);

module_param_cb(alloc_type, &uint_ops, &g_ctx.alloc_type, 0644);
module_param_cb(pool_min_nr, &uint_ops, &g_ctx.pool_min_nr, 0644);
module_param_cb(interval_ms, &uint_ops, &g_ctx.interval_ms, 0644);
