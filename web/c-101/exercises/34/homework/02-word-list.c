// Homework 34, problem 2: A list of words.
//
// Read lines until the end of input, and keep each non-empty line in a
// list, in the order typed. Each node owns a copy of its word:
//   struct word_node { char *word; struct word_node *next; };
//   struct word_list { struct word_node *head; struct word_node *tail; };
// Write word_list_append (adds a copy at the end, using tail) and
// word_list_free (frees each word and each node). Then print the words
// with numbers. Test it with AddressSanitizer:
//   printf 'apple\nbanana\n\ncherry tree\n' | ./word-list
//   1. apple
//   2. banana
//   3. cherry tree
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o word-list exercises/34/homework/02-word-list.c
// Run:     ./word-list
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

// TODO: struct word_node, struct word_list, word_list_append and
// word_list_free.

int main(void) {
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        // TODO: skip empty lines, append the others.
    }
    // TODO: print the numbered words, then free the list.
    puts("TODO: replace this line");
    return 0;
}
