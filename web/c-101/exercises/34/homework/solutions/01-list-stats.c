// Homework 34, problem 1 -- solution.
//
// All three functions only read the list, so they take a
// const struct node * and use the same for loop. list_largest cannot
// start from 0 (all values could be negative), so it starts from the
// first node's value, and it needs a way to say "empty": it returns
// false and hands the value back through a pointer.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

bool push_front(struct node **head, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;
    n->next = *head;
    *head = n;
    return true;
}

void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
}

size_t list_length(const struct node *head) {
    size_t length = 0;
    for (const struct node *n = head; n != NULL; n = n->next) {
        length++;
    }
    return length;
}

int list_sum(const struct node *head) {
    int sum = 0;
    for (const struct node *n = head; n != NULL; n = n->next) {
        sum += n->value;
    }
    return sum;
}

// Stores the largest value in *largest. Returns false for an empty list.
bool list_largest(const struct node *head, int *largest) {
    if (head == NULL) {
        return false;
    }
    *largest = head->value;
    for (const struct node *n = head->next; n != NULL; n = n->next) {
        if (n->value > *largest) {
            *largest = n->value;
        }
    }
    return true;
}

void print_stats(const struct node *head) {
    int largest = 0;
    printf("Length %zu, sum %d, ", list_length(head), list_sum(head));
    if (list_largest(head, &largest)) {
        printf("largest %d\n", largest);
    } else {
        printf("no largest\n");
    }
}

int main(void) {
    struct node *head = NULL;
    print_stats(head);

    const int values[5] = {-4, 12, 8, -20, 5};
    for (size_t i = 0; i < 5; i++) {
        if (!push_front(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
    }
    print_stats(head);

    free_list(head);
    return 0;
}
