// Homework 22, problem 2 -- solution.
//
// The first loop fills the array from index 0 up. The second loop
// counts down with a size_t, so it stops before 0 and reads i - 1.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int numbers[5] = {0};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);
    char line[50] = "";

    for (size_t i = 0; i < count; i++) {
        printf("Number %zu: ", i + 1);
        fgets(line, sizeof line, stdin);
        numbers[i] = atoi(line);
    }

    printf("Reversed:");
    for (size_t i = count; i > 0; i--) {
        printf(" %d", numbers[i - 1]);
    }
    printf("\n");
    return 0;
}
