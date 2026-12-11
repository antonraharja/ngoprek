// Homework 36, problem 2: The longest line.
//
// Write longest_line, which reads path line by line and stores the
// number and the text of its longest line through the pointers. Strip
// "\r\n" from each line before you measure it. When several lines are
// equally long, keep the first. It returns false, after perror, when
// the file cannot be opened. Lines are shorter than 100 characters.
// main is finished. The output is:
//   Line 5 is the longest (28 characters): small rivers down the glass.
//   missing.txt: No such file or directory
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o longest-line exercises/36/homework/02-longest-line.c
// Run:     ./longest-line

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Finds the longest line of path. Stores its number (from 1) in number
// and a copy of it in longest. Returns false when path cannot be opened.
bool longest_line(const char *path, int *number, char *longest, size_t size) {
    // TODO: open the file, read it with fgets, and remember the number
    // and a copy (snprintf) of the longest line so far. Close the file.
    (void) path;
    (void) size;
    *number = 0;
    longest[0] = '\0';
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
