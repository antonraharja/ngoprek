// Chapter 34 example: appending at the end. A second pointer, tail, keeps
// the last node, so adding at the end does not need a walk through the
// whole list. The numbers come from the input and stay in that order.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o append exercises/34/03-append.c
// Run:     ./append
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

struct list {
    struct node *head;
    struct node *tail;
};

// Adds value in a new node at the end. Returns false, and changes
// nothing, when there is not enough memory.
bool list_append(struct list *list, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;
    n->next = NULL;

    if (list->tail == NULL) {           // empty: n is the first node too
        list->head = n;
    } else {
        list->tail->next = n;
    }
    list->tail = n;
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
    struct list numbers = {.head = NULL, .tail = NULL};
    char line[50] = "";
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            continue;
        }
        if (!list_append(&numbers, value)) {
            puts("Not enough memory.");
            free_list(numbers.head);
            return 1;
        }
    }

    print_list(numbers.head);
    free_list(numbers.head);
    return 0;
}
