// Chapter 20 example: ask again until the answer is valid.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o validate exercises/20/07-validate.c
// Run:     ./validate

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int level = 0;

    while (true) {
        printf("Level (1 to 99): ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nNo level given.\n");
            return 1;
        }
        if (sscanf(line, "%d", &level) == 1 && level >= 1 && level <= 99) {
            break;
        }
        puts("That is not a level from 1 to 99.");
    }

    printf("Level set to %d\n", level);
    return 0;
}
