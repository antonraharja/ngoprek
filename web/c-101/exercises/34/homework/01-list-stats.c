// Homework 34, problem 1: Length, sum and largest.
//
// Write three functions that walk a list without changing it:
//   size_t list_length(const struct node *head)
//   int list_sum(const struct node *head)
//   bool list_largest(const struct node *head, int *largest)
// list_largest stores the largest value in *largest and returns true,
// or returns false for an empty list. Then write print_stats, which
// prints one line with all three. For the empty list and then the list
// below, the program prints:
//   Length 0, sum 0, no largest
//   Length 5, sum 1, largest 12
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o list-stats exercises/34/homework/01-list-stats.c
// Run:     ./list-stats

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

// TODO: list_length, list_sum, list_largest and print_stats.

int main(void) {
    struct node *head = NULL;
    // TODO: print_stats(head) for the empty list.

    const int values[5] = {-4, 12, 8, -20, 5};
    for (size_t i = 0; i < 5; i++) {
        if (!push_front(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
    }
    // TODO: print_stats(head) again.
    puts("TODO: replace this line");

    free_list(head);
    return 0;
}
