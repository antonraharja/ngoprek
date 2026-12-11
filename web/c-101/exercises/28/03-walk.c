// Chapter 28 example: walking through a string with a pointer instead
// of an index. The loop stops at the '\0' at the end.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o walk exercises/28/03-walk.c
// Run:     ./walk

#include <ctype.h>
#include <stdio.h>

size_t count_char(const char *text, char wanted) {
    size_t count = 0;
    for (const char *p = text; *p != '\0'; p++) {
        if (*p == wanted) {
            count++;
        }
    }
    return count;
}

void make_upper(char *text) {
    for (char *p = text; *p != '\0'; p++) {
        *p = toupper(*p);
    }
}

void print_spaced(const char *text) {
    while (*text != '\0') {
        printf("%c ", *text);
        text++;                         // moves the local copy only
    }
    printf("\n");
}

int main(void) {
    char name[20] = "banana bread";

    printf("'a' appears %zu times\n", count_char(name, 'a'));
    print_spaced(name);
    make_upper(name);
    printf("%s\n", name);
    return 0;
}
