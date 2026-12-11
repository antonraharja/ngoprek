// Chapter 34 example: finding a value, and removing the first node that
// holds it. remove_value walks with prev and cur like insert_sorted, then
// links prev past cur and frees cur.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o find-remove exercises/34/05-find-remove.c
// Run:     ./find-remove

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

// Returns the first node that holds value, or NULL if there is none.
const struct node *find(const struct node *head, int value) {
    for (const struct node *n = head; n != NULL; n = n->next) {
        if (n->value == value) {
            return n;
        }
    }
    return NULL;
}

// Removes and frees the first node that holds value. Returns false if
// there is none.
bool remove_value(struct node **head, int value) {
    struct node *prev = NULL;
    struct node *cur = *head;
    while (cur != NULL && cur->value != value) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL) {                  // walked off the end: not found
        return false;
    }
    if (prev == NULL) {                 // cur is the first node
        *head = cur->next;
    } else {
        prev->next = cur->next;
    }
    free(cur);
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

    const int wanted[2] = {19, 8};
    for (size_t i = 0; i < 2; i++) {
        const struct node *found = find(head, wanted[i]);
        if (found != NULL) {
            printf("find %d: found, next is %d\n", wanted[i], found->next->value);
        } else {
            printf("find %d: not found\n", wanted[i]);
        }
    }

    const int doomed[4] = {3, 25, 42, 8};
    for (size_t i = 0; i < 4; i++) {
        bool removed = remove_value(&head, doomed[i]);
        printf("remove %2d (%d): ", doomed[i], removed);
        print_list(head);
    }

    free_list(head);
    return 0;
}
