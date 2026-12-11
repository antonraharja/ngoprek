// Chapter 13 example: changing a string one position at a time.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o change exercises/13/04-change-letters.c
// Run:     .\change.exe

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[10] = "planet";
    printf("%s (%zu)\n", word, strlen(word));

    word[5] = '\0';                 // end the text one position earlier
    printf("%s (%zu)\n", word, strlen(word));

    word[0] = 'c';                  // replace two letters
    word[1] = 'r';
    printf("%s (%zu)\n", word, strlen(word));

    word[0] = toupper(word[0]);     // upper-case the first letter
    printf("%s (%zu)\n", word, strlen(word));
    return 0;
}
