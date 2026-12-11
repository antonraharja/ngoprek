// Chapter 28 example: strchr, strrchr and strstr return a pointer to
// the match, or NULL. Pointer subtraction turns a match into a position.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o search exercises/28/04-search.c
// Run:     ./search

#include <stddef.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    const char *email = "budi.santoso@mail.example.com";

    const char *at = strchr(email, '@');
    if (at != NULL) {
        ptrdiff_t position = at - email;
        printf("'@' at position %td\n", position);
        printf("Domain: %s\n", at + 1);
        printf("User:   %.*s\n", (int) position, email);
    }

    const char *last_dot = strrchr(email, '.');
    if (last_dot != NULL) {
        printf("Last '.' at position %td, ending: %s\n", last_dot - email, last_dot);
    }

    const char *found = strstr(email, "example");
    if (found != NULL) {
        printf("\"example\" starts at position %td\n", found - email);
    }

    if (strchr(email, '#') == NULL) {
        printf("No '#' in the address\n");
    }
    return 0;
}
