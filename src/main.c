#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "../inc/kernel_stack.h"

static int __init m_init(void) {

  int ret;
  pr_info("init \n");
  ret = stack_sysfs_init();
  if (ret)
    return ret;

  return 0;
}

static void __exit m_exit(void) {
  pr_info("exit \n");
  stack_sysfs_exit();
}

module_init(m_init);
module_exit(m_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vlad Koteiko");
MODULE_DESCRIPTION("A modules struck stack");
