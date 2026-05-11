#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"

static void timer_cb(struct timer_list *t) {
  struct msg *m;

  struct msgpool_ctx *g_ctx = container_of(t, struct msgpool_ctx,consumer_timer);
  
  while ((m = queue_dequeue(g_ctx)) != NULL) {

    s64 ns = ktime_to_ns(ktime_sub(ktime_get(), m->enqueue_time));

    pr_info("msgpool: [%u] %s (%lld ns)\n", m->seq, m->text, ns);

    spin_lock(&g_ctx->last_msg_lock);
    strscpy(g_ctx->last_msg, m->text, MSG_TEXT_MAX);
    spin_unlock(&g_ctx->last_msg_lock);

    msg_free(g_ctx, m);
    atomic_inc(&g_ctx->consumed_total);
  }

  mod_timer(&g_ctx->consumer_timer,
            jiffies + msecs_to_jiffies(g_ctx->interval_ms));
}

void start_timer(struct msgpool_ctx *g_ctx) {

  timer_setup(&g_ctx->consumer_timer, timer_cb, 0);

  mod_timer(&g_ctx->consumer_timer,
            jiffies + msecs_to_jiffies(g_ctx->interval_ms));
}

void stop_timer(struct msgpool_ctx *g_ctx) {

  del_timer_sync(&g_ctx->consumer_timer);

}
