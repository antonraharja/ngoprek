// Homework 38, problem 2 -- solution.
//
// The work moves into a function with one exit path, as in
// exercises/38/06-cleanup.c: both FILE pointers start as NULL, every
// failure jumps to cleanup, and cleanup closes only what was opened.
// The output file is closed with a check, because fclose writes what
// is still in the buffer; with /dev/full that is where the error shows.

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Copies from into to with a line number in front of each line.
// Returns false after printing a message to stderr when a step fails.
bool number_lines(const char *from, const char *to) {
    bool ok = false;
    FILE *in = NULL;
    FILE *out = NULL;
    char line[100] = "";
    int number = 0;

    in = fopen(from, "r");
    if (in == NULL) {
        fprintf(stderr, "number-lines: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    out = fopen(to, "w");
    if (out == NULL) {
        fprintf(stderr, "number-lines: %s: %s\n", to, strerror(errno));
        goto cleanup;
    }

    while (fgets(line, sizeof line, in) != NULL) {
        number++;
        if (fprintf(out, "%3d  %s", number, line) < 0) {
            fprintf(stderr, "number-lines: %s: %s\n", to, strerror(errno));
            goto cleanup;
        }
    }
    if (ferror(in)) {
        fprintf(stderr, "number-lines: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    ok = true;

cleanup:
    if (out != NULL && fclose(out) == EOF) {
        fprintf(stderr, "number-lines: %s: %s\n", to, strerror(errno));
        ok = false;
    }
    if (in != NULL) {
        fclose(in);
    }
    return ok;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s FROM TO\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (!number_lines(argv[1], argv[2])) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
