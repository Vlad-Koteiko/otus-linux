#ifndef COMMON_H
#define COMMON_H

#include <linux/errno.h>
#include <linux/hashtable.h>

#define num_buckets_bits 6
#define BS_OK 0
#define BS_INVALID -EINVAL
#define BS_NOMEN -ENOMEM
#define BS_NOT_FOUND -ENOENT

extern unsigned int array_size;

struct hash_entry {
  struct hlist_node node;
  unsigned int value;
};

struct bucket_search_ctx {
  unsigned int array_size;

  DECLARE_HASHTABLE(htable, num_buckets_bits);

  int last_found;
  unsigned int last_value;
  unsigned int last_bucket;
  unsigned int current_bucket_id;
};

extern struct bucket_search_ctx *ctx;

int build_table(struct bucket_search_ctx *ctx);
void free_table(struct bucket_search_ctx *ctx);
int do_search(struct bucket_search_ctx *ctx, unsigned int x);
int cmp(const void *a, const void *b);

#endif
