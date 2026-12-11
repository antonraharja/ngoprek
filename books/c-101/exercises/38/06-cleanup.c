// Chapter 38 example: cleaning up on error with one exit path. copy_file
// opens two files; whichever step fails, it jumps to cleanup, which
// closes what was opened. Like cp, the program prints nothing when it
// works; the exit status says it did.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy exercises/38/06-cleanup.c
// Run:     ./copy FROM TO

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Copies the file from to the file to. Returns false after printing a
// message to stderr when a step fails.
bool copy_file(const char *from, const char *to) {
    bool ok = false;
    FILE *in = NULL;
    FILE *out = NULL;
    char line[100] = "";

    in = fopen(from, "r");
    if (in == NULL) {
        fprintf(stderr, "copy: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    out = fopen(to, "w");
    if (out == NULL) {
        fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
        goto cleanup;
    }

    while (fgets(line, sizeof line, in) != NULL) {
        if (fprintf(out, "%s", line) < 0) {
            fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
            goto cleanup;
        }
    }
    if (ferror(in)) {                   // fgets stopped on an error, not the end
        fprintf(stderr, "copy: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    ok = true;

cleanup:
    if (out != NULL && fclose(out) == EOF) {
        fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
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
    if (!copy_file(argv[1], argv[2])) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
