// Homework 34, challenge -- solution.
//
// A queue adds at one end and takes from the other: enqueue at the tail,
// dequeue at the head, both without a walk. The one easy-to-miss step is
// in dequeue: when the last node leaves, head becomes NULL, and tail must
// become NULL too. Otherwise tail still points to the freed node, and the
// next enqueue writes into it (a heap-use-after-free under ASan).

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    int value;
    struct node *next;
};

struct queue {
    struct node *head;
    struct node *tail;
    size_t count;
};

// Adds value at the back. Returns false, and changes nothing, when there
// is not enough memory.
bool enqueue(struct queue *q, int value) {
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

// Takes the value at the front and stores it in *value. Returns false
// when the queue is empty.
bool dequeue(struct queue *q, int *value) {
    struct node *first = q->head;
    if (first == NULL) {
        return false;
    }
    *value = first->value;
    q->head = first->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(first);
    q->count--;
    return true;
}

void queue_free(struct queue *q) {
    struct node *n = q->head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
    q->head = NULL;
    q->tail = NULL;
    q->count = 0;
}

int main(void) {
    struct queue waiting = {.head = NULL, .tail = NULL, .count = 0};
    char line[50] = "";
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (strcmp(line, "next") == 0) {
            if (dequeue(&waiting, &value)) {
                printf("Serving %d\n", value);
            } else {
                puts("Queue is empty.");
            }
        } else if (sscanf(line, "%d", &value) == 1) {
            if (!enqueue(&waiting, value)) {
                puts("Not enough memory.");
                queue_free(&waiting);
                return 1;
            }
        }
    }

    printf("Left in queue (%zu):", waiting.count);
    for (const struct node *n = waiting.head; n != NULL; n = n->next) {
        printf(" %d", n->value);
    }
    printf("\n");

    queue_free(&waiting);
    return 0;
}
