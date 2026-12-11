// Homework 13, problem 3 -- solution.
//
// name[0] is the first letter. toupper gives its upper-case version,
// which is stored back in the same position. strlen counts the text,
// sizeof the whole array.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[20] = "keiko";

    name[0] = toupper(name[0]);
    printf("%s\n", name);
    printf("%zu letters in an array of %zu\n", strlen(name), sizeof(name));
    return 0;
}
