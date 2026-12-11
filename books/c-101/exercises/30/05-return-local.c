// Chapter 30 example: this program has a bug on purpose. lowest_of
// returns the address of its local variable lowest, through a second
// pointer, so GCC does not warn. Without AddressSanitizer the program
// prints the right number, because nothing has reused that memory yet.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o return-local exercises/30/05-return-local.c
// Run:     ./return-local

#include <stdio.h>

int *lowest_of(const int values[], size_t count) {
    int lowest = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < lowest) {
            lowest = values[i];
        }
    }
    int *result = &lowest;
    return result;                      // BUG: lowest ends with the call
}

int main(void) {
    int temps[5] = {31, 28, 33, 27, 30};
    int *lowest = lowest_of(temps, 5);
    printf("Lowest: %d\n", *lowest);
    return 0;
}
