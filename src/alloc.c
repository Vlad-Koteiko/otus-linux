#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"

static inline bool use_pool(struct msgpool_ctx *ctx) {
  return ctx->alloc_type == 1;
}

int init_pool(struct msgpool_ctx *ctx) {

  ctx->msg_cache = kmem_cache_create("msgpool", sizeof(struct msg), 0,
                                     SLAB_HWCACHE_ALIGN, NULL);

  if (!ctx->msg_cache) {
    pr_err("failed to create kmem_cache\n");
    return MP_NOMEN;
  }

  ctx->msg_pool = mempool_create_slab_pool(ctx->pool_min_nr, ctx->msg_cache);

  if (!ctx->msg_pool) {
    pr_err("failed to create mempool\n");

    kmem_cache_destroy(ctx->msg_cache);
    ctx->msg_cache = NULL;

    return MP_NOMEN;
  }

  spin_lock_init(&ctx->queue.lock);
  spin_lock_init(&ctx->last_msg_lock);

  atomic_set(&ctx->sent_total, 0);
  atomic_set(&ctx->consumed_total, 0);
  atomic_set(&ctx->flushed_total, 0);
  atomic_set(&ctx->dropped_total, 0);

  strcpy(ctx->last_msg, "(empty)");

  return MP_OK;
}

struct msg *msg_alloc(struct msgpool_ctx *ctx) {
  if (use_pool(ctx))
    return mempool_alloc(ctx->msg_pool, GFP_KERNEL);
  else
    return kmem_cache_alloc(ctx->msg_cache, GFP_KERNEL);
}

void msg_free(struct msgpool_ctx *ctx, struct msg *m) {
  if (!m)
    return;

  if (use_pool(ctx))
    mempool_free(m, ctx->msg_pool);
  else
    kmem_cache_free(ctx->msg_cache, m);
}

void free_pool(struct msgpool_ctx *ctx) {

  mempool_destroy(ctx->msg_pool);
  kmem_cache_destroy(ctx->msg_cache);
}
