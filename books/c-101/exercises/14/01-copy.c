// Chapter 14 example: copying text with strcpy and with snprintf.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy exercises/14/01-copy.c
// Run:     .\copy.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[20] = "Ana";
    printf("before: %s\n", name);

    strcpy(name, "Keiko");      // fits: 5 letters + '\0' in 20 chars
    printf("after:  %s (%zu letters)\n", name, strlen(name));

    char long_name[] = "Christopher";
    char tag[6];

    // snprintf never writes more than sizeof(tag) chars, '\0' included.
    int wanted = snprintf(tag, sizeof(tag), "%s", long_name);
    printf("tag:    %s\n", tag);
    printf("wanted %d characters, kept %zu\n", wanted, strlen(tag));
    return 0;
}
