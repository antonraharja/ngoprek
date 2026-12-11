// Homework 39, problem 3: Test the list.
//
// Write the tests for the int_list module, one function per case:
//   - a new list is empty: count 0, and list_get fails,
//   - one value: append it, then count and list_get agree,
//   - many values: append 100 values, past several grow steps; every
//     list_get returns the right value, and capacity is at least count,
//   - bad index: list_get with index count, and with a huge index,
//     returns false and leaves the value alone,
//   - free and reuse: after list_free the list is empty, and appending
//     to it again works.
// Run the tests under AddressSanitizer: the run must end without a
// report. Then break the module on purpose (start capacity at 1
// instead of 4, or forget list->count++) and see which checks catch it.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-int-list exercises/39/homework/03-test-list/test_int_list.c exercises/39/homework/03-test-list/int_list.c exercises/39/homework/03-test-list/check.c
// Run:     ./test-int-list

#include <stdbool.h>
#include <stddef.h>

#include "check.h"
#include "int_list.h"

static void test_new_list_is_empty(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list.count == 0);
    // TODO: list_get on the empty list.
    list_free(&list);
}

// TODO: the other four test functions.

int main(void) {
    test_new_list_is_empty();
    return check_summary();
}
