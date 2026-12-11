// Homework 24, problem 4: Tickets.
//
// Write a function
//   int next_ticket(void)
// that returns 1 the first time it is called, 2 the second time, and
// so on. It keeps its count in a static local variable; no global
// variable and no parameter.
// main reads names, one per line, until a blank line or the end of
// input, and prints a ticket for each name:
//   Name: Keiko
//   Ticket 1: Keiko
//   Name: Budi
//   Ticket 2: Budi
//   Name:
//   2 tickets given out.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o tickets exercises/24/homework/04-tickets.c
// Run:     ./tickets

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// TODO: write next_ticket here, above main.

int main(void) {
    // TODO: read names until a blank line or the end of input and
    // print a ticket for each, in place of this placeholder line:
    puts("TODO: replace this line");
    return 0;
}
