// Homework 38, problem 3: Score statistics.
//
// Write print_stats. It opens the file at path, reads one whole number
// per line with parse_int (skip empty lines; remove "\r\n" as in
// Chapter 36), keeps the numbers in the int_list, sorts them with
// qsort and prints them with their average. On a line that is not a
// whole number it prints
//   score-stats: FILE:LINE: not a whole number: [TEXT]
// to stderr and returns false. A file without numbers prints
// "No scores in FILE." The file and the list are two things to clean
// up on every path: use one exit path with goto cleanup.
//   $ ./score-stats exercises/38/homework/scores.txt
//   5 scores: 65 71 78 88 92
//   Average: 78.80
//   $ ./score-stats exercises/38/homework/bad-scores.txt
//   score-stats: exercises/38/homework/bad-scores.txt:4: not a whole number: [8O]
//   $ ./score-stats missing.txt
//   score-stats: missing.txt: No such file or directory
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o score-stats exercises/38/homework/03-score-stats.c
// Run:     ./score-stats exercises/38/homework/scores.txt

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct int_list {
    int *data;
    size_t count;
    size_t capacity;
};

// Makes the list empty. Call once before the first list_append.
void list_init(struct int_list *list) {
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Adds value at the end, growing the block when it is full. Returns
// false, and changes nothing, when there is not enough memory.
bool list_append(struct int_list *list, int value) {
    if (list->count == list->capacity) {
        size_t new_capacity = 4;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        int *bigger = realloc(list->data, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        list->data = bigger;
        list->capacity = new_capacity;
    }
    list->data[list->count] = value;
    list->count++;
    return true;
}

// Frees the block and makes the list empty again.
void list_free(struct int_list *list) {
    free(list->data);
    list_init(list);
}

int compare_ints(const void *a, const void *b) {
    const int *left = a;
    const int *right = b;
    if (*left < *right) {
        return -1;
    }
    if (*left > *right) {
        return 1;
    }
    return 0;
}

// Converts text to an int and stores it in *out. Returns false, and
// leaves *out unchanged, when text is not a whole number in base 10,
// has anything after the number, or does not fit in an int. Spaces
// before the number are allowed (strtol skips them); spaces after it
// are not.
bool parse_int(const char *text, int *out) {
    char *end = NULL;
    errno = 0;
    long value = strtol(text, &end, 10);

    if (end == text) {                  // no digits at all
        return false;
    }
    if (*end != '\0') {                 // something after the number
        return false;
    }
    if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return false;                   // too large for long, or for int
    }
    *out = (int) value;
    return true;
}

// Prints the sorted scores in the file at path and their average.
// Returns false after printing a message to stderr when a step fails.
bool print_stats(const char *path) {
    // TODO: write this function.
    printf("TODO: read %s\n", path);
    return true;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (!print_stats(argv[1])) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
