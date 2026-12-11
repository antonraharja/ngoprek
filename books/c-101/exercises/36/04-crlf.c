// Chapter 36 example: a file with Windows line endings. Each line ends
// with "\r\n", so stripping only '\n' leaves a '\r' at the end of the
// line, and the line no longer equals "Ana". strcspn with "\r\n" stops
// at whichever of the two comes first.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o crlf exercises/36/04-crlf.c
// Run:     ./crlf

#include <stdio.h>
#include <string.h>

// Reads the first line of path and strips it at the first character
// from strip. Prints its length, its last character and whether it
// equals "Ana".
void check_first_line(const char *path, const char *strip, const char *label) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return;
    }
    char line[50] = "";
    if (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, strip)] = '\0';
        size_t length = strlen(line);
        printf("%s length %zu, last character code %d, equals \"Ana\": %d\n",
               label, length, line[length - 1], strcmp(line, "Ana") == 0);
    }
    fclose(in);
}

int main(void) {
    FILE *out = fopen("crlf.txt", "w");
    if (out == NULL) {
        perror("crlf.txt");
        return 1;
    }
    fputs("Ana\r\nBudi\r\n", out);      // what a Windows editor may save
    fclose(out);

    check_first_line("crlf.txt", "\n", "strip \"\\n\":  ");
    check_first_line("crlf.txt", "\r\n", "strip \"\\r\\n\":");
    return 0;
}
