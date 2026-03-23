#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "timer.h"
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>

static int __init init_timer(void) {

  pr_info("init timer\n");

  if (start()) {
    pr_err("Failed init timer\n");
    return -1;
  }

  return 0;
}

static void __exit exit_timer(void) {
  pr_info("exit timer\n");
  if (stop()) {
    pr_err("Free timer");
  }
}

module_init(init_timer);
module_exit(exit_timer);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vlad Koteiko");
MODULE_DESCRIPTION("A modules timer");
