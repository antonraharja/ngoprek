// Chapter 24 example: every function has its own local variables,
// and they start again on every call.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o own-variables exercises/24/02-own-variables.c
// Run:     ./own-variables

#include <stdio.h>

int sum_to(int n) {
    int total = 0;
    for (int i = 1; i <= n; i++) {
        total += i;
    }
    return total;
}

void visit(void) {
    int visits = 0;
    visits++;
    printf("Visit number %d\n", visits);
}

int main(void) {
    int total = sum_to(10);
    printf("1 + 2 + ... + 10 = %d\n", total);

    total = 99;
    printf("sum_to(4) = %d, main's total is still %d\n", sum_to(4), total);

    visit();
    visit();
    visit();
    return 0;
}
