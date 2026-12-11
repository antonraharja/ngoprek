// Homework 34, problem 4: Fix the list.
//
// The program builds a list, takes the first two numbers off the front,
// removes two more, and prints what is left. It has three memory bugs,
// one in each of push_front, pop_front and remove_value. GCC finds the
// first one: fix the warning before anything else. Then run it with
// AddressSanitizer as below, fix the bug in the first report, run again,
// and repeat until the run ends with no report. The fixed program prints:
//   5 -> 10 -> 15 -> 20 -> 25 -> 30 -> NULL
//   Popped 5
//   Popped 10
//   15 -> 20 -> 25 -> 30 -> NULL
//   20 -> 30 -> NULL
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o fix-list exercises/34/homework/04-fix-list.c
// Run:     ./fix-list

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

bool push_front(struct node **head, int value) {
    struct node *n = malloc(sizeof n);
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
    if (prev != NULL) {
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
