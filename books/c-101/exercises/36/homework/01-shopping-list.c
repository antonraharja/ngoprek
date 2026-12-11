// Homework 36, problem 1: A shopping list file.
//
// Write save_list, which creates the file path (or empties it) and
// writes the items into it, one per line, numbered from 1:
//   1. rice
//   2. eggs
// When the file cannot be opened or closed, it prints the reason with
// perror and returns false. main is finished: it saves the list to
// shopping.txt and prints the file back with print_file. The output is:
//   Saved 4 items to shopping.txt.
//   1. rice
//   2. eggs
//   3. cooking oil
//   4. bananas
// Then change the path in main to "no-such-folder/shopping.txt" and
// run it again to see the error.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o shopping-list exercises/36/homework/01-shopping-list.c
// Run:     ./shopping-list

#include <stdbool.h>
#include <stdio.h>

// Prints every line of path. Returns false when it cannot be opened.
bool print_file(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return false;
    }
    char line[100] = "";
    while (fgets(line, sizeof line, in) != NULL) {
        fputs(line, stdout);
    }
    fclose(in);
    return true;
}

// Writes the items to path as a numbered list. Returns false when the
// file cannot be written.
bool save_list(const char *path, const char *const items[], size_t count) {
    // TODO: open path with "w", check for NULL, write one line per item
    // with fprintf, then close the file and check the result of fclose.
    (void) path;
    (void) items;
    (void) count;
    return false;
}

int main(void) {
    const char *path = "shopping.txt";
    const char *items[4] = {"rice", "eggs", "cooking oil", "bananas"};

    if (!save_list(path, items, 4)) {
        fprintf(stderr, "Could not save the list.\n");
        return 1;
    }
    printf("Saved 4 items to %s.\n", path);

    if (!print_file(path)) {
        return 1;
    }
    return 0;
}
