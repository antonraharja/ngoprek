// Homework 35, problem 2: the account module.

#include <stdlib.h>
#include <string.h>

#include "account.h"

// Returns a new copy of text, or NULL. The caller must free it.
static char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

struct account *account_new(const char *owner) {
    struct account *a = malloc(sizeof *a);
    if (a == NULL) {
        return NULL;
    }
    a->owner = copy_string(owner);
    if (a->owner == NULL) {
        free(a);
        return NULL;
    }
    a->balance = 0;
    return a;
}

void account_free(struct account *a) {
    if (a == NULL) {
        return;
    }
    free(a->owner);
    free(a);
}
