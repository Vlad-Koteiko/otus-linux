
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "fifo_ops.h"

static struct fifo_device dev;

int fifo_init(int size) {

  int ret;

  ret = kfifo_alloc(&dev.queue, size * sizeof(struct fifo_entry), GFP_KERNEL);

  if (ret) {
    pr_err("fifo alloc");
    return FIFO_NOMEM;
  }

  dev.max_size = size;
  return FIFO_OK;
};

int fifo_enqueue(int value) {

  struct fifo_entry entry;
  entry.data = value;

  int copied = kfifo_in(&dev.queue, &entry, sizeof(struct fifo_entry));

  if (copied != sizeof(struct fifo_entry)) {
    pr_err("Failed to add element, queue full\n");
    return -1;
  }
  return 0;
}

int fifo_dequeue(void) {

  struct fifo_entry entry;

  int copied = kfifo_out(&dev.queue, &entry, sizeof(entry));

  if (copied != sizeof(entry)) {
    pr_err("Failed to get element\n");
    return -1;
  }
  return entry.data;
}

int fifo_peek(void) {

  struct fifo_entry entry;

  int copied = kfifo_out_peek(&dev.queue, &entry, sizeof(entry));

  if (copied != sizeof(entry)) {
    pr_err("Failed to get element peek\n");
    return -1;
  }
  return entry.data;
}

int fifo_is_empty() {

  if (kfifo_is_empty(&dev.queue)) {

    return 1;

  } else {

    return 0;
  }
}

int fifo_is_full() {

  if (kfifo_is_full(&dev.queue)) {

    return 1;

  } else {

    return 0;
  }
}

unsigned int fifo_size() {
  return kfifo_len(&dev.queue) / sizeof(struct fifo_entry);
}

unsigned int fifo_available() { return dev.max_size - fifo_size(); }

void fifo_clear(void) { kfifo_reset(&dev.queue); }

void fifo_free() { kfifo_free(&dev.queue); }
