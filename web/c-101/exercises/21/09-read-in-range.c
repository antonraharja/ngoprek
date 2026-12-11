// Chapter 21 example: the read-validate-repeat loop moved into a function.
// read_in_range returns a number from low to high, or low - 1 when the
// input has run out.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-range exercises/21/09-read-in-range.c
// Run:     ./read-range

#include <stdbool.h>
#include <stdio.h>

int read_in_range(int low, int high) {
    char line[50] = "";
    int number = 0;

    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return low - 1;
        }
        if (sscanf(line, "%d", &number) == 1 && number >= low && number <= high) {
            return number;
        }
        printf("Enter a number from %d to %d: ", low, high);
    }
}

int main(void) {
    printf("Level (1 to 99): ");
    int level = read_in_range(1, 99);
    if (level < 1) {
        puts("No level given.");
        return 1;
    }

    printf("Lives (1 to 5): ");
    int lives = read_in_range(1, 5);
    if (lives < 1) {
        puts("No lives given.");
        return 1;
    }

    printf("Starting at level %d with %d lives\n", level, lives);
    return 0;
}
