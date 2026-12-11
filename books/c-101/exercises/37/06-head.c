// Chapter 37 example: a small version of the head tool. It prints the
// first lines of each file, or of stdin when no file is named. -n sets
// how many lines (10 when it is not given). With more than one file,
// each one gets a header line.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o head exercises/37/06-head.c
// Run:     ./head -n 3 exercises/36/poem.txt exercises/36/stock.txt

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Converts text to an int in result. Returns false, and leaves result
// unchanged, when text is not a whole number with nothing after it.
bool parse_int(const char *text, int *result) {
    int value = 0;
    char extra = '\0';
    if (sscanf(text, "%d %c", &value, &extra) != 1) {
        return false;
    }
    *result = value;
    return true;
}

// Copies the first count lines of in to stdout.
void print_head(FILE *in, int count) {
    int lines = 0;
    while (lines < count) {
        int c = fgetc(in);
        if (c == EOF) {
            break;
        }
        putchar(c);
        if (c == '\n') {
            lines++;
        }
    }
}

int main(int argc, char *argv[]) {
    int count = 10;
    int first = 1;      // index of the first file name

    if (argc > 1 && strcmp(argv[1], "-n") == 0) {
        if (argc == 2 || !parse_int(argv[2], &count) || count < 0) {
            fprintf(stderr, "usage: %s [-n COUNT] [FILE...]\n", argv[0]);
            return EXIT_FAILURE;
        }
        first = 3;
    }

    if (first == argc) {
        print_head(stdin, count);
        return EXIT_SUCCESS;
    }

    int status = EXIT_SUCCESS;
    bool several = argc - first > 1;
    for (int i = first; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "head: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        if (several) {
            if (i > first) {
                putchar('\n');
            }
            printf("==> %s <==\n", argv[i]);
        }
        print_head(in, count);
        fclose(in);
    }
    return status;
}
