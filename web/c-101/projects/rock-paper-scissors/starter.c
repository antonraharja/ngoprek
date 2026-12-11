// Part 4 mini-project: Rock-Paper-Scissors -- starter.
//
// Finish this file so it plays rounds of rock-paper-scissors against
// the computer until the player quits. See the chapter page
// (project-rock-paper-scissors.html) for the full spec.
//
// As it is, the file reads one move and prints one placeholder line.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o rps projects/rock-paper-scissors/starter.c
// Run:     ./rps

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(void) {
    char line[50] = "";

    // TODO: seed the generator once, and declare three counters: wins,
    // losses and ties.

    puts("Rock-Paper-Scissors. Type r, p or s (or rock, paper, scissors).");
    puts("Type q or quit to stop.");

    // TODO: put a while (true) loop around the lines below, so that it:
    //   1. prompts and reads a line (done for you below); at the end of
    //      input (fgets returns NULL), leave the loop,
    //   2. turns every character of the line to lower case,
    //   3. turns the answer into one char, 'r', 'p' or 's', with an if
    //      chain and strcmp; q or quit leaves the loop; anything else
    //      prints a message and goes back to the prompt with continue,
    //   4. picks the computer's move with a switch on rand() % 3 and
    //      prints it,
    //   5. decides tie, win or loss, adds 1 to the right counter and
    //      prints the score.
    // After the loop, print the final score and who won the match.
    printf("\nYour move: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    // Replace this placeholder line:
    printf("TODO: replace this line. You typed: %s\n", line);
    return 0;
}
