// Chapter 12 example: the range of int, and what happens past it.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o limits exercises/12/05-limits.c
// Run:     .\limits.exe

#include <limits.h>
#include <stdio.h>

int main(void) {
    printf("int:       %d to %d\n", INT_MIN, INT_MAX);
    printf("long long: %lld to %lld\n", LLONG_MIN, LLONG_MAX);

    long long big = INT_MAX;
    big = big + 1;              // fits easily in a long long
    printf("INT_MAX + 1 as long long: %lld\n", big);

    int coins = INT_MAX;
    coins = coins + 1;          // overflow: undefined behavior
    printf("INT_MAX + 1 as int: %d\n", coins);
    return 0;
}
