// Chapter 35 example: tests for the stack module. Each test uses the
// stack only through stack.h, and assert stops the program at the first
// check that fails. Build it with stack.c instead of main.c.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-stack exercises/35/01-stack/test_stack.c exercises/35/01-stack/stack.c
// Run:     ./test-stack

#include <assert.h>
#include <stdio.h>

#include "stack.h"

static void test_new_stack_is_empty(void) {
    struct stack *s = stack_new();
    assert(s != NULL);
    assert(stack_count(s) == 0);

    int value = 99;
    assert(!stack_pop(s, &value));
    assert(!stack_peek(s, &value));
    assert(value == 99);            // a failed pop leaves value alone
    stack_free(s);
}

static void test_last_in_first_out(void) {
    struct stack *s = stack_new();
    assert(s != NULL);
    assert(stack_push(s, 10));
    assert(stack_push(s, 20));
    assert(stack_push(s, 30));
    assert(stack_count(s) == 3);

    int value = 0;
    assert(stack_peek(s, &value));
    assert(value == 30);
    assert(stack_count(s) == 3);    // peek does not take it off

    assert(stack_pop(s, &value));
    assert(value == 30);
    assert(stack_pop(s, &value));
    assert(value == 20);
    assert(stack_pop(s, &value));
    assert(value == 10);
    assert(!stack_pop(s, &value));
    assert(stack_count(s) == 0);
    stack_free(s);
}

static void test_many_values(void) {
    struct stack *s = stack_new();
    assert(s != NULL);
    for (int i = 0; i < 1000; i++) {
        assert(stack_push(s, i));
    }
    assert(stack_count(s) == 1000);

    int value = 0;
    for (int i = 999; i >= 0; i--) {
        assert(stack_pop(s, &value));
        assert(value == i);
    }
    assert(stack_count(s) == 0);
    stack_free(s);
}

static void test_free_null(void) {
    stack_free(NULL);
}

int main(void) {
    test_new_stack_is_empty();
    test_last_in_first_out();
    test_many_values();
    test_free_null();
    puts("All stack tests passed.");
    return 0;
}
