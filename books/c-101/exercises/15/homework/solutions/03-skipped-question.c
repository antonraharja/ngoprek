// Homework 15, problem 3 -- solution.
//
// scanf("%d") stopped before the newline, and fgets read that newline
// as an empty answer. Reading the level with fgets as well takes the
// whole line, newline included, so the name question waits.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    int level = 0;
    char name[50] = "";
    char line[50] = "";

    printf("Level: ");
    fgets(line, sizeof line, stdin);
    level = atoi(line);

    printf("Name:  ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("%s is level %d.\n", name, level);
    return 0;
}
