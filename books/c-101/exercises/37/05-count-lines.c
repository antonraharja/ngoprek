// Chapter 37 example: file names as arguments. count-lines counts the
// lines of each file named on the command line, or of stdin when no
// file is named. A file that cannot be opened is reported on stderr and
// skipped; the exit status says whether every file worked.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-lines exercises/37/05-count-lines.c
// Run:     ./count-lines exercises/36/poem.txt exercises/36/stock.txt

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the number of lines in in. A last line without '\n' counts.
long long count_lines(FILE *in) {
    long long lines = 0;
    int previous = '\n';
    int c = fgetc(in);
    while (c != EOF) {
        if (c == '\n') {
            lines++;
        }
        previous = c;
        c = fgetc(in);
    }
    if (previous != '\n') {
        lines++;
    }
    return lines;
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("%lld\n", count_lines(stdin));
        return EXIT_SUCCESS;
    }

    int status = EXIT_SUCCESS;
    long long total = 0;
    for (int i = 1; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "count-lines: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        long long lines = count_lines(in);
        fclose(in);
        printf("%6lld %s\n", lines, argv[i]);
        total += lines;
    }
    if (argc > 2) {
        printf("%6lld total\n", total);
    }
    return status;
}
