// Homework 36, problem 2 -- solution.
//
// The loop of Chapter 18 on a file, with a "longest so far" as in
// Chapter 20. The comparison is >, not >=, so the first of several
// equally long lines stays. The line is copied with snprintf, because
// line is overwritten by the next fgets.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Finds the longest line of path. Stores its number (from 1) in number
// and a copy of it in longest. Returns false when path cannot be opened.
bool longest_line(const char *path, int *number, char *longest, size_t size) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return false;
    }

    char line[100] = "";
    int current = 0;
    size_t best_length = 0;
    *number = 0;
    longest[0] = '\0';
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        current++;
        size_t length = strlen(line);
        if (*number == 0 || length > best_length) {
            *number = current;
            best_length = length;
            snprintf(longest, size, "%s", line);
        }
    }

    fclose(in);
    return true;
}

int main(void) {
    const char *paths[2] = {"exercises/36/poem.txt", "missing.txt"};

    for (size_t i = 0; i < 2; i++) {
        int number = 0;
        char longest[100] = "";
        if (longest_line(paths[i], &number, longest, sizeof longest)) {
            printf("Line %d is the longest (%zu characters): %s\n",
                   number, strlen(longest), longest);
        }
    }
    return 0;
}
