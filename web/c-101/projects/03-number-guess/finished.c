// Part 4 mini-project: Number Guess -- finished version.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o guess projects/03-number-guess/finished.c
// Run:     ./guess

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    char line[50] = "";

    srand(time(NULL));
    int target = rand() % 100 + 1;  // picked once, before the loop
    int attempts = 0;

    puts("I am thinking of a number between 1 and 100.");

    while (true) {
        printf("Guess: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nGame over. The number was %d.\n", target);
            break;
        }

        // Read-validate-repeat: a bad guess is not counted.
        int guess = 0;
        if (sscanf(line, "%d", &guess) != 1) {
            puts("That is not a number.");
            continue;
        }
        if (guess < 1 || guess > 100) {
            puts("Pick a number from 1 to 100.");
            continue;
        }

        attempts++;

        if (guess < target) {
            puts("Too low.");
        } else if (guess > target) {
            puts("Too high.");
        } else {
            printf("Correct! You got it in %d attempts.\n", attempts);
            break;
        }
    }
    return 0;
}
