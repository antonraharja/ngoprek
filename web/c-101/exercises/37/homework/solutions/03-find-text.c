// Homework 37, problem 3 -- solution.
//
// The option, if there is one, must be argv[1]; first then says where
// TEXT is, and the files follow it. find_in_file searches one open
// file, so main only opens, reports and closes. For -i, TEXT is lowered
// once, before the loop, and each line is lowered into a second buffer
// that is only used for strstr; the original line is what gets printed.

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

// Prints the lines of in that contain text, as name:number: line. With
// ignore_case, text must already be in lower case.
void find_in_file(FILE *in, const char *name, const char *text, bool ignore_case) {
    char line[200] = "";
    char lower[200] = "";
    int number = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;
        const char *haystack = line;
        if (ignore_case) {
            lower_into(lower, sizeof lower, line);
            haystack = lower;
        }
        if (strstr(haystack, text) != NULL) {
            printf("%s:%d: %s\n", name, number, line);
        }
    }
}

int main(int argc, char *argv[]) {
    bool ignore_case = false;
    int first = 1;      // index of TEXT
    if (argc > 1 && strcmp(argv[1], "-i") == 0) {
        ignore_case = true;
        first = 2;
    }
    if (argc - first < 2 || argv[first][0] == '-') {
        fprintf(stderr, "usage: %s [-i] TEXT FILE...\n", argv[0]);
        return EXIT_FAILURE;
    }

    char text[200] = "";
    if (ignore_case) {
        lower_into(text, sizeof text, argv[first]);
    } else {
        snprintf(text, sizeof text, "%s", argv[first]);
    }

    int status = EXIT_SUCCESS;
    for (int i = first + 1; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "find-text: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        find_in_file(in, argv[i], text, ignore_case);
        fclose(in);
    }
    return status;
}
