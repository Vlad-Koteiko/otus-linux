#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>

struct pc_ctx ctx;

static int __init kernel_workqueue_init(void) {

  int ret;

  pr_info("init\n");

  atomic_set(&ctx.produced, 0);
  atomic_set(&ctx.dropped, 0);
  atomic_set(&ctx.consumed, 0);

  mutex_init(&ctx.stats_lock);
  ret = kfifo_alloc(&ctx.fifo, ctx.fifo_size, GFP_KERNEL);

  if (ret)
    return PC_INVALID;

  hrtimer_init(&ctx.timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
  ctx.timer.function = producer_cb;

  return PC_OK;
}

static void __exit kernel_workqueue_exit(void) {

  pr_info("exit\n");

  hrtimer_cancel(&ctx.timer);
  tasklet_kill(&ctx.tasklet);

  if (ctx.wq) {
    flush_workqueue(ctx.wq);
    destroy_workqueue(ctx.wq);
  }

  kfifo_free(&ctx.fifo);
}

module_init(kernel_workqueue_init);
module_exit(kernel_workqueue_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vlad Koteiko");
MODULE_DESCRIPTION("A modules struck workqueue");
