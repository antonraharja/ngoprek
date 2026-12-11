// Homework 29, problem 2 -- solution.
//
// The size is the length of every word, plus one separator between each
// pair (count - 1 of them), plus 1 for the '\0'. With count 0 there is
// no separator, so the subtraction is skipped. The words are then copied
// with memcpy at a moving position, end.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new string, or NULL. The caller must free it.
char *join(const char *words[], size_t count, const char *separator) {
    size_t separator_length = strlen(separator);
    size_t size = 1;
    for (size_t i = 0; i < count; i++) {
        size += strlen(words[i]);
    }
    if (count > 0) {
        size += (count - 1) * separator_length;
    }

    char *result = malloc(size);
    if (result == NULL) {
        return NULL;
    }

    char *end = result;
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            memcpy(end, separator, separator_length);
            end += separator_length;
        }
        size_t length = strlen(words[i]);
        memcpy(end, words[i], length);
        end += length;
    }
    *end = '\0';
    return result;
}

int main(void) {
    const char *moves[] = {"rock", "paper", "scissors"};
    size_t counts[3] = {3, 1, 0};

    for (size_t i = 0; i < 3; i++) {
        char *line = join(moves, counts[i], ", ");
        if (line == NULL) {
            puts("Not enough memory.");
            return 1;
        }
        printf("[%s] (%zu characters)\n", line, strlen(line));
        free(line);
    }
    return 0;
}
