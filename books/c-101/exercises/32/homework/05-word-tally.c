// Homework 32, challenge: Word tally.
//
// Count the words of the input, as project-05 did, but with structs:
//   struct word_count { char *word; int count; };
//   struct word_list { struct word_count *entries; size_t count; size_t capacity; };
// Write word_list_init, word_list_free (every word, then the array) and
//   bool word_list_add(struct word_list *list, char *word)
// which takes a heap word from lower_copy: if the word is already in the
// list, its count goes up and the word is freed; otherwise the list
// takes it over with count 1, growing the array when it is full (start
// with 8, then double). Read every line with read_line, split it into
// words (runs of letters) with lower_copy, and add each one. At the end,
// sort the entries with qsort, highest count first and equal counts in
// alphabetical order, and print them all. For this input:
//   The cat and the dog.
//   The dog saw a cat, and the cat ran!
//   A bird? The END.
// the output is:
//   the      5
//   cat      3
//   a        2
//   and      2
//   dog      2
//   bird     1
//   end      1
//   ran      1
//   saw      1
//   9 different words
// Check the finished program with -g -fsanitize=address.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o word-tally exercises/32/homework/05-word-tally.c
// Run:     ./word-tally
// End the input with Ctrl+D on a new line.

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the next line from stdin without its '\n', in a new block the
// caller must free. Returns NULL at the end of input (when no character
// was read) and when memory runs out.
char *read_line(void) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = getchar();
    if (c == EOF) {
        free(text);
        return NULL;
    }
    while (c != '\n' && c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = getchar();
    }
    text[length] = '\0';
    return text;
}

// Returns a new lower-case copy of the length characters at start, or
// NULL. The caller must free it.
char *lower_copy(const char *start, size_t length) {
    char *word = malloc(length + 1);
    if (word == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < length; i++) {
        word[i] = (char) tolower(start[i]);
    }
    word[length] = '\0';
    return word;
}

// TODO: struct word_count, struct word_list, word_list_init,
// word_list_add, word_list_free and a compare function for qsort.

int main(void) {
    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        // TODO: split the line into words and add each one to the list.
        free(line);
    }

    // TODO: sort, print, free.
    puts("TODO: replace this line");
    return 0;
}
