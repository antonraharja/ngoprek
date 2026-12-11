// Chapter 21 example: return leaves every loop in the function at once.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o return-loops exercises/21/08-return-from-loops.c
// Run:     ./return-loops

#include <stdio.h>

void print_first_pair(int product) {
    for (int a = 1; a <= 9; a++) {
        for (int b = 1; b <= 9; b++) {
            if (a * b == product) {
                printf("%d = %d x %d\n", product, a, b);
                return;
            }
        }
    }
    printf("%d is not a product of two digits\n", product);
}

int main(void) {
    print_first_pair(12);
    print_first_pair(81);
    print_first_pair(13);
    return 0;
}
