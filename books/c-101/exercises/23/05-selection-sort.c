// Chapter 23 example: sort an array from low to high with selection sort.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o selection-sort exercises/23/05-selection-sort.c
// Run:     ./selection-sort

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

void selection_sort(int values[], size_t count) {
    for (size_t i = 0; i + 1 < count; i++) {
        // Find the smallest element from position i to the end.
        size_t smallest = i;
        for (size_t j = i + 1; j < count; j++) {
            if (values[j] < values[smallest]) {
                smallest = j;
            }
        }

        // Swap it into position i.
        int temp = values[i];
        values[i] = values[smallest];
        values[smallest] = temp;

        printf("After round %zu: ", i + 1);
        print_values(values, count);
    }
}

int main(void) {
    int numbers[6] = {29, 10, 14, 37, 13, 5};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    printf("Before:        ");
    print_values(numbers, count);
    selection_sort(numbers, count);
    return 0;
}
