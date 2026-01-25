#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "params.h"
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>

static int __init m_init(void) {

  int ret;
  pr_info("init \n");
  ret = fifo_init(100);

  if (ret) {
    pr_err("fifo failed init");
  }

  return 0;
}

static void __exit m_exit(void) {
  fifo_free();
  pr_info("exit \n");
}

module_init(m_init);
module_exit(m_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vlad Koteiko");
MODULE_DESCRIPTION("A modules struck stack");
