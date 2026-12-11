// Homework 32, problem 1: Bank account.
//
// struct account is defined below. Write:
//   void account_print(const struct account *a)
//   void account_deposit(struct account *a, int amount)
//   bool account_withdraw(struct account *a, int amount)
//       (returns false, and changes nothing, when the balance is too
//       small)
//   bool account_transfer(struct account *from, struct account *to, int amount)
//       (returns false, and changes nothing, when from has too little)
// main is written; remove the comment marks from its calls. Output:
//   Ana cannot withdraw 700.
//   Ana sent 300 to Budi.
//   Budi cannot send 900.
//   Ana      200
//   Budi     500
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o account exercises/32/homework/01-account.c
// Run:     ./account

#include <stdbool.h>
#include <stdio.h>

struct account {
    char owner[20];
    int balance;
};

// TODO: write the four functions here.

int main(void) {
    struct account ana = {.owner = "Ana", .balance = 500};
    struct account budi = {.owner = "Budi", .balance = 120};

    // account_deposit(&budi, 80);
    // if (!account_withdraw(&ana, 700)) {
    //     puts("Ana cannot withdraw 700.");
    // }
    // if (account_transfer(&ana, &budi, 300)) {
    //     puts("Ana sent 300 to Budi.");
    // }
    // if (!account_transfer(&budi, &ana, 900)) {
    //     puts("Budi cannot send 900.");
    // }
    //
    // account_print(&ana);
    // account_print(&budi);
    printf("TODO: %s %d, %s %d\n", ana.owner, ana.balance, budi.owner, budi.balance);
    return 0;
}
