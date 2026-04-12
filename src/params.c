#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>

extern struct sync_ctx g_ctx;

/* ===================== RUN ===================== */

static int param_set_run(const char *val, const struct kernel_param *kp) {
  unsigned long v;
  int i;

  pr_info("run threads \n");

  if (kstrtoul(val, 10, &v)) {
    pr_warn("Incorrect parameter/");
    return SD_INVALID;
  }

  if (v != 1)
    return SD_INVALID;

  if (atomic_read(&g_ctx.threads_done) != g_ctx.num_threads &&
      atomic_read(&g_ctx.threads_done) != 0)
    return SD_BUSY;

  g_ctx.threads = kmalloc_array(g_ctx.num_threads, sizeof(struct task_struct *),
                                GFP_KERNEL);

  if (!g_ctx.threads)
    return SD_NOMEN;

  for (i = 0; i < g_ctx.num_threads; i++) {
    struct worker_args *args;

    args = kmalloc(sizeof(*args), GFP_KERNEL);
    if (args == 0)
      return SD_NOMEN;

    args->ctx = &g_ctx;
    args->thread_id = i;
    args->wait_time = 0;

    g_ctx.threads[i] = kthread_create(worker_fn, args, "worker_%d\n", i);

    if (IS_ERR(g_ctx.threads[i]))
      return SD_NOMEN;

    wake_up_process(g_ctx.threads[i]);
  }

  while (atomic_read(&g_ctx.threads_done) < g_ctx.num_threads)
    schedule();

  return SD_OK;
}

/* ===================== RESULT ===================== */

static int param_get_result(char *buffer, const struct kernel_param *kp) {
  const char *lock_name = (g_ctx.lock_type == 0)   ? "spinlock"
                          : (g_ctx.lock_type == 1) ? "mutex"
                                                   : "semaphore";

  return sprintf(buffer, "counter=%lld threads=%u iterations=%u lock=%s %s\n",
                 g_ctx.shared_counter, g_ctx.num_threads, g_ctx.iterations,
                 lock_name, (g_ctx.shared_counter == 0) ? "ok" : "race");
}

/* ===================== STATS ===================== */

static int param_get_stats(char *buffer, const struct kernel_param *kp) {
  unsigned long long total = ktime_to_ns(g_ctx.total_wait_time);
  unsigned int avg = total / g_ctx.contention_count;

  return sprintf(buffer, "contention=%u total_wait_ns=%lld avg_wait_ns=%u\n",
                 g_ctx.contention_count, total, avg);
}

/* ===================== RESET ===================== */

static int param_set_reset(const char *val, const struct kernel_param *kp) {
  unsigned long v;

  if (kstrtoul(val, 10, &v))
    return SD_INVALID;

  if (!v)
    return SD_INVALID;

  if (atomic_read(&g_ctx.threads_done) != g_ctx.num_threads &&
      atomic_read(&g_ctx.threads_done) != 0)
    return SD_BUSY;

  reset(&g_ctx);

  if (g_ctx.threads) {
    kfree(g_ctx.threads);
    g_ctx.threads = NULL;
  }
  return SD_OK;
}

/* ===================== PARAM VALIDATION ===================== */

static int param_set_uint_range(const char *val,
                                const struct kernel_param *kp) {
  unsigned int tmp;

  if (kstrtouint(val, 10, &tmp)) {
    pr_warn("invalid param");
    return SD_INVALID;
  }

  if (kp->arg == &g_ctx.num_threads) {
    if (tmp < 1 || tmp > 32) {
      pr_warn("invalid param");
      return SD_INVALID;
    }
    g_ctx.num_threads = tmp;
    pr_info("param num_threads %d\n", g_ctx.num_threads);
  }

  if (kp->arg == &g_ctx.iterations) {
    if (tmp < 1 || tmp > 1000000) {
      pr_warn("invalid param");
      return SD_INVALID;
    }
    g_ctx.iterations = tmp;
    pr_info("param iterations %d\n", g_ctx.iterations);
  }

  if (kp->arg == &g_ctx.lock_type) {
    if (tmp > 2) {
      pr_warn("invalid param");
      return SD_INVALID;
    }
    g_ctx.lock_type = tmp;
    pr_info("param lock_type %d\n", g_ctx.lock_type);
  }

  return 0;
}

/* ===================== OPS ===================== */

static const struct kernel_param_ops run_ops = {
    .set = param_set_run,
};

static const struct kernel_param_ops result_ops = {
    .get = param_get_result,
};

static const struct kernel_param_ops stats_ops = {
    .get = param_get_stats,
};

static const struct kernel_param_ops reset_ops = {
    .set = param_set_reset,
};

static const struct kernel_param_ops uint_ops = {
    .set = param_set_uint_range,
};

/* ===================== REGISTRATION ===================== */

module_param_cb(run, &run_ops, NULL, 0200);
module_param_cb(result, &result_ops, NULL, 0444);
module_param_cb(stats, &stats_ops, NULL, 0444);
module_param_cb(reset, &reset_ops, NULL, 0200);

module_param_cb(num_threads, &uint_ops, &g_ctx.num_threads, 0644);
module_param_cb(iterations, &uint_ops, &g_ctx.iterations, 0644);
module_param_cb(lock_type, &uint_ops, &g_ctx.lock_type, 0644);
