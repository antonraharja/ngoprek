// Homework 35, problem 2 -- solution: the account module, now with the
// struct definition and the four new functions.

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "account.h"

struct account {
    char *owner;            // owned by the account
    long long balance;      // in rupiah, never below 0
};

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

const char *account_owner(const struct account *a) {
    return a->owner;
}

long long account_balance(const struct account *a) {
    return a->balance;
}

bool account_deposit(struct account *a, long long amount) {
    if (amount <= 0) {
        return false;
    }
    a->balance += amount;
    return true;
}

bool account_withdraw(struct account *a, long long amount) {
    if (amount <= 0 || amount > a->balance) {
        return false;
    }
    a->balance -= amount;
    return true;
}
