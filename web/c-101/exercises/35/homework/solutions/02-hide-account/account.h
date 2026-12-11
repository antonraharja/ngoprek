// Homework 35, problem 2 -- solution: the header. struct account is only
// declared here, so other files can hold a pointer to an account but
// cannot reach its members. Every change goes through a function, and
// the rule "never below 0" is kept in one place.

#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <stdbool.h>

struct account;

// Returns a new account with a copy of owner and a balance of 0, or
// NULL when there is not enough memory. The caller must free it with
// account_free.
struct account *account_new(const char *owner);

// Frees the account and its owner's name. Accepts NULL.
void account_free(struct account *a);

// Returns the owner's name. It belongs to the account: do not free it,
// and do not use it after account_free.
const char *account_owner(const struct account *a);

// Returns the balance in rupiah.
long long account_balance(const struct account *a);

// Adds amount to the balance. Returns false, and changes nothing, when
// amount is not above 0.
bool account_deposit(struct account *a, long long amount);

// Takes amount from the balance. Returns false, and changes nothing,
// when amount is not above 0 or is more than the balance.
bool account_withdraw(struct account *a, long long amount);

#endif
