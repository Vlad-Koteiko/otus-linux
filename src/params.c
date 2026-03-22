#include "allocator.h"
#include <linux/errno.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>

static int param_alloc_set(const char *val, const struct kernel_param *kp) {
  unsigned long long size;
  void *ptr;

  if (kstrtoull(val, 10, &size))
    return -EINVAL;

  ptr = allocator_alloc(size);
  if (!ptr)
    return -ENOMEM;

  pr_info("allocated %llu bytes at %px\n", size, ptr);
  return 0;
}

static int param_free_set(const char *val, const struct kernel_param *kp) {
  unsigned long addr;

  if (kstrtoul(val, 16, &addr))
    return -EINVAL;

  if (allocator_free((void *)addr) != ALLOC_OK)
    return -EINVAL;

  pr_info("freed memory at %px\n", (void *)addr);
  return 0;
}

static int param_stats_get(char *buffer, const struct kernel_param *kp) {
  struct stats_info stats = allocator_get_stats();

  return sprintf(buffer,
                 "Total: %zu KB | Free: %zu KB | Allocated: %zu KB | "
                 "Fragmentation: %zu%%\n",
                 stats.total_memory / 1024, stats.free_memory / 1024,
                 stats.allocated_memory / 1024, stats.fragmentation_percent);
}

module_param_cb(alloc, &(struct kernel_param_ops){.set = param_alloc_set}, NULL,
                0200);

module_param_cb(free, &(struct kernel_param_ops){.set = param_free_set}, NULL,
                0200);

module_param_cb(stats, &(struct kernel_param_ops){.get = param_stats_get}, NULL,
                0444);
