// Chapter 16 example: switch on a char, with break and default.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o menu exercises/16/08-switch.c
// Run:     ./menu

#include <stdio.h>

int main(void) {
    char line[50] = "";

    puts("n) New game");
    puts("l) Load game");
    puts("q) Quit");
    printf("Choice: ");
    fgets(line, sizeof line, stdin);
    char choice = line[0];

    switch (choice) {
    case 'n':
    case 'N':
        puts("Starting a new game.");
        break;
    case 'l':
    case 'L':
        puts("Loading.");
        break;
    case 'q':
    case 'Q':
        puts("Goodbye.");
        break;
    case '\n':
        puts("Nothing chosen.");
        break;
    default:
        printf("No option '%c'.\n", choice);
        break;
    }
    return 0;
}
