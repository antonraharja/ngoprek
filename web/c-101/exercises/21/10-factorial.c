// Chapter 21 example: a recursive function, one that calls itself.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o factorial exercises/21/10-factorial.c
// Run:     ./factorial

#include <stdio.h>

long long factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main(void) {
    printf("4! = %lld\n", factorial(4));
    printf("10! = %lld\n", factorial(10));
    printf("20! = %lld\n", factorial(20));
    return 0;
}
