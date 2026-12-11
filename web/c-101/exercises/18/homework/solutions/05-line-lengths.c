// Homework 18, challenge -- solution.
//
// fgets keeps the newline only when the whole line fit. Without a
// newline, the next character tells what happened: a newline or the
// end of the input means the line was exactly 10 characters long;
// anything else means it was cut, and getchar reads the rest away.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[11] = "";
    int count = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        count++;
        bool cut = false;

        size_t end = strcspn(line, "\n");
        if (line[end] == '\n') {
            line[end] = '\0';
        } else {
            int c = getchar();
            if (c != '\n' && c != EOF) {
                cut = true;
            }
            while (c != '\n' && c != EOF) {
                c = getchar();
            }
        }

        if (cut) {
            printf("%d: %s (cut)\n", count, line);
        } else {
            printf("%d: %s (%zu)\n", count, line, strlen(line));
        }
    }

    printf("%d lines\n", count);
    return 0;
}
