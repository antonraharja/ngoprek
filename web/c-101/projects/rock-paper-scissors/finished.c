// Part 4 mini-project: Rock-Paper-Scissors -- finished version.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o rps projects/rock-paper-scissors/finished.c
// Run:     ./rps

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(void) {
    char line[50] = "";
    int wins = 0;
    int losses = 0;
    int ties = 0;

    srand(time(NULL));

    puts("Rock-Paper-Scissors. Type r, p or s (or rock, paper, scissors).");
    puts("Type q or quit to stop.");

    while (true) {
        printf("\nYour move: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            break;
        }
        line[strcspn(line, "\n")] = '\0';

        // Lower case, so that R, Rock and ROCK all match.
        for (size_t i = 0; line[i] != '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // The player's move as one character: 'r', 'p' or 's'.
        char player = ' ';
        if (strcmp(line, "r") == 0 || strcmp(line, "rock") == 0) {
            player = 'r';
        } else if (strcmp(line, "p") == 0 || strcmp(line, "paper") == 0) {
            player = 'p';
        } else if (strcmp(line, "s") == 0 || strcmp(line, "scissors") == 0) {
            player = 's';
        } else if (strcmp(line, "q") == 0 || strcmp(line, "quit") == 0) {
            break;
        } else {
            puts("Type r, p, s or q.");
            continue;
        }

        // The computer's move, printed as a word.
        char computer = ' ';
        switch (rand() % 3) {
        case 0:
            computer = 'r';
            puts("The computer plays rock.");
            break;
        case 1:
            computer = 'p';
            puts("The computer plays paper.");
            break;
        default:
            computer = 's';
            puts("The computer plays scissors.");
            break;
        }

        if (player == computer) {
            puts("A tie.");
            ties++;
        } else if ((player == 'r' && computer == 's') ||
                   (player == 'p' && computer == 'r') ||
                   (player == 's' && computer == 'p')) {
            puts("You win this round.");
            wins++;
        } else {
            puts("The computer wins this round.");
            losses++;
        }

        printf("Score: you %d, computer %d, ties %d\n", wins, losses, ties);
    }

    printf("\nFinal score: you %d, computer %d, ties %d\n", wins, losses, ties);
    if (wins > losses) {
        puts("You win the match.");
    } else if (losses > wins) {
        puts("The computer wins the match.");
    } else {
        puts("The match is a draw.");
    }
    return 0;
}
