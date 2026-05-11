#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>

struct msgpool_ctx g_ctx;

static int __init kernel_msgpool_init(void) {

  int ret;

  pr_info("init\n");

  ret = init_pool(&g_ctx);
  start_timer(&g_ctx);

  return ret;
}

static void __exit kernel_msgpool_exit(void) {

  pr_info("exit\n");

  stop_timer(&g_ctx);
  free_pool(&g_ctx);
}

module_init(kernel_msgpool_init);
module_exit(kernel_msgpool_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vlad Koteiko");
MODULE_DESCRIPTION("A modules struck mempool");
