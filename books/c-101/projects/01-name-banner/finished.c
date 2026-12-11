// Part 2 mini-project: ASCII Name Banner -- finished version.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o banner projects/01-name-banner/finished.c
// Run:     .\banner.exe

// Banner for: Keiko
// Written on: 2026-12-11

#include <stdio.h>

int main(void) {
    puts("+----------------------------------+");
    puts("|                                  |");
    puts("|          WELCOME, PLAYER         |");
    puts("|                                  |");
    printf("|             %-21s|\n", "KEIKO");  // name padded to 21 characters
    puts("|                                  |");
    puts("|      Press ENTER to begin        |");
    puts("|                                  |");
    puts("+----------------------------------+");
    return 0;
}
