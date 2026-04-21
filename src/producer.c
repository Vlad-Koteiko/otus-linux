#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"

enum hrtimer_restart producer_cb(struct hrtimer *t) {

  struct pc_ctx *ctx = container_of(t, struct pc_ctx, timer);

  unsigned int val;
  int total;

  total = atomic_read(&ctx->produced) + atomic_read(&ctx->dropped);
  if (total >= ctx->num_events)
    return HRTIMER_NORESTART;

  val = get_random_u32() % 1000;

  if (!kfifo_put(&ctx->fifo, val))
    atomic_inc(&ctx->dropped);
  else
    atomic_inc(&ctx->produced);

  if (ctx->consumer_type == 0)
    tasklet_schedule(&ctx->tasklet);
  else
    queue_work(ctx->wq, &ctx->work);

  hrtimer_forward_now(&ctx->timer, ns_to_ktime(ctx->interval_us * 1000));
  return HRTIMER_RESTART;
}
