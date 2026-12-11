// Chapter 23 example: arrays of strings. Each row of a 2D char array
// holds one string.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o names exercises/23/07-names.c
// Run:     ./names

#include <stdio.h>
#include <string.h>

void print_menu(const char items[][9], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%zu. %s\n", i + 1, items[i]);
    }
}

int main(void) {
    const char moves[3][9] = {"rock", "paper", "scissors"};
    char names[3][20] = {""};
    size_t count = sizeof(names) / sizeof(names[0]);
    size_t longest = 0;

    print_menu(moves, 3);

    for (size_t i = 0; i < count; i++) {
        printf("Name %zu: ", i + 1);
        fgets(names[i], sizeof(names[i]), stdin);
        names[i][strcspn(names[i], "\n")] = '\0';
    }

    for (size_t i = 1; i < count; i++) {
        if (strlen(names[i]) > strlen(names[longest])) {
            longest = i;
        }
    }

    printf("Longest name: %s (%zu letters)\n", names[longest], strlen(names[longest]));
    printf("Its first letter: %c\n", names[longest][0]);
    return 0;
}
