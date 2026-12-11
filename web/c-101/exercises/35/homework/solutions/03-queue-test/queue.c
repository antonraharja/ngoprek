// Homework 35, problem 3 -- solution: the queue module with both bugs
// fixed. queue_pop now takes 1 off the count, and sets the tail to NULL
// when it removes the last node, so that the next queue_push does not
// write into a freed node.

#include <stdbool.h>
#include <stdlib.h>

#include "queue.h"

struct node {
    int value;
    struct node *next;
};

struct queue {
    struct node *head;      // the front: queue_pop takes from here
    struct node *tail;      // the back: queue_push adds here
    size_t count;
};

struct queue *queue_new(void) {
    struct queue *q = malloc(sizeof *q);
    if (q == NULL) {
        return NULL;
    }
    q->head = NULL;
    q->tail = NULL;
    q->count = 0;
    return q;
}

void queue_free(struct queue *q) {
    if (q == NULL) {
        return;
    }
    struct node *n = q->head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
    free(q);
}

bool queue_push(struct queue *q, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;
    n->next = NULL;
    if (q->tail == NULL) {
        q->head = n;
    } else {
        q->tail->next = n;
    }
    q->tail = n;
    q->count++;
    return true;
}

bool queue_pop(struct queue *q, int *value) {
    if (q->head == NULL) {
        return false;
    }
    struct node *first = q->head;
    *value = first->value;
    q->head = first->next;
    if (q->head == NULL) {
        q->tail = NULL;     // the queue is empty again
    }
    free(first);
    q->count--;
    return true;
}

size_t queue_count(const struct queue *q) {
    return q->count;
}
