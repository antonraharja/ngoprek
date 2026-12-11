// Chapter 32 example: a struct with a pointer to its own type. Each
// node holds a value and the address of the next node; the last one
// holds NULL. Chapter 34 builds whole lists from this.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o node exercises/32/06-node.c
// Run:     ./node

#include <stdio.h>

struct node {
    int value;
    struct node *next;
};

int main(void) {
    struct node third = {.value = 30, .next = NULL};
    struct node second = {.value = 20, .next = &third};
    struct node first = {.value = 10, .next = &second};

    for (const struct node *n = &first; n != NULL; n = n->next) {
        printf("%d at %p, next %p\n", n->value, (void *) n, (void *) n->next);
    }
    return 0;
}
