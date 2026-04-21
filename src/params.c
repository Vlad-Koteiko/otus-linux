#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>

extern struct pc_ctx ctx;

/* ===================== RUN ===================== */

static int param_set_run(const char *val, const struct kernel_param *kp) {

  int v;
  if (kstrtoint(val, 10, &v))
    return PC_INVALID;

  if (v != 1)
    return PC_INVALID;

  if (ctx.running)
    return PC_BUSY;

  ctx.running = 1;

  pr_info("run worker\n");

  kfifo_reset(&ctx.fifo);
  atomic_set(&ctx.produced, 0);
  atomic_set(&ctx.dropped, 0);
  atomic_set(&ctx.consumed, 0);
  ctx.sum = 0;
  ctx.last_value = 0;

  if (ctx.consumer_type == 0) {
    tasklet_init(&ctx.tasklet, tasklet_consumer, (unsigned long)&ctx);
  } else {
    ctx.wq = create_singlethread_workqueue("pc_wq");
    INIT_WORK(&ctx.work, work_consumer);
  }

  hrtimer_start(&ctx.timer, ns_to_ktime(ctx.interval_us * 1000),
                HRTIMER_MODE_REL);

  return PC_OK;
}

static int result_get(char *buffer, const struct kernel_param *kp) {
  int produced = atomic_read(&ctx.produced);
  int consumed = atomic_read(&ctx.consumed);
  int dropped = atomic_read(&ctx.dropped);

  if (consumed < produced) {
    return sprintf(
        buffer,
        "produced=%d consumed=%d dropped=%d consumer=%s warn: lost=%d\n",
        produced, consumed, dropped,
        ctx.consumer_type ? "workqueue" : "tasklet", produced - consumed);
  }

  return sprintf(buffer, "produced=%d consumed=%d dropped=%d consumer=%s ok\n",
                 produced, consumed, dropped,
                 ctx.consumer_type ? "workqueue" : "tasklet");
}

static int stats_get(char *buffer, const struct kernel_param *kp) {
  int consumed = atomic_read(&ctx.consumed);
  u64 avg = consumed ? ctx.sum / consumed : 0;

  return sprintf(
      buffer, "produced=%d consumed=%d dropped=%d sum=%llu last=%u avg=%llu\n",
      atomic_read(&ctx.produced), consumed, atomic_read(&ctx.dropped), ctx.sum,
      ctx.last_value, avg);
}

static int reset_set(const char *val, const struct kernel_param *kp) {
  int v;
  if (kstrtoint(val, 10, &v))
    return PC_INVALID;

  if (v != 1)
    return PC_INVALID;

  hrtimer_cancel(&ctx.timer);
  tasklet_kill(&ctx.tasklet);

  if (ctx.wq) {
    flush_workqueue(ctx.wq);
    destroy_workqueue(ctx.wq);
    ctx.wq = NULL;
  }

  kfifo_reset(&ctx.fifo);

  ctx.running = 0;

  return PC_OK;
}

/* ===================== PARAM VALIDATION ===================== */

static int param_set_uint_range(const char *val,
                                const struct kernel_param *kp) {
  unsigned int tmp;

  if (kstrtouint(val, 10, &tmp)) {
    pr_warn("invalid param");
    return PC_INVALID;
  }

  if (kp->arg == &ctx.fifo_size) {

    if (tmp < 4 || tmp > 1024 || ((tmp & (tmp - 1)) != 0)) {
      pr_warn("invalid param");
      return PC_INVALID;
    }

    ctx.fifo_size = tmp;
    pr_info("param fifo size %d\n", ctx.fifo_size);
  }

  if (kp->arg == &ctx.num_events) {

    if (tmp < 1 || tmp > 50000) {
      pr_warn("invalid param");
      return PC_INVALID;
    }

    ctx.num_events = tmp;
    pr_info("param num events %d\n", ctx.num_events);
  }

  if (kp->arg == &ctx.interval_us) {

    if (tmp < 100 || tmp > 100000) {
      pr_warn("invalid param");
      return PC_INVALID;
    }

    ctx.interval_us = tmp;
    pr_info("param interval us %d\n", ctx.interval_us);
  }

  if (kp->arg == &ctx.consumer_type) {

    if (tmp < 0 || tmp > 1) {
      pr_warn("invalid param");
      return PC_INVALID;
    }

    ctx.consumer_type = tmp;
    pr_info("param consumer type %d\n", ctx.consumer_type);
  }
  return 0;
}

/* ===================== OPS ===================== */

static const struct kernel_param_ops run_ops = {
    .set = param_set_run,
};

static const struct kernel_param_ops result_ops = {
    .get = result_get,
};

static const struct kernel_param_ops stats_ops = {
    .get = stats_get,
};

static const struct kernel_param_ops reset_ops = {
    .set = reset_set,
};

static const struct kernel_param_ops uint_ops = {
    .set = param_set_uint_range,
};

/* ===================== REGISTRATION ===================== */

module_param_cb(run, &run_ops, NULL, 0200);
module_param_cb(result, &result_ops, NULL, 0444);
module_param_cb(stats, &stats_ops, NULL, 0444);
module_param_cb(reset, &reset_ops, NULL, 0200);

module_param_cb(fifo_size, &uint_ops, &ctx.fifo_size, 0644);
module_param_cb(num_events, &uint_ops, &ctx.num_events, 0644);
module_param_cb(interval_us, &uint_ops, &ctx.interval_us, 0644);
module_param_cb(consumer_type, &uint_ops, &ctx.consumer_type, 0644);
