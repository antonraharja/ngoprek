// Chapter 23 example: parallel arrays. Index i in names and index i in
// scores belong to the same player.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parallel exercises/23/08-parallel.c
// Run:     ./parallel

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char names[4][20] = {"Ana", "Budi", "Keiko", "Mei"};
    int scores[4] = {82, 67, 91, 74};
    size_t count = sizeof(scores) / sizeof(scores[0]);
    char line[50] = "";

    size_t best = 0;
    for (size_t i = 0; i < count; i++) {
        printf("%-6s %3d\n", names[i], scores[i]);
        if (scores[i] > scores[best]) {
            best = i;
        }
    }
    printf("Best: %s with %d\n", names[best], scores[best]);

    printf("Look up a player: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    bool found = false;
    for (size_t i = 0; i < count; i++) {
        if (strcmp(names[i], line) == 0) {
            printf("%s has %d points\n", names[i], scores[i]);
            found = true;
            break;
        }
    }
    if (!found) {
        printf("No player called %s\n", line);
    }
    return 0;
}
