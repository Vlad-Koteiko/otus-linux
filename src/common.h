#ifndef COMMON_H
#define COMMON_H

#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/interrupt.h>
#include <linux/kfifo.h>
#include <linux/mutex.h>
#include <linux/types.h>
#include <linux/workqueue.h>

#define PC_OK 0
#define PC_INVALID -EINVAL
#define PC_NOMEN -ENOMEM
#define PC_BUSY -EBUSY
#define PC_TIMEOUT -ETIMEDOUT

struct pc_ctx {

  unsigned int fifo_size;
  unsigned int num_events;
  unsigned int interval_us;
  unsigned int consumer_type;

  DECLARE_KFIFO_PTR(fifo, unsigned int);

  struct hrtimer timer;
  atomic_t produced;
  atomic_t dropped;

  struct tasklet_struct tasklet;

  struct workqueue_struct *wq;
  struct work_struct work;

  atomic_t consumed;
  u64 sum;
  unsigned int last_value;
  struct mutex stats_lock;

  int running;
};

void tasklet_consumer(unsigned long data);
void work_consumer(struct work_struct *work);
enum hrtimer_restart producer_cb(struct hrtimer *t);

#endif
