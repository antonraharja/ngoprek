// Homework 35, problem 3: Test the queue.
//
// queue.h is finished, and queue.c has two bugs. The two tests below
// pass, so the bugs are where they do not look. Write the three missing
// tests, one function each, and call them from main:
//   test_count_after_pop   -- push three, pop one: the count is 2; pop
//                             the other two: the count is 0.
//   test_pop_empty         -- popping an empty queue returns false and
//                             leaves the variable unchanged, also for a
//                             queue that had values before.
//   test_reuse_after_empty -- push two, pop both, then push 7 and 8:
//                             they come out as 7 and 8.
// Run the tests with AddressSanitizer. Each failing test points to a
// bug: fix it in queue.c and run again, until the program prints
// "All queue tests passed." with no report.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-queue exercises/35/homework/03-queue-test/test_queue.c exercises/35/homework/03-queue-test/queue.c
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

// TODO: test_count_after_pop, test_pop_empty and test_reuse_after_empty.

int main(void) {
    test_new_queue_is_empty();
    test_first_in_first_out();
    // TODO: call the new tests here.
    puts("All queue tests passed.");
    return 0;
}
