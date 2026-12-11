// Chapter 35 example: the interface of the stack module. A stack hands
// values back in reverse order: the last value pushed is the first one
// popped. Callers see only what is in this file; struct stack is
// defined in stack.c.

#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>

struct stack;

// Returns a new, empty stack, or NULL when there is not enough memory.
// The caller must free it with stack_free.
struct stack *stack_new(void);

// Frees the stack and every value in it. Accepts NULL.
void stack_free(struct stack *s);

// Puts value on top of the stack. Returns false, and changes nothing,
// when there is not enough memory.
bool stack_push(struct stack *s, int value);

// Takes the top value off the stack and stores it in *value. Returns
// false, and changes nothing, when the stack is empty.
bool stack_pop(struct stack *s, int *value);

// Stores the top value in *value and leaves it on the stack. Returns
// false, and changes nothing, when the stack is empty.
bool stack_peek(const struct stack *s, int *value);

// Returns the number of values on the stack.
size_t stack_count(const struct stack *s);

#endif
