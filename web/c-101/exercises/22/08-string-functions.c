// Chapter 22 example: a string is a char array, so functions take it
// the same way. The '\0' marks the end, so no count is needed to read it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o string-functions exercises/22/08-string-functions.c
// Run:     ./string-functions

#include <ctype.h>
#include <stdio.h>

size_t count_char(const char text[], char wanted) {
    size_t count = 0;
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == wanted) {
            count++;
        }
    }
    return count;
}

void make_upper(char text[]) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        text[i] = toupper(text[i]);
    }
}

void make_greeting(char out[], size_t size, const char name[]) {
    snprintf(out, size, "Hello, %s!", name);
}

int main(void) {
    char name[20] = "Keiko Tanaka";
    char greeting[40] = "";

    printf("'a' appears %zu times in %s\n", count_char(name, 'a'), name);

    make_upper(name);
    printf("%s\n", name);

    make_greeting(greeting, sizeof(greeting), name);
    puts(greeting);
    return 0;
}
