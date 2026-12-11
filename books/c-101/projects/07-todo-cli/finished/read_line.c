// To-do Tool -- the read_line module.

#include <stdio.h>
#include <stdlib.h>

#include "read_line.h"

enum read_result read_line(FILE *in, char **line) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return READ_NO_MEMORY;
    }

    int c = fgetc(in);
    if (c == EOF) {
        free(text);
        return READ_END;
    }
    while (c != '\n' && c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                return READ_NO_MEMORY;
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
    *line = text;
    return READ_OK;
}
