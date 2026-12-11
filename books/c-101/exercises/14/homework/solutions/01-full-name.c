// Homework 14, problem 1 -- solution.
//
// One snprintf call joins the two names with a space between them,
// and never writes past the end of full.

#include <stdio.h>
#include <string.h>

int main(void) {
    char first[] = "Keiko";
    char last[] = "Tanaka";
    char full[32] = "";

    snprintf(full, sizeof(full), "%s %s", first, last);
    printf("%s (%zu characters)\n", full, strlen(full));
    return 0;
}
