#include "stack.h"

#define STACK_OK 0
#define STACK_EMPTY -1
#define STACK_NOMEM -2
#define STACK_INVALID -3

void stack_init(void);
int stack_push(int value);
int stack_pop(void);
int stack_peek(void);
int stack_is_empty(void);
int stack_size(void);
void stack_clear(void);
void stack_free(void);
