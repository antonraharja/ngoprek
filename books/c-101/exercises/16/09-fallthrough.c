// Chapter 16 example: a case without break runs into the next one.
// This file compiles with a warning on purpose. Read the warning,
// run the program with 1, then add the missing break.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o fall exercises/16/09-fallthrough.c
// Run:     ./fall

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Medal place (1-3): ");
    fgets(line, sizeof line, stdin);
    int place = atoi(line);

    switch (place) {
    case 1:
        puts("Gold");
    case 2:
        puts("Silver");
        break;
    case 3:
        puts("Bronze");
        break;
    default:
        puts("No medal");
        break;
    }
    return 0;
}
