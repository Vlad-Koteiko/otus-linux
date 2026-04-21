
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt
#include "common.h"

void tasklet_consumer(unsigned long data) {

  struct pc_ctx *ctx = (struct pc_ctx *)data;
  unsigned int val;

  while (kfifo_get(&ctx->fifo, &val)) {
    ctx->sum += val;
    ctx->last_value = val;
    atomic_inc(&ctx->consumed);
  }
}

void work_consumer(struct work_struct *work) {

  unsigned int val;

  struct pc_ctx *ptr_ctx = container_of(work, struct pc_ctx, work);

  while (1) {
    if (kfifo_get(&ptr_ctx->fifo, &val)) {

      mutex_lock(&ptr_ctx->stats_lock);
      ptr_ctx->sum += val;
      ptr_ctx->last_value = val;
      mutex_unlock(&ptr_ctx->stats_lock);
      atomic_inc(&ptr_ctx->consumed);

    } else {

      int total =
          atomic_read(&ptr_ctx->produced) + atomic_read(&ptr_ctx->dropped);
      if (total < ptr_ctx->num_events) {
        msleep(1);
        continue;
      }
      break;
    }
  }
}
