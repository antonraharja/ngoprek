// Homework 14, problem 2 -- solution.
//
// tag holds 8 chars: 7 letters and the '\0'. snprintf keeps what fits
// and returns the length the whole text would have had.

#include <stdio.h>
#include <string.h>

int main(void) {
    char long_name[] = "Christopher";
    char tag[8] = "";

    int wanted = snprintf(tag, sizeof(tag), "%s", long_name);
    puts(tag);
    printf("wanted %d, kept %zu\n", wanted, strlen(tag));
    return 0;
}
