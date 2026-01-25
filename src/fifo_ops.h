
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/kfifo.h>

#define FIFO_OK 0
#define FIFO_EMPTY -1
#define FIFO_FULL -2
#define FIFO_NOMEM -3
#define FIFO_INVALID -4

struct fifo_device {
  struct kfifo queue;
  int max_size;
};

struct fifo_entry {
  int data;
};

int fifo_init(int size);
int fifo_enqueue(int value);
int fifo_dequeue(void);
int fifo_peek(void);
int fifo_is_empty(void);
int fifo_is_full(void);
unsigned int fifo_size(void);
unsigned int fifo_available(void);
void fifo_clear(void);
void fifo_free(void);
