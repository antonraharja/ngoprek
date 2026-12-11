// Homework 10, problem 4 -- solution.
//
// Fixes:
//   1. "95" changed to 95, a number for %d.
//   2. The lone % before \n changed to %%.

#include <stdio.h>

int main(void) {
    printf("%s has %d HP\n", "Keiko", 95);
    printf("Accuracy: %d%%\n", 90);
    return 0;
}
