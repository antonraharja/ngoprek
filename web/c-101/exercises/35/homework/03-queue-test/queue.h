// Homework 35, problem 3: the header of the queue module. This file is
// finished. A queue hands values back in the order they came in.

#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include <stddef.h>

struct queue;

// Returns a new, empty queue, or NULL when there is not enough memory.
// The caller must free it with queue_free.
struct queue *queue_new(void);

// Frees the queue and every value in it. Accepts NULL.
void queue_free(struct queue *q);

// Adds value at the back. Returns false, and changes nothing, when there
// is not enough memory.
bool queue_push(struct queue *q, int value);

// Takes the value at the front and stores it in *value. Returns false,
// and changes nothing, when the queue is empty.
bool queue_pop(struct queue *q, int *value);

// Returns the number of values in the queue.
size_t queue_count(const struct queue *q);

#endif
