// Homework 37, problem 2: Count lines, words and bytes.
//
// Write a small wc: for each file named on the command line, print the
// number of lines, words and bytes, then the name. With more than one
// file, add a total line. With no file, count stdin and print no name.
// A word is a run of characters that are not spaces (isspace). A file
// that cannot be opened is reported on stderr as
//   wc: NAME: REASON
// and skipped; the exit status is then EXIT_FAILURE. For example:
//   $ ./wc exercises/36/poem.txt exercises/36/stock.txt
//         9      43     208 exercises/36/poem.txt
//         6      10      91 exercises/36/stock.txt
//        15      53     299 total
//   $ ./wc < exercises/36/poem.txt
//         9      43     208
// Write the counting as a function that takes a FILE * and stores the
// three numbers in a struct, so it works for stdin and for files.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o wc exercises/37/homework/02-wc.c
// Run:     ./wc exercises/36/poem.txt exercises/36/stock.txt

#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct counts {
    long long lines;
    long long words;
    long long bytes;
};

// Counts the lines, words and bytes of in.
struct counts count_stream(FILE *in) {
    struct counts c = {0};
    // TODO: read in with fgetc until EOF. A word starts at a character
    // that is not a space when the character before it was a space (or
    // when it is the first character).
    (void) in;
    return c;
}

int main(int argc, char *argv[]) {
    // TODO: count stdin when there are no arguments; otherwise open and
    // count each file, and print a total when there are several.
    (void) argc;
    (void) argv;
    return EXIT_SUCCESS;
}
