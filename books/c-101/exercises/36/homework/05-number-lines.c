// Homework 36, challenge: Number the lines.
//
// Copy exercises/36/poem.txt to poem-numbered.txt with a line number in
// front of every line, right-aligned in 3 places and followed by two
// spaces:
//     1  Rain on the tin roof,
//     2  a kettle starts to sing,
// Then print "Wrote 9 lines to poem-numbered.txt." Lines can be of any
// length, so first change read_line below, from Chapter 29, into
//   char *read_line(FILE *in)
// which reads from in instead of stdin, and also strips a '\r' at the
// end of the line. Both files are open at the same time. Every path out
// of main closes what was opened and frees what was taken: when the
// output file cannot be opened, close the input file before returning.
// Check it with -g -fsanitize=address, and try an output path in a
// folder that does not exist.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o number-lines exercises/36/homework/05-number-lines.c
// Run:     ./number-lines

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Returns the next line from stdin without its '\n', in a new block the
// caller must free. Returns NULL at the end of input (when no character
// was read) and when memory runs out.
char *read_line(void) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = getchar();
    if (c == EOF) {
        free(text);
        return NULL;
    }
    while (c != '\n' && c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = getchar();
    }
    text[length] = '\0';
    return text;
}

int main(void) {
    const char *in_path = "exercises/36/poem.txt";
    const char *out_path = "poem-numbered.txt";

    // TODO: open both files, copy the lines with their numbers, close
    // both files and print how many lines were written.
    printf("Copy %s to %s\n", in_path, out_path);
    return 0;
}
