// Homework 38, problem 2: Check every call.
//
// This program copies a file and puts a line number in front of each
// line. It checks the arguments, and nothing else: no call that can
// fail is checked. Add the checks: both fopen calls, the fprintf in the
// loop, fgets stopping on an error (ferror), and the fclose of the file
// it writes. Each failure prints "number-lines: FILE: reason" to stderr,
// closes what is open, and makes the program return EXIT_FAILURE. On
// success it prints nothing, like cp.
//   $ ./number-lines exercises/38/homework/scores.txt numbered.txt
//   $ head -3 numbered.txt
//     1  78
//     2  92
//     3
//   $ ./number-lines missing.txt numbered.txt
//   number-lines: missing.txt: No such file or directory
//   $ ./number-lines exercises/38/homework/scores.txt /dev/full
//   number-lines: /dev/full: No space left on device
//   $ echo $?
//   1
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o number-lines exercises/38/homework/02-number-lines.c
// Run:     ./number-lines FROM TO

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s FROM TO\n", argv[0]);
        return EXIT_FAILURE;
    }

    // TODO: check every call below that can fail.
    FILE *in = fopen(argv[1], "r");
    FILE *out = fopen(argv[2], "w");

    char line[100] = "";
    int number = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        number++;
        fprintf(out, "%3d  %s", number, line);
    }

    fclose(out);
    fclose(in);
    return EXIT_SUCCESS;
}
