#ifndef COMMON_H
#define COMMON_H

#include <linux/errno.h>
#include <linux/kthread.h>
#include <linux/ktime.h>
#include <linux/mutex.h>
#include <linux/semaphore.h>
#include <linux/spinlock.h>

#define SD_OK 0
#define SD_INVALID -EINVAL
#define SD_NOMEN -ENOMEM
#define SD_BUSY -EBUSY

#define WAIT_THRESHOLD_NS 500

struct sync_ctx {
  unsigned int num_threads;
  unsigned int iterations;
  unsigned int lock_type;

  long long shared_counter;

  spinlock_t slock;
  struct mutex mlock;
  struct semaphore sem;

  ktime_t total_wait_time;
  unsigned int contention_count;

  struct task_struct **threads;
  atomic_t threads_done;

  int last_run_result;
};

struct worker_args {
  struct sync_ctx *ctx;
  unsigned int thread_id;
  ktime_t wait_time;
};

void sync_lock(struct sync_ctx *ctx);
void sync_unlock(struct sync_ctx *ctx);
int worker_fn(void *data);
void reset(struct sync_ctx *g_ctx);

#endif
