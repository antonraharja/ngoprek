// Chapter 36 example: what fopen does when it cannot open a file. It
// returns NULL and stores an error number in errno; strerror turns the
// number into text, and perror prints that text to stderr after a
// prefix of your choice.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o open-error exercises/36/02-open-error.c
// Run:     ./open-error

#include <errno.h>
#include <stdio.h>
#include <string.h>

// Tries to open path with mode and reports what happened. A file that
// opens is closed again at once.
void try_open(const char *path, const char *mode) {
    FILE *f = fopen(path, mode);
    if (f == NULL) {
        int error = errno;      // save it: the next call may change errno
        fprintf(stderr, "fopen(\"%s\", \"%s\"): errno %d, %s\n",
                path, mode, error, strerror(error));
        return;
    }
    printf("fopen(\"%s\", \"%s\"): opened\n", path, mode);
    fclose(f);
}

int main(void) {
    try_open("exercises/36/poem.txt", "r");
    try_open("missing.txt", "r");
    try_open("no-such-folder/notes.txt", "w");
    try_open("/etc/shadow", "r");

    FILE *in = fopen("missing.txt", "r");
    if (in == NULL) {
        perror("missing.txt");
        return 1;
    }
    fclose(in);
    return 0;
}
