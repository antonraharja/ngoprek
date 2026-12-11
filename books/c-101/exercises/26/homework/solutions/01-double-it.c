// Homework 26, problem 1 -- solution.
//
// Each function receives the address of the caller's variable and
// changes the variable through *. The call passes &coins, not coins.

#include <stdio.h>

void double_it(int *value) {
    *value *= 2;
}

void add_to(int *total, int amount) {
    *total += amount;
}

int main(void) {
    int coins = 7;
    int total = 0;

    printf("coins: %d\n", coins);
    double_it(&coins);
    printf("coins after double_it: %d\n", coins);
    double_it(&coins);
    printf("coins after double_it: %d\n", coins);

    add_to(&total, 5);
    add_to(&total, 12);
    add_to(&total, 8);
    printf("total: %d\n", total);
    return 0;
}
