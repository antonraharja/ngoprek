// Homework 32, problem 4: Sorted names.
//
// Define
//   struct string_list { char **items; size_t count; size_t capacity; };
// and write string_list_init, string_list_append (which stores a heap
// copy of the text, made with copy_string; start with capacity 4, then
// double) and string_list_free (every string, then the array). Read
// names, one per line, until the end of input, skipping empty lines.
// Sort them with qsort and print them numbered, then the count and the
// capacity. For the input Mei, Budi, (empty line), Keiko, Ana, Rina:
//   1. Ana
//   2. Budi
//   3. Keiko
//   4. Mei
//   5. Rina
//   5 names, capacity 8
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o name-list exercises/32/homework/04-name-list.c
// Run:     ./name-list
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// TODO: struct string_list, its three functions, and a compare function
// for qsort.

int main(void) {
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        // TODO: skip empty lines, append the others to the list.
    }

    // TODO: sort, print, free.
    puts("TODO: replace this line");
    return 0;
}
