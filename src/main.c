#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "allocator.h"
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>

static int __init kernel_alloc_init(void) {
  pr_info("initializing\n");

  if (allocator_init() != ALLOC_OK) {
    pr_info("initialization failed\n");
    return -ENOMEM;
  }

  pr_info("initialized successfully\n");
  return 0;
}

static void __exit kernel_alloc_exit(void) {
  allocator_cleanup();
  pr_info("unloaded\n");
}

module_init(kernel_alloc_init);
module_exit(kernel_alloc_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vlad Koteiko");
MODULE_DESCRIPTION("A modules struck bitmap");
