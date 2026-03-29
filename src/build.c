
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include <linux/random.h>
#include <linux/slab.h>

int build_table(struct bucket_search_ctx *ctx) {
  unsigned int i, val;
  struct hash_entry *entry;

  pr_info("build table\n");

  for (i = 0; i < ctx->array_size; i++) {
    entry = kmalloc(sizeof(*entry), GFP_KERNEL);
    if (!entry)
      return -ENOMEM;

    get_random_bytes(&val, sizeof(val));
    val %= ctx->array_size;

    /* pr_info("add value table %d\n",val); */

    entry->value = val;
    hash_add(ctx->htable, &entry->node, val);
  }

  return BS_OK;
}

void free_table(struct bucket_search_ctx *ctx) {
  struct hash_entry *entry;
  struct hlist_node *tmp;
  int bkt;

  hash_for_each_safe(ctx->htable, bkt, tmp, entry, node) {
    hash_del(&entry->node);
    kfree(entry);
  }

  pr_info("free hashtable\n");
}
