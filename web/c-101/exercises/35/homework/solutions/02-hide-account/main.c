// Homework 35, problem 2 -- solution: main.c uses only the functions in
// account.h. The checks moved into account_deposit and account_withdraw,
// so main.c only decides what to print.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o account exercises/35/homework/solutions/02-hide-account/main.c exercises/35/homework/solutions/02-hide-account/account.c
// Run:     ./account

#include <stdio.h>

#include "account.h"

// Deposits amount and prints the result.
static void deposit(struct account *a, long long amount) {
    if (account_deposit(a, amount)) {
        printf("%s deposits %lld: balance %lld\n",
               account_owner(a), amount, account_balance(a));
    } else {
        printf("%s cannot deposit %lld.\n", account_owner(a), amount);
    }
}

// Withdraws amount and prints the result.
static void withdraw(struct account *a, long long amount) {
    if (account_withdraw(a, amount)) {
        printf("%s withdraws %lld: balance %lld\n",
               account_owner(a), amount, account_balance(a));
    } else {
        printf("%s cannot withdraw %lld (balance %lld).\n",
               account_owner(a), amount, account_balance(a));
    }
}

int main(void) {
    struct account *ana = account_new("Ana");
    struct account *budi = account_new("Budi");
    if (ana == NULL || budi == NULL) {
        puts("Not enough memory.");
        account_free(ana);
        account_free(budi);
        return 1;
    }

    deposit(ana, 500000);
    deposit(budi, 120000);
    withdraw(ana, 200000);
    withdraw(budi, 150000);
    deposit(budi, -5000);

    printf("Total: %lld\n", account_balance(ana) + account_balance(budi));

    account_free(ana);
    account_free(budi);
    return 0;
}
