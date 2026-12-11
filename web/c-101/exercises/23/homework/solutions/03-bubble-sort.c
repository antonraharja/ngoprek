// Homework 23, problem 3 -- solution.
//
// Each pass compares values[i] with values[i + 1] for every i up to the
// second-to-last element. swapped records whether the pass changed
// anything; a pass without a swap means the array is sorted.

#include <stdbool.h>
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

void bubble_sort(int values[], size_t count) {
    int pass = 0;
    bool swapped = true;

    while (swapped) {
        swapped = false;
        for (size_t i = 0; i + 1 < count; i++) {
            if (values[i] > values[i + 1]) {
                int temp = values[i];
                values[i] = values[i + 1];
                values[i + 1] = temp;
                swapped = true;
            }
        }
        pass++;
        printf("Pass %d: ", pass);
        print_values(values, count);
    }
}

int main(void) {
    int numbers[6] = {29, 10, 14, 37, 13, 5};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    printf("Before: ");
    print_values(numbers, count);
    bubble_sort(numbers, count);
    return 0;
}
