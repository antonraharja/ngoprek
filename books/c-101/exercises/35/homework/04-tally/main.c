// Homework 35, challenge: Tally. This file is finished; so is
// test_tally.c. Write tally.h and tally.c.
//
// A tally counts how often each different text was added, such as the
// votes for each name. Work out the interface from how this file and
// test_tally.c use it: the type, the seven functions, their parameters
// and return types. Then write tally.h, with a comment on every
// function (what it does, who frees, what happens on failure), and
// tally.c, with an opaque struct tally that keeps a copy of each key.
// The program does not build until both exist. Then:
//   printf 'Ana\nBudi\nAna\nKeiko\n\nBudi\nAna\n' | ./votes
//   Ana      3
//   Budi     2
//   Keiko    1
//   6 votes for 3 names
// and the tests print "All tally tests passed." with no report from
// AddressSanitizer.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o votes exercises/35/homework/04-tally/main.c exercises/35/homework/04-tally/tally.c
// Run:     ./votes
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <string.h>

#include "tally.h"

int main(void) {
    struct tally *votes = tally_new();
    if (votes == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    char line[50] = "";
    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (!tally_add(votes, line)) {
            puts("Not enough memory.");
            tally_free(votes);
            return 1;
        }
    }

    for (size_t i = 0; i < tally_size(votes); i++) {
        const char *name = tally_key(votes, i);
        printf("%-8s %zu\n", name, tally_get(votes, name));
    }
    printf("%zu votes for %zu names\n", tally_total(votes), tally_size(votes));

    tally_free(votes);
    return 0;
}
