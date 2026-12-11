// Chapter 28 example: two ways to keep a list of strings. An array of
// const char pointers to literals, and a 2D char array with copies.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o name-lists exercises/28/07-name-lists.c
// Run:     ./name-lists

#include <stdio.h>

void print_list(const char *items[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("  %zu. %s\n", i + 1, items[i]);
    }
}

int main(void) {
    const char *moves[] = {"rock", "paper", "scissors", "lizard", "Spock"};
    size_t move_count = sizeof(moves) / sizeof(moves[0]);
    char names[3][20] = {"Ana", "Budi", "Keiko"};

    printf("sizeof(moves): %zu (%zu pointers)\n", sizeof(moves), move_count);
    printf("sizeof(names): %zu (3 rows of 20)\n", sizeof(names));
    print_list(moves, move_count);

    // Swapping two pointers moves no text.
    const char *temp = moves[0];
    moves[0] = moves[4];
    moves[4] = temp;
    printf("After the swap:\n");
    print_list(moves, move_count);

    // Each row of names is its own copy, so it can be changed.
    names[1][0] = 'R';
    printf("names[1]: %s\n", names[1]);
    return 0;
}
