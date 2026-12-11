// Chapter 39 example: the stack tests of Chapter 35, written with CHECK.
// A failed check no longer stops the program, so one run shows every
// failure, and the calls inside CHECK run in every build.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-stack exercises/39/04-test-stack/test_stack.c exercises/39/04-test-stack/stack.c exercises/39/04-test-stack/check.c
// Run:     ./test-stack

#include <stdbool.h>
#include <stddef.h>

#include "check.h"
#include "stack.h"

static void test_new_stack_is_empty(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {                    // nothing else can be tested
        return;
    }
    CHECK(stack_count(s) == 0);

    int value = 99;
    CHECK(!stack_pop(s, &value));
    CHECK(!stack_peek(s, &value));
    CHECK(value == 99);                 // a failed pop leaves value alone
    stack_free(s);
}

static void test_one_value(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {
        return;
    }
    int value = 0;
    CHECK(stack_push(s, 7));
    CHECK(stack_count(s) == 1);
    CHECK(stack_pop(s, &value) && value == 7);
    CHECK(stack_count(s) == 0);
    CHECK(!stack_pop(s, &value));       // empty again
    stack_free(s);
}

static void test_last_in_first_out(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {
        return;
    }
    CHECK(stack_push(s, 10));
    CHECK(stack_push(s, 20));
    CHECK(stack_push(s, 30));

    int value = 0;
    CHECK(stack_peek(s, &value) && value == 30);
    CHECK(stack_count(s) == 3);         // peek does not take it off
    CHECK(stack_pop(s, &value) && value == 30);
    CHECK(stack_pop(s, &value) && value == 20);
    CHECK(stack_pop(s, &value) && value == 10);
    CHECK(!stack_pop(s, &value));
    stack_free(s);
}

static void test_many_values(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {
        return;
    }
    // 1000 values: the block grows from 4 to 1024, eight times.
    bool all_pushed = true;
    for (int i = 0; i < 1000; i++) {
        if (!stack_push(s, i)) {
            all_pushed = false;
        }
    }
    CHECK(all_pushed);
    CHECK(stack_count(s) == 1000);

    bool all_in_order = true;
    int value = 0;
    for (int i = 999; i >= 0; i--) {
        if (!stack_pop(s, &value) || value != i) {
            all_in_order = false;
        }
    }
    CHECK(all_in_order);
    CHECK(stack_count(s) == 0);
    stack_free(s);
}

static void test_free_null(void) {
    stack_free(NULL);                   // must not crash
}

int main(void) {
    test_new_stack_is_empty();
    test_one_value();
    test_last_in_first_out();
    test_many_values();
    test_free_null();
    return check_summary();
}
