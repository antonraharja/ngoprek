// Chapter 31 example: the size of a struct is at least the sum of its
// members, and can be more: the compiler adds padding so that each
// member starts at an address that suits its type.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sizeof exercises/31/07-sizeof.c
// Run:     ./sizeof

#include <stddef.h>
#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

struct mixed {
    char tag;
    int value;
    char flag;
};

struct sorted {
    int value;
    char tag;
    char flag;
};

int main(void) {
    printf("struct player: %zu bytes\n", sizeof(struct player));
    printf("struct mixed:  %zu bytes\n", sizeof(struct mixed));
    printf("struct sorted: %zu bytes\n", sizeof(struct sorted));

    printf("mixed: tag at %zu, value at %zu, flag at %zu\n",
           offsetof(struct mixed, tag), offsetof(struct mixed, value),
           offsetof(struct mixed, flag));
    return 0;
}
