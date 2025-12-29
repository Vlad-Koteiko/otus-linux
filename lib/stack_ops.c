#include "./inc/stack_ops.h"

void stack_init() { initHead(); };

int stack_push(int value) {

  struct Stack_node *node;
  struct Stack *head = getPtrHead();

  node = kmalloc(sizeof(*node), GFP_KERNEL);

  if (!node)
    return STACK_NOMEM;

  node->data = value;
  list_add(&node->node, &head->head);
  head->size++;

  return STACK_OK;
};

int stack_pop(void) {

  struct Stack_node *node;
  struct Stack *head = getPtrHead();

  if (list_empty(&head->head))
    return STACK_EMPTY;

  node = list_first_entry(&head->head, struct Stack_node, node);

  int value = node->data;

  list_del(&node->node);
  kfree(node);
  head->size--;

  return value;
};

int stack_peek(void) {

  struct Stack_node *node;
  struct Stack *head = getPtrHead();

  if (list_empty(&head->head))
    return STACK_EMPTY;

  node = list_first_entry(&head->head, struct Stack_node, node);
  return node->data;
};

int stack_is_empty(void) {

  int res = 0;
  struct Stack *head = getPtrHead();

  if (list_empty(&head->head))
    res = 1;

  return res;
};

int stack_size(void) {

  struct Stack *head = getPtrHead();
  return head->size;
};

void stack_clear(void) {

  struct Stack_node *node, *tmp;
  struct Stack *head = getPtrHead();

  list_for_each_entry_safe(node, tmp, &head->head, node) {
    list_del(&node->node);
    kfree(node);
  }
  head->size = 0;
};

void stack_free(void) {

  stack_clear();
  freeHead();
}
