#include "./inc/stack.h"

static struct Stack *ptrHead = NULL;

int initHead(void) {

  ptrHead = kmalloc(sizeof(struct Stack), GFP_KERNEL);
  if (!ptrHead)
    return -ENOMEM;

  INIT_LIST_HEAD(&ptrHead->head);
  ptrHead->size = 0;

  return 0;
}

void freeHead(void) { kfree(ptrHead); }

struct Stack *getPtrHead(void) {
  return ptrHead;
}
