// Homework 21, problem 3 -- solution.
//
// Two guards with early returns handle the out-of-range cases. When
// neither fires, x is already in range and is returned unchanged.

#include <stdio.h>

int clamp(int x, int low, int high) {
    if (x < low) {
        return low;
    }
    if (x > high) {
        return high;
    }
    return x;
}

int main(void) {
    printf("clamp(-5, 0, 100) = %d\n", clamp(-5, 0, 100));
    printf("clamp(150, 0, 100) = %d\n", clamp(150, 0, 100));
    printf("clamp(42, 0, 100) = %d\n", clamp(42, 0, 100));
    return 0;
}
