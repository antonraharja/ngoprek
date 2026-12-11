// Homework 18, problem 4 -- solution.
//
// The question has to be asked once before the answer can be checked,
// so the check sits at the bottom, in do ... while. fgets gives NULL
// when the input has ended; without that check the loop would ask
// forever.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int level = 0;
    bool valid = false;

    do {
        printf("Level (1-5): ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nNo more input.\n");
            return 1;
        }
        valid = sscanf(line, "%d", &level) == 1 && level >= 1 && level <= 5;
        if (!valid) {
            printf("Levels go from 1 to 5.\n");
        }
    } while (!valid);

    printf("Starting level %d.\n", level);
    return 0;
}
