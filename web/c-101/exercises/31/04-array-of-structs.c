// Chapter 31 example: exercises/23/08-parallel.c with one array of
// structs instead of two parallel arrays. players[i] is one player, and
// its name and score can no longer get out of step.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o array-of-structs exercises/31/04-array-of-structs.c
// Run:     ./array-of-structs

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

struct entry {
    char name[20];
    int score;
};

int main(void) {
    struct entry players[4] = {
        {"Ana", 82},
        {"Budi", 67},
        {"Keiko", 91},
        {"Mei", 74},
    };
    size_t count = sizeof(players) / sizeof(players[0]);
    char line[50] = "";

    size_t best = 0;
    for (size_t i = 0; i < count; i++) {
        printf("%-6s %3d\n", players[i].name, players[i].score);
        if (players[i].score > players[best].score) {
            best = i;
        }
    }
    printf("Best: %s with %d\n", players[best].name, players[best].score);

    printf("Look up a player: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    line[strcspn(line, "\n")] = '\0';

    bool found = false;
    for (size_t i = 0; i < count; i++) {
        if (strcmp(players[i].name, line) == 0) {
            printf("%s has %d points\n", players[i].name, players[i].score);
            found = true;
            break;
        }
    }
    if (!found) {
        printf("No player called %s\n", line);
    }
    return 0;
}
