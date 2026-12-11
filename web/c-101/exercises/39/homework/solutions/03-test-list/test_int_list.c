// Homework 39, problem 3 -- solution: the tests.
//
// Every test makes its own list and frees it at the end, so the tests
// do not depend on each other, and AddressSanitizer's leak check covers
// each one. The loops over many values collect one bool, so that a
// broken module gives one failed check instead of a hundred.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-int-list exercises/39/homework/solutions/03-test-list/test_int_list.c exercises/39/homework/solutions/03-test-list/int_list.c exercises/39/homework/solutions/03-test-list/check.c
// Run:     ./test-int-list

#include <stdbool.h>
#include <stddef.h>

#include "check.h"
#include "int_list.h"

static void test_new_list_is_empty(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list.count == 0);
    int value = 0;
    CHECK(!list_get(&list, 0, &value));
    list_free(&list);
}

static void test_one_value(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list_append(&list, 42));
    CHECK(list.count == 1);
    int value = 0;
    CHECK(list_get(&list, 0, &value) && value == 42);
    CHECK(!list_get(&list, 1, &value));
    list_free(&list);
}

static void test_many_values(void) {
    struct int_list list;
    list_init(&list);
    bool all_appended = true;
    for (int i = 0; i < 100; i++) {
        if (!list_append(&list, i * i)) {
            all_appended = false;
        }
    }
    CHECK(all_appended);
    CHECK(list.count == 100);
    CHECK(list.capacity >= list.count);

    bool all_right = true;
    int value = 0;
    for (int i = 0; i < 100; i++) {
        if (!list_get(&list, (size_t) i, &value) || value != i * i) {
            all_right = false;
        }
    }
    CHECK(all_right);
    list_free(&list);
}

static void test_bad_index(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list_append(&list, 1));
    CHECK(list_append(&list, 2));
    int value = 99;
    CHECK(!list_get(&list, 2, &value));             // index == count
    CHECK(!list_get(&list, 1000000, &value));
    CHECK(value == 99);                             // left alone
    list_free(&list);
}

static void test_free_and_reuse(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list_append(&list, 5));
    list_free(&list);
    CHECK(list.count == 0);
    CHECK(list.data == NULL);

    CHECK(list_append(&list, 6));                   // usable again
    int value = 0;
    CHECK(list_get(&list, 0, &value) && value == 6);
    list_free(&list);
}

int main(void) {
    test_new_list_is_empty();
    test_one_value();
    test_many_values();
    test_bad_index();
    test_free_and_reuse();
    return check_summary();
}
