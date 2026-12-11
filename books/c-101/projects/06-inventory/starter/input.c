// Inventory -- the input module (starter; already finished).
// read_command comes from the Text Adventure (Part 5), now with pointer
// parameters; it and read_text share the private helper read_clean_line.

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "input.h"

// Copies the characters of text from position start up to (not
// including) position end into out, in lower case, as many as fit.
static void copy_lower(char *out, size_t size, const char *text,
                       size_t start, size_t end) {
    size_t len = 0;
    out[0] = '\0';
    for (size_t i = start; i < end; i++) {
        if (len == size - 1) {
            break;                  // out is full: keep room for '\0'
        }
        out[len] = tolower(text[i]);
        len++;
        out[len] = '\0';
    }
}

// Reads one line into out, in lower case, without the spaces at its
// start and end. The rest of a line too long for out is dropped.
// Returns false when the input has ended.
static bool read_clean_line(char *out, size_t size) {
    char line[50] = "";

    out[0] = '\0';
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

    size_t start = 0;
    while (line[start] == ' ') {
        start++;
    }
    end = strlen(line);
    while (end > start && line[end - 1] == ' ') {
        end--;
    }
    copy_lower(out, size, line, start, end);
    return true;
}

bool read_command(char *verb, size_t verb_size, char *arg, size_t arg_size) {
    char line[50] = "";

    verb[0] = '\0';
    arg[0] = '\0';
    if (!read_clean_line(line, sizeof line)) {
        return false;
    }

    // The verb runs up to the first space; the argument starts after the
    // spaces that follow it.
    size_t i = 0;
    while (line[i] != ' ' && line[i] != '\0') {
        i++;
    }
    copy_lower(verb, verb_size, line, 0, i);
    while (line[i] == ' ') {
        i++;
    }
    copy_lower(arg, arg_size, line, i, strlen(line));
    return true;
}

bool read_text(const char *prompt, char *out, size_t size) {
    while (true) {
        printf("%s", prompt);
        if (!read_clean_line(out, size)) {
            return false;
        }
        if (out[0] != '\0') {
            return true;
        }
    }
}

bool read_number(const char *prompt, int low, int high, int *result) {
    char line[50] = "";

    while (true) {
        printf("%s", prompt);
        if (!read_clean_line(line, sizeof line)) {
            return false;
        }
        int n = 0;
        if (sscanf(line, "%d", &n) == 1 && n >= low && n <= high) {
            *result = n;
            return true;
        }
        printf("Enter a whole number from %d to %d.\n", low, high);
    }
}
