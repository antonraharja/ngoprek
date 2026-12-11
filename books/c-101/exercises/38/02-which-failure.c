// Chapter 38 example: a function that can fail in more than one way
// says which way with an enum. read_file of Chapter 36 returned NULL
// both when the file could not be opened and when memory ran out; this
// version returns a result code and hands the text back through a
// pointer.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o which-failure exercises/38/02-which-failure.c
// Run:     ./which-failure exercises/36/poem.txt

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum read_result {
    READ_OK,
    READ_CANNOT_OPEN,       // errno says why
    READ_NO_MEMORY,
    READ_RESULT_COUNT
};

// Reads the whole file at path into a new string and stores its address
// in *text. Returns READ_OK, or which step failed; then *text is left
// unchanged. The caller must free the string.
enum read_result read_file(const char *path, char **text) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return READ_CANNOT_OPEN;
    }

    size_t capacity = 64;
    size_t length = 0;
    char *buffer = malloc(capacity);
    if (buffer == NULL) {
        fclose(in);
        return READ_NO_MEMORY;
    }

    int c = fgetc(in);
    while (c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(buffer, capacity * 2);
            if (bigger == NULL) {
                free(buffer);
                fclose(in);
                return READ_NO_MEMORY;
            }
            buffer = bigger;
            capacity *= 2;
        }
        buffer[length] = (char) c;
        length++;
        c = fgetc(in);
    }
    buffer[length] = '\0';
    fclose(in);
    *text = buffer;
    return READ_OK;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *text = NULL;
    enum read_result result = read_file(argv[1], &text);
    switch (result) {
        case READ_OK:
            printf("%s: %zu bytes\n", argv[1], strlen(text));
            free(text);
            break;
        case READ_CANNOT_OPEN:
            fprintf(stderr, "which-failure: %s: %s\n", argv[1], strerror(errno));
            break;
        case READ_NO_MEMORY:
            fprintf(stderr, "which-failure: %s: not enough memory\n", argv[1]);
            break;
        case READ_RESULT_COUNT:
            break;
    }

    if (result != READ_OK) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
