// Chapter 34 example: this program has a bug on purpose. free_list frees
// a node, then the loop header reads next from that freed node. GCC warns
// about it; run it with AddressSanitizer to see the report.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o free-bug exercises/34/02-free-bug.c
// Run:     ./free-bug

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
    for (struct node *n = head; n != NULL; n = n->next) {
        free(n);                        // BUG: n->next is read after this
    }
}

int main(void) {
    struct node *head = NULL;
    const int values[3] = {30, 20, 10};
    for (size_t i = 0; i < 3; i++) {
        if (!push_front(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
    }

    print_list(head);
    free_list(head);
    return 0;
}
