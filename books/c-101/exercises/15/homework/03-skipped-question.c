// Homework 15, problem 3: The skipped question.
//
// This program asks for a level and then a character name, but it
// never waits for the name. Run it and watch. Then change how the
// level is read, so that both questions wait for an answer and the
// last line prints, for example:
//   Keiko Tanaka is level 7.
// Keep the fgets call for the name as it is.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o skipped exercises/15/homework/03-skipped-question.c
// Run:     .\skipped.exe

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    int level = 0;
    char name[50] = "";

    printf("Level: ");
    scanf("%d", &level);

    printf("Name:  ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("%s is level %d.\n", name, level);
    return 0;
}
