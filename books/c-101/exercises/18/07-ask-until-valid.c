// Chapter 18 example: ask again until the answer is valid, with
// do ... while.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o ask exercises/18/07-ask-until-valid.c
// Run:     ./ask

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int number = 0;
    bool valid = false;

    do {
        printf("Pick a number from 1 to 10: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nNo more input.\n");
            return 1;
        }
        valid = sscanf(line, "%d", &number) == 1 && number >= 1 && number <= 10;
        if (!valid) {
            printf("That is not a whole number from 1 to 10.\n");
        }
    } while (!valid);

    printf("You picked %d.\n", number);
    return 0;
}
