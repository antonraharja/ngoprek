// Chapter 23 example: reverse an array in place by swapping pairs.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o reverse exercises/23/03-reverse.c
// Run:     ./reverse

#include <stdio.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", values[i]);
    }
    printf("\n");
}

void reverse(int values[], size_t count) {
    for (size_t i = 0; i < count / 2; i++) {
        size_t j = count - 1 - i;   // the partner from the other end
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }
}

int main(void) {
    int odd[5] = {1, 2, 3, 4, 5};
    int even[6] = {10, 20, 30, 40, 50, 60};

    reverse(odd, 5);
    print_values(odd, 5);

    reverse(even, 6);
    print_values(even, 6);
    return 0;
}
