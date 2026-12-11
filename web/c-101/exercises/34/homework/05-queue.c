// Homework 34, challenge: A queue.
//
// A queue serves in arrival order: add at the back, take from the front.
// Write it as a list with a head, a tail and a count:
//   struct queue { struct node *head; struct node *tail; size_t count; };
//   bool enqueue(struct queue *q, int value)   -- add at the tail
//   bool dequeue(struct queue *q, int *value)  -- take from the head;
//                                                 false when empty
//   void queue_free(struct queue *q)
// Neither enqueue nor dequeue may walk the list. Read lines until the end
// of input: a number joins the queue, "next" serves the one in front.
// At the end, print what is left. Test it with AddressSanitizer:
//   printf '5\n9\nnext\n2\nnext\nnext\nnext\n7\n4\nnext\n8\n' | ./queue
//   Serving 5
//   Serving 9
//   Serving 2
//   Queue is empty.
//   Serving 7
//   Left in queue (2): 4 8
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o queue exercises/34/homework/05-queue.c
// Run:     ./queue
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    int value;
    struct node *next;
};

// TODO: struct queue, enqueue, dequeue and queue_free.

int main(void) {
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        // TODO: "next" serves, a number joins the queue.
    }
    // TODO: print what is left, then free the queue.
    puts("TODO: replace this line");
    return 0;
}
