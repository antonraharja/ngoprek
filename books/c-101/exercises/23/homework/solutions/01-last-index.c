// Homework 23, problem 1 -- solution.
//
// The loop counts down with a size_t from count to 1 and reads i - 1,
// so it never needs i >= 0, which is always true for a size_t. The
// first match met from the end is the last one in the array.

#include <stdio.h>

int last_index(const int values[], size_t count, int target) {
    for (size_t i = count; i > 0; i--) {
        if (values[i - 1] == target) {
            return (int) (i - 1);
        }
    }
    return -1;
}

int main(void) {
    int readings[8] = {4, 7, 2, 7, 9, 2, 7, 1};
    size_t count = sizeof(readings) / sizeof(readings[0]);
    int targets[3] = {7, 2, 5};

    for (size_t i = 0; i < 3; i++) {
        int index = last_index(readings, count, targets[i]);
        if (index != -1) {
            printf("Last %d at index %d\n", targets[i], index);
        } else {
            printf("No %d\n", targets[i]);
        }
    }
    return 0;
}
