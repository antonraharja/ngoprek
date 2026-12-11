// Homework 18, problem 3 -- solution.
//
// The loop stops at the '\0' that ends the word. A space goes in
// front of every letter except the first, so there is none after the
// last one.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    for (size_t i = 0; word[i] != '\0'; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%c", toupper(word[i]));
    }
    printf("\n");
    return 0;
}
