// Homework 32, problem 1 -- solution.
//
// Functions that change an account take struct account *, and
// account_print, which only reads, takes const struct account *.
// account_withdraw checks before it changes anything, so a refused
// withdrawal leaves the balance as it was. account_transfer is built
// from the other two: it can only deposit what it could withdraw.

#include <stdbool.h>
#include <stdio.h>

struct account {
    char owner[20];
    int balance;
};

void account_print(const struct account *a) {
    printf("%-6s %5d\n", a->owner, a->balance);
}

void account_deposit(struct account *a, int amount) {
    a->balance += amount;
}

// Takes amount out of the account. Returns false, and changes nothing,
// when the balance is too small.
bool account_withdraw(struct account *a, int amount) {
    if (amount > a->balance) {
        return false;
    }
    a->balance -= amount;
    return true;
}

// Moves amount from one account to the other. Returns false, and
// changes nothing, when from has too little.
bool account_transfer(struct account *from, struct account *to, int amount) {
    if (!account_withdraw(from, amount)) {
        return false;
    }
    account_deposit(to, amount);
    return true;
}

int main(void) {
    struct account ana = {.owner = "Ana", .balance = 500};
    struct account budi = {.owner = "Budi", .balance = 120};

    account_deposit(&budi, 80);
    if (!account_withdraw(&ana, 700)) {
        puts("Ana cannot withdraw 700.");
    }
    if (account_transfer(&ana, &budi, 300)) {
        puts("Ana sent 300 to Budi.");
    }
    if (!account_transfer(&budi, &ana, 900)) {
        puts("Budi cannot send 900.");
    }

    account_print(&ana);
    account_print(&budi);
    return 0;
}
