// Homework 34, problem 4 -- solution.
//
// Three fixes, in the order the tools found them:
// 1. push_front: malloc(sizeof n) is the size of a pointer, 8 bytes, not
//    of a node, 16. GCC warned (-Walloc-size). Now malloc(sizeof *n).
// 2. remove_value: when the value is in the first node, prev is NULL and
//    nothing pointed head past the freed node. AddressSanitizer reported
//    a heap-use-after-free at the next walk. Now *head = cur->next.
// 3. pop_front: the node was unlinked but never freed. LeakSanitizer
//    reported it at the end. Now free(first), after its value and next
//    have been read.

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

// Takes the first node off the list and stores its value in *value.
// Returns false for an empty list.
bool pop_front(struct node **head, int *value) {
    struct node *first = *head;
    if (first == NULL) {
        return false;
    }
    *value = first->value;
    *head = first->next;
    free(first);
    return true;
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

    if (cur == NULL) {
        return false;
    }
    if (prev == NULL) {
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
    for (int value = 30; value > 0; value -= 5) {
        if (!push_front(&head, value)) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
    }
    print_list(head);

    int value = 0;
    for (int i = 0; i < 2; i++) {
        if (pop_front(&head, &value)) {
            printf("Popped %d\n", value);
        }
    }
    print_list(head);

    remove_value(&head, 15);
    remove_value(&head, 25);
    print_list(head);

    free_list(head);
    return 0;
}
