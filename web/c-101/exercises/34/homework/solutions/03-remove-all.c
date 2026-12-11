// Homework 34, problem 3 -- solution.
//
// The walk is the one from remove_value, but it does not stop at the
// first match. After a removal, prev stays where it is: the node after
// it is now the one that came after cur, and it has not been checked
// yet. Only when cur is kept does prev move forward.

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

// Removes and frees every node that holds value. Returns how many.
size_t remove_all(struct node **head, int value) {
    size_t removed = 0;
    struct node *prev = NULL;
    struct node *cur = *head;

    while (cur != NULL) {
        struct node *next = cur->next;
        if (cur->value == value) {
            if (prev == NULL) {
                *head = next;
            } else {
                prev->next = next;
            }
            free(cur);
            removed++;
        } else {
            prev = cur;
        }
        cur = next;
    }
    return removed;
}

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
    size_t removed = remove_all(&a, 7);
    printf("Removed %zu: ", removed);
    print_list(a);

    print_list(b);
    removed = remove_all(&b, 7);
    printf("Removed %zu: ", removed);
    print_list(b);

    removed = remove_all(&b, 7);
    printf("Removed %zu: ", removed);
    print_list(b);

    free_list(a);
    free_list(b);
    return 0;
}
