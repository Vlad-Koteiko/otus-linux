#include "../../inc/kernel_stack.h"

struct Stack {
  struct list_head head;
  size_t size;
};

struct Stack_node {
  struct list_head node;
  int data;
};

int initHead(void);
void freeHead(void);
struct Stack *getPtrHead(void);
