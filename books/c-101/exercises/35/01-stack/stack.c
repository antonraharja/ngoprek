// Chapter 35 example: the stack module. struct stack is defined here and
// nowhere else, so only this file can reach its members.

#include <stdbool.h>
#include <stdlib.h>

#include "stack.h"

struct stack {
    int *values;        // owned by the stack; NULL until the first push
    size_t count;
    size_t capacity;
};

struct stack *stack_new(void) {
    struct stack *s = malloc(sizeof *s);
    if (s == NULL) {
        return NULL;
    }
    s->values = NULL;
    s->count = 0;
    s->capacity = 0;
    return s;
}

void stack_free(struct stack *s) {
    if (s == NULL) {
        return;
    }
    free(s->values);
    free(s);
}

// Makes room for at least one more value: 4 at first, then twice as
// many. Returns false, and changes nothing, when there is not enough
// memory.
static bool grow(struct stack *s) {
    size_t new_capacity = 4;
    if (s->capacity > 0) {
        new_capacity = s->capacity * 2;
    }
    int *bigger = realloc(s->values, new_capacity * sizeof *bigger);
    if (bigger == NULL) {
        return false;
    }
    s->values = bigger;
    s->capacity = new_capacity;
    return true;
}

bool stack_push(struct stack *s, int value) {
    if (s->count == s->capacity) {
        if (!grow(s)) {
            return false;
        }
    }
    s->values[s->count] = value;
    s->count++;
    return true;
}

bool stack_pop(struct stack *s, int *value) {
    if (s->count == 0) {
        return false;
    }
    s->count--;
    *value = s->values[s->count];
    return true;
}

bool stack_peek(const struct stack *s, int *value) {
    if (s->count == 0) {
        return false;
    }
    *value = s->values[s->count - 1];
    return true;
}

size_t stack_count(const struct stack *s) {
    return s->count;
}
