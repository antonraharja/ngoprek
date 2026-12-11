// Homework 34, problem 3: Remove every match.
//
// Write
//   size_t remove_all(struct node **head, int value)
// which removes and frees every node that holds value and returns how
// many it removed. Matches can be first, last, and next to each other,
// and all nodes can match. Then finish main and test it with
// AddressSanitizer:
//   7 -> 7 -> 3 -> 7 -> 7 -> 5 -> 7 -> NULL
//   Removed 5: 3 -> 5 -> NULL
//   7 -> 7 -> NULL
//   Removed 2: NULL
//   Removed 0: NULL
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o remove-all exercises/34/homework/03-remove-all.c
// Run:     ./remove-all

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

void print_list(const struct node *head) {
    for (const struct node *n = head; n != NULL; n = n->next) {
        printf("%d -> ", n->value);
    }
    printf("NULL\n");
}

void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
}

// TODO: remove_all.

// Builds a list with the count values in that order.
bool build(struct node **head, const int *values, size_t count) {
    for (size_t i = count; i > 0; i--) {
        if (!push_front(head, values[i - 1])) {
            return false;
        }
    }
    return true;
}

int main(void) {
    const int first[7] = {7, 7, 3, 7, 7, 5, 7};
    const int second[2] = {7, 7};
    struct node *a = NULL;
    struct node *b = NULL;

    if (!build(&a, first, 7) || !build(&b, second, 2)) {
        puts("Not enough memory.");
        free_list(a);
        free_list(b);
        return 1;
    }

    print_list(a);
    // TODO: remove every 7 from a, print "Removed N: " and the list.
    print_list(b);
    // TODO: the same for b, twice.

    free_list(a);
    free_list(b);
    return 0;
}
