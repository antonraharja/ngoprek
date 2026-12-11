// Homework 37, problem 2 -- solution.
//
// count_stream reads one character at a time. Every character is a
// byte, every '\n' ends a line, and a word starts where a non-space
// character follows a space; in_word remembers which side of a word
// the previous character was on. Because the function takes a FILE *,
// main can give it stdin or an opened file. print_counts prints one
// line, with a name or without. Files that fail are skipped, and the
// status remembers that one failed.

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
    bool in_word = false;
    int ch = fgetc(in);
    while (ch != EOF) {
        c.bytes++;
        if (ch == '\n') {
            c.lines++;
        }
        bool space = isspace(ch);
        if (!space && !in_word) {
            c.words++;
        }
        in_word = !space;
        ch = fgetc(in);
    }
    return c;
}

// Prints the three counts, then name when it is not NULL.
void print_counts(struct counts c, const char *name) {
    printf("%7lld %7lld %7lld", c.lines, c.words, c.bytes);
    if (name != NULL) {
        printf(" %s", name);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        print_counts(count_stream(stdin), NULL);
        return EXIT_SUCCESS;
    }

    int status = EXIT_SUCCESS;
    struct counts total = {0};
    for (int i = 1; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "wc: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        struct counts c = count_stream(in);
        fclose(in);
        print_counts(c, argv[i]);
        total.lines += c.lines;
        total.words += c.words;
        total.bytes += c.bytes;
    }
    if (argc > 2) {
        print_counts(total, "total");
    }
    return status;
}
