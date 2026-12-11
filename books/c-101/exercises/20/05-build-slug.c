// Chapter 20 example: build a new string one character at a time.
// Letters and digits are kept in lower case, a space becomes '-',
// anything else is left out.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o slug exercises/20/05-build-slug.c
// Run:     ./slug

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    char slug[20] = "";
    size_t len = 0;

    printf("Title: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (len == sizeof(slug) - 1) {
            break;                  // slug is full: keep room for '\0'
        }

        char c = line[i];
        if (isalnum(c)) {
            slug[len] = tolower(c);
            len++;
        } else if (c == ' ') {
            slug[len] = '-';
            len++;
        }
        slug[len] = '\0';
    }

    printf("Slug: %s (%zu characters)\n", slug, len);
    return 0;
}
