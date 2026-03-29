#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>

struct bucket_search_ctx *ctx;

static int __init kernel_hash_init(void) {

  pr_info("initializing\n");

  int ret;

  ctx = kzalloc(sizeof(*ctx), GFP_KERNEL);
  if (!ctx)
    return BS_NOMEN;

  ctx->array_size = array_size;

  hash_init(ctx->htable);

  ret = build_table(ctx);
  if (ret)
    return ret;

  return BS_OK;
}

static void __exit kernel_hash_exit(void) {

  free_table(ctx);
  kfree(ctx);
  pr_info("unloaded\n");
}

module_init(kernel_hash_init);
module_exit(kernel_hash_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vlad Koteiko");
MODULE_DESCRIPTION("A modules struck hashtable");
