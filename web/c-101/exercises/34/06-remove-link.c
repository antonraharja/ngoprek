// Chapter 34 example: remove_value written with a pointer to a link. link
// points to the pointer that leads to the current node: first to head,
// then to the next member of each node. Changing *link changes that
// pointer, so the first node needs no case of its own.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o remove-link exercises/34/06-remove-link.c
// Run:     ./remove-link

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

// Removes and frees the first node that holds value. Returns false if
// there is none.
bool remove_value(struct node **head, int value) {
    struct node **link = head;
    while (*link != NULL && (*link)->value != value) {
        link = &(*link)->next;
    }

    if (*link == NULL) {
        return false;
    }
    struct node *doomed = *link;
    *link = doomed->next;
    free(doomed);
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
    const int values[5] = {42, 25, 19, 7, 3};
    for (size_t i = 0; i < 5; i++) {
        if (!push_front(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
    }
    print_list(head);

    const int doomed[4] = {3, 25, 42, 8};
    for (size_t i = 0; i < 4; i++) {
        bool removed = remove_value(&head, doomed[i]);
        printf("remove %2d (%d): ", doomed[i], removed);
        print_list(head);
    }

    free_list(head);
    return 0;
}
