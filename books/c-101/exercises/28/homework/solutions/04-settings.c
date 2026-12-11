// Homework 28, problem 4 -- solution.
//
// The outer split is the one from exercises/28/05-split.c. A field is
// not a string on its own (it does not end with '\0'), so print_setting
// cannot use strchr on it: strchr would run past the field into the
// next ones. It looks for '=' with memchr, which searches only the
// given number of characters.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void print_setting(const char *start, size_t length) {
    if (length == 0) {
        return;
    }
    const char *equals = memchr(start, '=', length);
    if (equals == NULL) {
        printf("no value: %.*s\n", (int) length, start);
        return;
    }
    size_t key_length = equals - start;
    size_t value_length = length - key_length - 1;
    printf("%.*s -> %.*s\n", (int) key_length, start, (int) value_length, equals + 1);
}

int main(void) {
    const char *line = "name=Budi;level=3;class=mage;;color;home=Bandung";
    const char *start = line;

    while (true) {
        const char *semicolon = strchr(start, ';');
        if (semicolon == NULL) {
            print_setting(start, strlen(start));
            break;
        }
        print_setting(start, semicolon - start);
        start = semicolon + 1;
    }
    return 0;
}
