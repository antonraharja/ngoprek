// Chapter 14 example: joining text with strcat, strncat and snprintf.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o join exercises/14/03-join.c
// Run:     .\join.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    char greeting[32] = "Hello, ";
    strcat(greeting, "Keiko");      // fits: 12 letters + '\0' in 32 chars
    puts(greeting);

    char word[10] = "fire";
    // The limit is the free room left, not the size of the array.
    strncat(word, "fighter", sizeof(word) - strlen(word) - 1);
    printf("%s (%zu letters)\n", word, strlen(word));

    char first[] = "Keiko";
    char last[] = "Tanaka";
    char full[32];
    snprintf(full, sizeof(full), "%s %s", first, last);
    puts(full);
    return 0;
}
