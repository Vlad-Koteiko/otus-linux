
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include <linux/ktime.h>
#include <linux/slab.h>

int worker_fn(void *data) {

  struct worker_args *args = data;
  struct sync_ctx *ctx = args->ctx;

  unsigned int i;

  for (i = 0; i < ctx->iterations; i++) {

    ktime_t t1, t2;
    unsigned long long delta;

    t1 = ktime_get();
    sync_lock(ctx);
    t2 = ktime_get();

    delta = ktime_to_ns(ktime_sub(t2, t1));

    if (delta > WAIT_THRESHOLD_NS) {
      args->wait_time = ktime_add_ns(args->wait_time, delta);
      __sync_fetch_and_add(&ctx->contention_count, 1);
    }

    ctx->shared_counter++;
    sync_unlock(ctx);

    t1 = ktime_get();
    sync_lock(ctx);
    t2 = ktime_get();

    delta = ktime_to_ns(ktime_sub(t2, t1));
    if (delta > WAIT_THRESHOLD_NS) {
      args->wait_time = ktime_add_ns(args->wait_time, delta);
      __sync_fetch_and_add(&ctx->contention_count, 1);
    }

    ctx->shared_counter--;

    sync_unlock(ctx);
  }

  __sync_fetch_and_add(&ctx->total_wait_time, args->wait_time);
  atomic_inc(&ctx->threads_done);

  kfree(args);
  return 0;
}

void reset(struct sync_ctx *g_ctx) {

  g_ctx->shared_counter = 0;
  g_ctx->total_wait_time = 0;
  g_ctx->contention_count = 0;
  g_ctx->last_run_result = 0;
  atomic_set(&g_ctx->threads_done, 0);
}
