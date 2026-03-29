#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>
#include <linux/sort.h>

unsigned int array_size = 1024;

module_param(array_size, uint, 0644);

static int param_set_search(const char *val, const struct kernel_param *kp) {
  unsigned int x;
  if (kstrtouint(val, 10, &x)) {
    pr_warn("Incorrect search parameter");
    return BS_INVALID;
  }

  return do_search(ctx, x);
}

static int param_get_result(char *buffer, const struct kernel_param *kp) {
  return sprintf(buffer, "found -> %d value -> %u bucket -> %u\n",
                 ctx->last_found, ctx->last_value, ctx->last_bucket);
}

static int param_rebuild(const char *val, const struct kernel_param *kp) {
  unsigned int v;
  if (kstrtouint(val, 10, &v))
    return BS_INVALID;

  if (v == 0)
    return BS_OK;

  free_table(ctx);
  hash_init(ctx->htable);
  return build_table(ctx);
}

static int param_set_bucket(const char *val, const struct kernel_param *kp) {
  unsigned int id;
  if (kstrtouint(val, 10, &id))
    return BS_INVALID;

  if (id >= (1 << num_buckets_bits))
    return BS_INVALID;

  pr_info("set current bucket id -> %d", id);

  ctx->current_bucket_id = id;
  return BS_OK;
}

static int param_get_bucket_dump(char *buffer, const struct kernel_param *kp) {
  struct hash_entry *entry;
  struct hash_entry **arr;
  int count = 0, i = 0;
  int bkt = ctx->current_bucket_id;

  hlist_for_each_entry(entry, &ctx->htable[bkt], node) { count++; }

  if (count == 0)
    return sprintf(buffer, "bucket -> %u len -> 0\n", bkt);

  arr = kmalloc_array(count, sizeof(*arr), GFP_KERNEL);
  if (!arr)
    return BS_NOMEN;

  hlist_for_each_entry(entry, &ctx->htable[bkt], node) { arr[i++] = entry; }

  sort(arr, count, sizeof(*arr), cmp, NULL);

  i = sprintf(buffer, "bucket -> %u len -> %d: ", bkt, count);

  for (int j = 0; j < count; j++)
    i += sprintf(buffer + i, "%u ", arr[j]->value);

  i += sprintf(buffer + i, "\n");

  kfree(arr);
  return i;
}

static const struct kernel_param_ops search_ops = {
    .set = param_set_search,
};

static const struct kernel_param_ops result_ops = {
    .get = param_get_result,
};

static const struct kernel_param_ops rebuild_ops = {
    .set = param_rebuild,
};

static const struct kernel_param_ops bucket_ops = {
    .set = param_set_bucket,
};

static const struct kernel_param_ops bucket_dump_ops = {
    .get = param_get_bucket_dump,
};

module_param_cb(search, &search_ops, NULL, 0200);

module_param_cb(result, &result_ops, NULL, 0444);

module_param_cb(rebuild, &rebuild_ops, NULL, 0200);

module_param_cb(bucket_id, &bucket_ops, NULL, 0200);

module_param_cb(bucket_dump, &bucket_dump_ops, NULL, 0444);
