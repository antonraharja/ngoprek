// Chapter 31 example: C has no == for structs. Two structs are equal
// when every member is equal, so a function compares them one member
// at a time; strings with strcmp.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o compare exercises/31/06-compare.c
// Run:     ./compare

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

struct player {
    char name[20];
    int hp;
    int level;
};

bool same_player(struct player a, struct player b) {
    return strcmp(a.name, b.name) == 0 && a.hp == b.hp && a.level == b.level;
}

int main(void) {
    struct player a = {.name = "Keiko", .hp = 30, .level = 2};
    struct player b = a;
    struct player c = {.name = "Keiko", .hp = 30, .level = 3};

    bool a_is_b = same_player(a, b);
    bool a_is_c = same_player(a, c);
    printf("a and b: %d\n", a_is_b);
    printf("a and c: %d\n", a_is_c);
    return 0;
}
