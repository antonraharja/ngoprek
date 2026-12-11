// Homework 27, problem 2 -- solution.
//
// left and right point into the same array, so they can be compared.
// While left < right there is a pair to swap. For an odd count they
// meet on the middle element, which stays where it is. An empty array
// returns first: values + count - 1 would point before the array.

#include <stdio.h>

void print_values(const int *values, size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", values[i]);
    }
}

void reverse(int *values, size_t count) {
    if (count == 0) {
        return;
    }
    int *left = values;
    int *right = values + count - 1;
    while (left < right) {
        int temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }
}

void show(int *values, size_t count) {
    print_values(values, count);
    printf(" -> ");
    reverse(values, count);
    print_values(values, count);
    printf("\n");
}

int main(void) {
    int odd[5] = {1, 2, 3, 4, 5};
    int even[4] = {10, 20, 30, 40};
    int one[1] = {7};

    show(odd, sizeof(odd) / sizeof(odd[0]));
    show(even, sizeof(even) / sizeof(even[0]));
    show(one, sizeof(one) / sizeof(one[0]));
    return 0;
}
