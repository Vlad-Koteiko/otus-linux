#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include <linux/bsearch.h>
#include <linux/slab.h>
#include <linux/sort.h>

int cmp(const void *a, const void *b) {

  struct hash_entry *ea = *(struct hash_entry **)a;
  struct hash_entry *eb = *(struct hash_entry **)b;

  return (int)ea->value - (int)eb->value;
}

static int cmp_key(const void *key, const void *elem) {

  unsigned int k = *(unsigned int *)key;
  struct hash_entry *e = *(struct hash_entry **)elem;

  return (int)k - (int)e->value;
}

int do_search(struct bucket_search_ctx *ctx, unsigned int x) {
  struct hash_entry *entry;
  struct hash_entry **arr;
  int count = 0, i = 0;
  int bucket;

  if (x >= ctx->array_size)
    return BS_INVALID;

  bucket = hash_min(x, num_buckets_bits);

  // поиск по ключу
  hash_for_each_possible(ctx->htable, entry, node, x) { count++; }

  if (count == 0) {
    pr_warn("Serch not found value\n");
    return BS_NOT_FOUND;
  }

  arr = kmalloc_array(count, sizeof(*arr), GFP_KERNEL);
  if (!arr)
    return BS_NOMEN;

  hash_for_each_possible(ctx->htable, entry, node, x) { arr[i++] = entry; }

  sort(arr, count, sizeof(*arr), cmp, NULL);

  pr_info("search value -> %d\n", x);

  if (bsearch(&x, arr, count, sizeof(*arr), cmp_key)) {
    ctx->last_found = 1;
    ctx->last_value = x;
    ctx->last_bucket = bucket;
    kfree(arr);
    return BS_OK;
  }

  {
    ctx->last_found = 0;
    ctx->last_value = x;
    ctx->last_bucket = bucket;

    kfree(arr);
    return BS_NOMEN;
  }
}
