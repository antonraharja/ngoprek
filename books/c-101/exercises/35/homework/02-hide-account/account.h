// Homework 35, problem 2: the header of the account module. The struct
// is defined here, so main.c can reach every member. Move it to
// account.c and keep only a declaration here.

#ifndef ACCOUNT_H
#define ACCOUNT_H

struct account {
    char *owner;            // owned by the account
    long long balance;      // in rupiah, never below 0
};

// Returns a new account with a copy of owner and a balance of 0, or
// NULL when there is not enough memory. The caller must free it with
// account_free.
struct account *account_new(const char *owner);

// Frees the account and its owner's name. Accepts NULL.
void account_free(struct account *a);

#endif
