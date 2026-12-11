// Chapter 13 example: what is inside char name[20] = "Ana".
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o layout exercises/13/03-string-layout.c
// Run:     .\layout.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[20] = "Ana";

    printf("text:    %s\n", name);
    printf("sizeof:  %zu\n", sizeof(name));    // the whole array: 20 chars
    printf("strlen:  %zu\n", strlen(name));    // the text before '\0': 3
    printf("name[0]: %c (%d)\n", name[0], name[0]);
    printf("name[1]: %c (%d)\n", name[1], name[1]);
    printf("name[2]: %c (%d)\n", name[2], name[2]);
    printf("name[3]: %d\n", name[3]);         // the '\0' at the end
    return 0;
}
