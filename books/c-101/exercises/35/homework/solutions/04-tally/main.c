// Homework 35, challenge -- solution: main.c, unchanged.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o votes exercises/35/homework/solutions/04-tally/main.c exercises/35/homework/solutions/04-tally/tally.c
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
