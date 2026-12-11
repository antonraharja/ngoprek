// Homework 29, problem 2: Join with the exact size.
//
// Write
//   char *join(const char *words[], size_t count, const char *separator)
// that returns a new string from the heap with the words and the
// separator between them, or NULL. First add up the lengths, so that
// one malloc of exactly the right size is enough. Output:
//   [rock, paper, scissors] (21 characters)
//   [rock] (4 characters)
//   [] (0 characters)
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o join exercises/29/homework/02-join.c
// Run:     ./join

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TODO: write join here.

int main(void) {
    const char *moves[] = {"rock", "paper", "scissors"};

    // TODO: join all 3 moves with ", ", then only the first one, then
    // none (count 0). Print each result with its length and free it.
    printf("TODO: %s\n", moves[0]);
    return 0;
}
