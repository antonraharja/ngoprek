// Homework 20, problem 1 -- solution.
//
// Accumulate with *= instead of +=. The product starts at 1, because
// starting at 0 would make every product 0. 20! is far larger than
// the largest int, so the product is a long long.

#include <stdio.h>

int main(void) {
    long long product = 1;

    for (int i = 1; i <= 20; i++) {
        product *= i;
    }

    printf("20! = %lld\n", product);
    return 0;
}
