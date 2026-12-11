// Chapter 34 example: a linked list built by pushing at the front. Each
// node is a separate block from malloc, and holds a value and a pointer
// to the next node. The last node points to NULL.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o push-front exercises/34/01-push-front.c
// Run:     ./push-front

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

// Adds value in a new node at the front of the list. Returns false, and
// changes nothing, when there is not enough memory.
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

// Frees every node. The list must not be used afterwards.
void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;    // save it: n is gone after free
        free(n);
        n = next;
    }
}

int main(void) {
    struct node *head = NULL;           // the empty list
    print_list(head);

    const int values[3] = {30, 20, 10};
    for (size_t i = 0; i < 3; i++) {
        if (!push_front(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
        print_list(head);
    }

    free_list(head);
    return 0;
}
