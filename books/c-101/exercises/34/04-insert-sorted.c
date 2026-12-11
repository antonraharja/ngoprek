// Chapter 34 example: inserting in order. The loop walks with two
// pointers: cur, the node being looked at, and prev, the node before it.
// The new node goes between prev and cur.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o insert-sorted exercises/34/04-insert-sorted.c
// Run:     ./insert-sorted

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

// Inserts value so that the list stays sorted from small to large.
// Returns false, and changes nothing, when there is not enough memory.
bool insert_sorted(struct node **head, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;

    struct node *prev = NULL;
    struct node *cur = *head;
    while (cur != NULL && cur->value < value) {
        prev = cur;
        cur = cur->next;
    }

    n->next = cur;
    if (prev == NULL) {                 // no node is smaller: n is the new head
        *head = n;
    } else {
        prev->next = n;
    }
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

int main(void) {
    struct node *head = NULL;
    const int values[6] = {42, 7, 19, 3, 50, 19};

    for (size_t i = 0; i < 6; i++) {
        if (!insert_sorted(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
        printf("insert %2d: ", values[i]);
        print_list(head);
    }

    free_list(head);
    return 0;
}
