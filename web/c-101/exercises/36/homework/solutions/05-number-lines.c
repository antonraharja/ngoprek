// Homework 36, challenge -- solution.
//
// read_line takes the stream as a parameter, so the same function reads
// stdin or any opened file: getchar() becomes fgetc(in). After the loop
// a '\r' left at the end (a Windows line ending) is removed. main opens
// the input first; if the output then fails, the input is closed before
// return 1. Each line is freed right after it is written. fclose of the
// output is checked, because that is where the last buffered lines are
// written.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Returns the next line from in without its "\n" or "\r\n", in a new
// block the caller must free. Returns NULL at the end of input (when no
// character was read) and when memory runs out.
char *read_line(FILE *in) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = fgetc(in);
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
        c = fgetc(in);
    }
    if (length > 0 && text[length - 1] == '\r') {
        length--;
    }
    text[length] = '\0';
    return text;
}

int main(void) {
    const char *in_path = "exercises/36/poem.txt";
    const char *out_path = "poem-numbered.txt";

    FILE *in = fopen(in_path, "r");
    if (in == NULL) {
        perror(in_path);
        return 1;
    }
    FILE *out = fopen(out_path, "w");
    if (out == NULL) {
        perror(out_path);
        fclose(in);
        return 1;
    }

    int number = 0;
    while (true) {
        char *line = read_line(in);
        if (line == NULL) {
            break;
        }
        number++;
        fprintf(out, "%3d  %s\n", number, line);
        free(line);
    }

    fclose(in);
    if (fclose(out) == EOF) {
        perror(out_path);
        return 1;
    }
    printf("Wrote %d lines to %s.\n", number, out_path);
    return 0;
}
