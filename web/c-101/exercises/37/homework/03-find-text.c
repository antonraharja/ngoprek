// Homework 37, problem 3: Find text in files.
//
// Write find-text, which prints every line that contains TEXT, in each
// file named after it, as NAME:NUMBER: LINE.
//   usage: find-text [-i] TEXT FILE...
// -i ignores upper and lower case. Wrong usage (no TEXT, no FILE, an
// unknown option) prints the usage line on stderr and fails. A file
// that cannot be opened is reported on stderr and skipped, and the
// exit status is then EXIT_FAILURE. For example:
//   $ ./find-text -i RAIN exercises/36/poem.txt exercises/36/stock.txt
//   exercises/36/poem.txt:1: Rain on the tin roof,
//   $ ./find-text small exercises/36/poem.txt exercises/36/stock.txt
//   exercises/36/poem.txt:5: small rivers down the glass.
//   exercises/36/poem.txt:9: a small piece of the sky.
// Lines are shorter than 200 characters. Strip "\r\n" before printing.
// For -i, compare lower-case copies of the line and of TEXT.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o find-text exercises/37/homework/03-find-text.c
// Run:     ./find-text -i RAIN exercises/36/poem.txt exercises/36/stock.txt

#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Writes a lower-case copy of text into out, cut to fit size.
void lower_into(char *out, size_t size, const char *text) {
    size_t i = 0;
    while (text[i] != '\0' && i + 1 < size) {
        out[i] = (char) tolower(text[i]);
        i++;
    }
    out[i] = '\0';
}

int main(int argc, char *argv[]) {
    // TODO: read the -i option, then TEXT, then at least one FILE.
    // Search each file line by line with strstr.
    (void) argc;
    (void) argv;
    return EXIT_SUCCESS;
}
