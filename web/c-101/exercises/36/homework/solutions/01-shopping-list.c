// Homework 36, problem 1 -- solution.
//
// save_list follows the three steps of every file job: open and check
// for NULL, write, close and check. The numbers start at 1, so each
// line prints i + 1. perror names the file, so the message says which
// path failed and why.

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
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return false;
    }
    for (size_t i = 0; i < count; i++) {
        fprintf(out, "%zu. %s\n", i + 1, items[i]);
    }
    if (fclose(out) == EOF) {
        perror(path);
        return false;
    }
    return true;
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
