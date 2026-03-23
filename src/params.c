#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/errno.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include "timer.h"

static int time_out(const char *val, const struct kernel_param *kp) {
  unsigned long long size;

  if (kstrtoull(val, 10, &size))
          return -EINVAL;

  set_time_out(size);

  pr_info("set time out %llu sec \n", size);
  
  return 0;
}

module_param_cb(time_out, &(struct kernel_param_ops){.set = time_out}, NULL,
                0200);
