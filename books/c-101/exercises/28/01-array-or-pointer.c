// Chapter 28 example: a char array holds its own copy of the text; a
// char pointer only holds the address of text stored somewhere else.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o array-or-pointer exercises/28/01-array-or-pointer.c
// Run:     ./array-or-pointer

#include <stdio.h>

int main(void) {
    char word[] = "lamp";               // an array of 5 chars, a copy
    const char *label = "lamp";         // a pointer to the literal

    printf("sizeof(word):  %zu\n", sizeof(word));
    printf("sizeof(label): %zu\n", sizeof(label));

    word[0] = 'd';                      // the copy can be changed
    printf("word:  %s\n", word);

    label = "lantern";                  // the pointer can point elsewhere
    printf("label: %s\n", label);
    printf("label[1]: %c\n", label[1]);
    return 0;
}
