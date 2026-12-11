// Text Adventure -- the input module (starter; already finished).

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "input.h"

// Copies the characters of text from position start up to (not
// including) position end into dst, in lower case, as many as fit.
static void copy_lower(char dst[], size_t dst_size, const char text[],
                       size_t start, size_t end) {
    size_t len = 0;
    dst[0] = '\0';
    for (size_t i = start; i < end; i++) {
        if (len == dst_size - 1) {
            break;                  // dst is full: keep room for '\0'
        }
        dst[len] = tolower(text[i]);
        len++;
        dst[len] = '\0';
    }
}

bool read_command(char verb[], size_t verb_size, char arg[], size_t arg_size) {
    char line[50] = "";

    verb[0] = '\0';
    arg[0] = '\0';

    if (fgets(line, sizeof line, stdin) == NULL) {
        return false;
    }

    size_t end = strcspn(line, "\n");
    if (line[end] == '\n') {
        line[end] = '\0';
    } else {
        int c = getchar();          // the line was cut: drop the rest
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
    }

    // The verb: skip spaces, then take characters up to the next space.
    size_t i = 0;
    while (line[i] == ' ') {
        i++;
    }
    size_t verb_start = i;
    while (line[i] != ' ' && line[i] != '\0') {
        i++;
    }
    copy_lower(verb, verb_size, line, verb_start, i);

    // The argument: skip spaces, then take the rest of the line without
    // the spaces at its end.
    while (line[i] == ' ') {
        i++;
    }
    size_t arg_start = i;
    size_t arg_end = strlen(line);
    while (arg_end > arg_start && line[arg_end - 1] == ' ') {
        arg_end--;
    }
    copy_lower(arg, arg_size, line, arg_start, arg_end);

    return true;
}
