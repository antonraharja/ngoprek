// Chapter 38 example: writing a file and checking every call that can
// fail: fopen, each fprintf, and fclose. Errors go to stderr in the form
// "save-numbers: what failed: reason", and the exit status tells the
// shell whether the file was written.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o save-numbers exercises/38/03-save-numbers.c
// Run:     ./save-numbers numbers.txt

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }
    const char *path = argv[1];

    FILE *out = fopen(path, "w");
    if (out == NULL) {
        fprintf(stderr, "save-numbers: %s: %s\n", path, strerror(errno));
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= 1000; i++) {
        if (fprintf(out, "%d\n", i) < 0) {
            fprintf(stderr, "save-numbers: %s: %s\n", path, strerror(errno));
            fclose(out);
            return EXIT_FAILURE;
        }
    }

    // fclose writes what is still waiting in the buffer, so it can fail.
    if (fclose(out) == EOF) {
        fprintf(stderr, "save-numbers: %s: %s\n", path, strerror(errno));
        return EXIT_FAILURE;
    }

    printf("Wrote 1000 numbers to %s.\n", path);
    return EXIT_SUCCESS;
}
