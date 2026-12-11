// Chapter 26 example: read_in_range from Chapter 21 with a pointer
// parameter. The return value says whether a number was read; the
// number itself goes to the caller's variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-int exercises/26/04-read-int.c
// Run:     ./read-int

#include <stdbool.h>
#include <stdio.h>

bool read_in_range(const char prompt[], int low, int high, int *result) {
    char line[50] = "";
    int number = 0;

    printf("%s", prompt);
    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return false;
        }
        if (sscanf(line, "%d", &number) == 1 && number >= low && number <= high) {
            *result = number;
            return true;
        }
        printf("Enter a number from %d to %d: ", low, high);
    }
}

int main(void) {
    int level = 0;
    int lives = 0;

    if (!read_in_range("Level (1 to 99): ", 1, 99, &level)) {
        puts("No level given.");
        return 1;
    }
    if (!read_in_range("Lives (1 to 5): ", 1, 5, &lives)) {
        puts("No lives given.");
        return 1;
    }

    printf("Starting at level %d with %d lives\n", level, lives);
    return 0;
}
