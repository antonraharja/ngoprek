// Chapter 09 example: a table lined up with field widths.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o table exercises/09/02-aligned-table.c
// Run:     .\table.exe

#include <stdio.h>

int main(void) {
    printf("%-8s %5s %5s\n", "Name", "Level", "HP");
    printf("%-8s %5d %5d\n", "Keiko", 7, 95);
    printf("%-8s %5d %5d\n", "Bo", 12, 140);
    printf("%-8s %5d %5d\n", "Amara", 3, 8);
    return 0;
}
