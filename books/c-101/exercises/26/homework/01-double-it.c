// Homework 26, problem 1: Double it.
//
// Write two functions that change a variable of the caller:
//   void double_it(int *value)              doubles the variable
//   void add_to(int *total, int amount)     adds amount to the variable
// Then use them in main so that the program prints:
//   coins: 7
//   coins after double_it: 14
//   coins after double_it: 28
//   total: 25
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o double-it exercises/26/homework/01-double-it.c
// Run:     ./double-it

#include <stdio.h>

// TODO: write double_it and add_to here.

int main(void) {
    int coins = 7;
    int total = 0;

    printf("coins: %d\n", coins);
    // TODO: call double_it twice, printing coins after each call.
    // TODO: call add_to three times to add 5, 12 and 8 to total.
    printf("total: %d\n", total);
    return 0;
}
