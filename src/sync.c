#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"

void sync_lock(struct sync_ctx *ctx) {

  switch (ctx->lock_type) {
  case 0:
    spin_lock(&ctx->slock);
    break;
  case 1:
    mutex_lock(&ctx->mlock);
    break;
  case 2:
    down(&ctx->sem);
    break;
  }
}

void sync_unlock(struct sync_ctx *ctx) {

  switch (ctx->lock_type) {
  case 0:
    spin_unlock(&ctx->slock);
    break;
  case 1:
    mutex_unlock(&ctx->mlock);
    break;
  case 2:
    up(&ctx->sem);
    break;
  }
}
