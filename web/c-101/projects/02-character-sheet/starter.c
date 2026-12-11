// Part 3 mini-project: Character Sheet -- starter.
//
// Finish this file so it asks five questions and prints a character
// sheet. See the chapter page (project-02-character-sheet.html) for
// the full spec.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sheet projects/02-character-sheet/starter.c
// Run:     .\sheet.exe

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char name[50] = "";

    // The first question is done for you.
    printf("Name:  ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    // TODO: ask for the class the same way, into its own char array.

    // TODO: ask for level, HP and MP. Read each line into a char array
    // and convert it with atoi.

    // TODO: compute power = hp + mp * 2 + level * 10.

    // TODO: compute HP per level as a double (cast before dividing).

    // TODO: build the title "<name> the <class>" with snprintf into a
    // char array of 104 (49 + 5 + 49 + 1).

    // TODO: print the sheet. Replace this placeholder line with the
    // first border:
    // +------------------------------------+
    puts("TODO: replace this line");

    return 0;
}
