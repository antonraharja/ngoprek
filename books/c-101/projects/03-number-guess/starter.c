// Part 4 mini-project: Number Guess -- starter.
//
// Finish this file so it plays a game of "guess the number".
// See the chapter page (project-03-number-guess.html) for the full spec.
//
// As it is, the file reads one guess and prints one placeholder line.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o guess projects/03-number-guess/starter.c
// Run:     ./guess

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    char line[50] = "";

    // TODO: seed the generator with srand(time(NULL)), then pick the
    // target with rand() % 100 + 1. Do both once, here, before the loop.

    // TODO: declare an attempts counter, starting at 0.

    puts("I am thinking of a number between 1 and 100.");

    // TODO: put a while (true) loop around the lines below, so that it:
    //   1. prompts for a guess and reads the line (done for you below),
    //   2. leaves the program if fgets returns NULL (end of input),
    //   3. takes the number out of the line with sscanf; if that fails,
    //      or the number is not from 1 to 100, prints a message and
    //      goes back to the prompt with continue,
    //   4. adds 1 to attempts,
    //   5. uses if, else if, else to print "Too low.", "Too high.", or
    //      "Correct! You got it in N attempts." and leaves with break.
    printf("Guess: ");
    fgets(line, sizeof line, stdin);

    // Replace this placeholder line:
    printf("TODO: replace this line. You typed: %s", line);
    return 0;
}
