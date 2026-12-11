// Chapter 21 example: a function that returns a bool, with early returns.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o is-prime exercises/21/07-is-prime.c
// Run:     ./is-prime

#include <stdbool.h>
#include <stdio.h>

bool is_prime(int n) {
    if (n < 2) {
        return false;
    }
    for (int d = 2; d * d <= n; d++) {
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}

int main(void) {
    printf("Primes up to 50:");
    for (int n = 1; n <= 50; n++) {
        if (is_prime(n)) {
            printf(" %d", n);
        }
    }
    printf("\n");
    return 0;
}
