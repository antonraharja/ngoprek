// Chapter 37 example: options parsed by hand. Arguments that start with
// '-' come first and are read one by one; "-n" takes the next argument
// as its value. The first argument that is not an option starts the
// words. --help prints the help on stdout and succeeds; a mistake
// prints a message and the usage line on stderr and fails.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o repeat exercises/37/04-repeat.c
// Run:     ./repeat -n 3 -u hello world

#include <ctype.h>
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

void print_usage(FILE *out, const char *program) {
    fprintf(out, "usage: %s [-n COUNT] [-u] WORD...\n", program);
}

void print_help(const char *program) {
    print_usage(stdout, program);
    printf("Prints the words COUNT times (default 2).\n");
    printf("  -n COUNT  how many times, 1 to 100\n");
    printf("  -u        in upper case\n");
    printf("  --help    show this help\n");
}

// Prints text in upper case, without a newline.
void print_upper(const char *text) {
    for (const char *p = text; *p != '\0'; p++) {
        putchar(toupper(*p));
    }
}

int main(int argc, char *argv[]) {
    int count = 2;
    bool upper = false;

    int i = 1;
    while (i < argc && argv[i][0] == '-') {
        if (strcmp(argv[i], "--help") == 0) {
            print_help(argv[0]);
            return EXIT_SUCCESS;
        } else if (strcmp(argv[i], "-u") == 0) {
            upper = true;
            i++;
        } else if (strcmp(argv[i], "-n") == 0) {
            if (i + 1 == argc) {
                fprintf(stderr, "%s: -n needs a number\n", argv[0]);
                return EXIT_FAILURE;
            }
            if (!parse_int(argv[i + 1], &count) || count < 1 || count > 100) {
                fprintf(stderr, "%s: -n: not a number from 1 to 100: %s\n", argv[0], argv[i + 1]);
                return EXIT_FAILURE;
            }
            i += 2;
        } else {
            fprintf(stderr, "%s: unknown option: %s\n", argv[0], argv[i]);
            print_usage(stderr, argv[0]);
            return EXIT_FAILURE;
        }
    }

    if (i == argc) {
        print_usage(stderr, argv[0]);
        return EXIT_FAILURE;
    }

    for (int round = 0; round < count; round++) {
        for (int w = i; w < argc; w++) {
            if (w > i) {
                putchar(' ');
            }
            if (upper) {
                print_upper(argv[w]);
            } else {
                fputs(argv[w], stdout);
            }
        }
        putchar('\n');
    }
    return EXIT_SUCCESS;
}
