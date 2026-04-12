#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>

struct sync_ctx g_ctx;

static int __init kernel_hash_init(void) {

  pr_info("init\n");
  reset(&g_ctx);
  spin_lock_init(&g_ctx.slock);
  mutex_init(&g_ctx.mlock);
  sema_init(&g_ctx.sem, 1);

  return SD_OK;
}

static void __exit kernel_hash_exit(void) {

  if (g_ctx.threads) {
    kfree(g_ctx.threads);
    g_ctx.threads = NULL;
  }
  pr_info("exit\n");
}

module_init(kernel_hash_init);
module_exit(kernel_hash_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vlad Koteiko");
MODULE_DESCRIPTION("A modules struck threads");
