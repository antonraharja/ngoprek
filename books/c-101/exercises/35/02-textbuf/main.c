// Chapter 35 example: a program that uses the textbuf module. It reads
// lines until the end of input and joins the non-empty ones into one
// line with ", " between them, then underlines it with '=' characters.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o textbuf exercises/35/02-textbuf/main.c exercises/35/02-textbuf/textbuf.c
// Run:     ./textbuf
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "textbuf.h"

int main(void) {
    struct textbuf *joined = textbuf_new();
    struct textbuf *line_of_marks = textbuf_new();
    if (joined == NULL || line_of_marks == NULL) {
        puts("Not enough memory.");
        textbuf_free(joined);
        textbuf_free(line_of_marks);
        return 1;
    }

    bool ok = true;
    int parts = 0;
    char line[50] = "";
    while (ok && fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (parts > 0) {
            ok = textbuf_append(joined, ", ");
        }
        if (ok) {
            ok = textbuf_append(joined, line);
        }
        parts++;
    }

    for (size_t i = 0; ok && i < textbuf_length(joined); i++) {
        ok = textbuf_append_char(line_of_marks, '=');
    }

    if (!ok) {
        puts("Not enough memory.");
    } else {
        printf("%d parts, %zu characters:\n", parts, textbuf_length(joined));
        printf("%s\n%s\n", textbuf_text(joined), textbuf_text(line_of_marks));
    }

    textbuf_free(joined);
    textbuf_free(line_of_marks);
    if (!ok) {
        return 1;
    }
    return 0;
}
