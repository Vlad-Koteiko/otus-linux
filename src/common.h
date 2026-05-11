#ifndef COMMON_H
#define COMMON_H

#include <linux/slab.h>
#include <linux/errno.h>
#include <linux/mempool.h>
#include <linux/mutex.h>
#include <linux/types.h>
#include <linux/jiffies.h>
#include <linux/err.h>

#define MP_OK 0
#define MP_INVALID -EINVAL
#define MP_NOMEN -ENOMEM
#define MP_BUSY -EBUSY
#define MP_TIMEOUT -ETIMEDOUT

#define MSG_TEXT_MAX 128
#define MSG_QUEUE_MAX 16

struct msg {
  char text[MSG_TEXT_MAX];
  ktime_t enqueue_time;
  unsigned int seq;
};

struct msg_queue {
  struct msg *slots[MSG_QUEUE_MAX];
  unsigned int head;
  unsigned int tail;
  unsigned int count;
  spinlock_t lock;
};

struct msgpool_ctx {
  unsigned int alloc_type;
  unsigned int pool_min_nr;
  unsigned int interval_ms;

  struct kmem_cache *msg_cache;
  mempool_t *msg_pool;

  struct msg_queue queue;
  struct timer_list consumer_timer;

  atomic_t sent_total;
  atomic_t consumed_total;
  atomic_t flushed_total;
  atomic_t dropped_total;

  char last_msg[MSG_TEXT_MAX];
  spinlock_t last_msg_lock;

  unsigned int seq_counter;
};

/* alloc.c */
int init_pool(struct msgpool_ctx *ctx);
struct msg *msg_alloc(struct msgpool_ctx *ctx);
void msg_free(struct msgpool_ctx *ctx, struct msg *m);
void free_pool(struct msgpool_ctx *ctx);

  /* queue.c */
int queue_enqueue(struct msgpool_ctx *ctx, struct msg *m);
struct msg *queue_dequeue(struct msgpool_ctx *ctx);
int queue_flush(struct msgpool_ctx *ctx);


/* timer.c */
void start_timer(struct msgpool_ctx *g_ctx);
void stop_timer(struct msgpool_ctx *g_ctx);

#endif
