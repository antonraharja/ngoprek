// Chapter 38 example: what strtol reports. For each text it prints the
// value, how many characters strtol used (end - text), whether errno
// was set to ERANGE, and the rest of the text after the number.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o strtol exercises/38/04-strtol.c
// Run:     ./strtol

#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void show(const char *text) {
    char *end = NULL;
    errno = 0;
    long value = strtol(text, &end, 10);

    char shown[30] = "";
    snprintf(shown, sizeof shown, "[%s]", text);
    printf("%-24s %20ld %5td  ", shown, value, end - text);
    if (errno == ERANGE) {
        printf("ERANGE ");
    } else {
        printf("0      ");
    }
    printf("[%s]\n", end);
}

int main(void) {
    printf("%-24s %20s %5s  %-7s%s\n", "text", "value", "used", "errno", "rest");
    show("42");
    show("-17");
    show("  8");
    show("12abc");
    show("12 ");
    show("abc");
    show("");
    show("-");
    show("3000000000");
    show("99999999999999999999");
    return 0;
}
