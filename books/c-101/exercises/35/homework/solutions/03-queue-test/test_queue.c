// Homework 35, problem 3 -- solution: the tests.
//
// test_count_after_pop found the missing q->count-- in queue_pop with an
// assert. test_reuse_after_empty found the tail that still pointed to a
// freed node: AddressSanitizer reported a heap-use-after-free in
// queue_push. test_pop_empty passed at once; it stays, because it
// guards an edge case that a later change could break.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-queue exercises/35/homework/solutions/03-queue-test/test_queue.c exercises/35/homework/solutions/03-queue-test/queue.c
// Run:     ./test-queue

#include <assert.h>
#include <stdio.h>

#include "queue.h"

static void test_new_queue_is_empty(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_count(q) == 0);
    queue_free(q);
}

static void test_first_in_first_out(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_push(q, 10));
    assert(queue_push(q, 20));
    assert(queue_push(q, 30));
    assert(queue_count(q) == 3);

    int value = 0;
    assert(queue_pop(q, &value));
    assert(value == 10);
    assert(queue_pop(q, &value));
    assert(value == 20);
    assert(queue_pop(q, &value));
    assert(value == 30);
    queue_free(q);
}

static void test_count_after_pop(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_push(q, 1));
    assert(queue_push(q, 2));
    assert(queue_push(q, 3));

    int value = 0;
    assert(queue_pop(q, &value));
    assert(queue_count(q) == 2);
    assert(queue_pop(q, &value));
    assert(queue_pop(q, &value));
    assert(queue_count(q) == 0);
    queue_free(q);
}

static void test_pop_empty(void) {
    struct queue *q = queue_new();
    assert(q != NULL);

    int value = 99;
    assert(!queue_pop(q, &value));
    assert(value == 99);

    assert(queue_push(q, 5));
    assert(queue_pop(q, &value));
    assert(value == 5);
    assert(!queue_pop(q, &value));
    assert(value == 5);
    queue_free(q);
}

static void test_reuse_after_empty(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_push(q, 1));
    assert(queue_push(q, 2));

    int value = 0;
    assert(queue_pop(q, &value));
    assert(queue_pop(q, &value));

    assert(queue_push(q, 7));
    assert(queue_push(q, 8));
    assert(queue_pop(q, &value));
    assert(value == 7);
    assert(queue_pop(q, &value));
    assert(value == 8);
    assert(queue_count(q) == 0);
    queue_free(q);
}

int main(void) {
    test_new_queue_is_empty();
    test_first_in_first_out();
    test_count_after_pop();
    test_pop_empty();
    test_reuse_after_empty();
    puts("All queue tests passed.");
    return 0;
}
