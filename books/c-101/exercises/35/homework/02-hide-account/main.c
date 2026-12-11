// Homework 35, problem 2: Hide the struct.
//
// main.c reaches into struct account: it reads the owner and the
// balance, and it changes the balance itself, including the check that
// a balance never goes below 0. Any other program using the module
// would have to repeat that check, and could forget it.
//
// Make struct account opaque:
//   1. In account.h, replace the struct definition with "struct account;"
//      and declare four new functions, each with a comment:
//        const char *account_owner(const struct account *a);
//        long long account_balance(const struct account *a);
//        bool account_deposit(struct account *a, long long amount);
//        bool account_withdraw(struct account *a, long long amount);
//      Deposit and withdraw return false, and change nothing, for an
//      amount that is not above 0; withdraw also for an amount above
//      the balance.
//   2. Move the struct definition to account.c and write the functions.
//   3. Change main.c to use only the functions. The output must stay
//      exactly the same:
//   Ana deposits 500000: balance 500000
//   Budi deposits 120000: balance 120000
//   Ana withdraws 200000: balance 300000
//   Budi cannot withdraw 150000 (balance 120000).
//   Budi cannot deposit -5000.
//   Total: 420000
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o account exercises/35/homework/02-hide-account/main.c exercises/35/homework/02-hide-account/account.c
// Run:     ./account

#include <stdio.h>

#include "account.h"

int main(void) {
    struct account *ana = account_new("Ana");
    struct account *budi = account_new("Budi");
    if (ana == NULL || budi == NULL) {
        puts("Not enough memory.");
        account_free(ana);
        account_free(budi);
        return 1;
    }

    ana->balance += 500000;
    printf("%s deposits 500000: balance %lld\n", ana->owner, ana->balance);
    budi->balance += 120000;
    printf("%s deposits 120000: balance %lld\n", budi->owner, budi->balance);

    if (ana->balance >= 200000) {
        ana->balance -= 200000;
        printf("%s withdraws 200000: balance %lld\n", ana->owner, ana->balance);
    } else {
        printf("%s cannot withdraw 200000 (balance %lld).\n", ana->owner, ana->balance);
    }

    if (budi->balance >= 150000) {
        budi->balance -= 150000;
        printf("%s withdraws 150000: balance %lld\n", budi->owner, budi->balance);
    } else {
        printf("%s cannot withdraw 150000 (balance %lld).\n", budi->owner, budi->balance);
    }

    long long amount = -5000;
    if (amount > 0) {
        budi->balance += amount;
        printf("%s deposits %lld: balance %lld\n", budi->owner, amount, budi->balance);
    } else {
        printf("%s cannot deposit %lld.\n", budi->owner, amount);
    }

    printf("Total: %lld\n", ana->balance + budi->balance);

    account_free(ana);
    account_free(budi);
    return 0;
}
