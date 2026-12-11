// Homework 22, challenge -- solution.
//
// counts[0] is for 'a', counts[1] for 'b', and so on: a lower-case
// letter c belongs at index c - 'a'. The letters a to z have codes that
// follow each other, so the index is 0 to 25.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int counts[26] = {0};

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (isalpha(line[i])) {
            char c = tolower(line[i]);
            counts[c - 'a']++;
        }
    }

    for (int i = 0; i < 26; i++) {
        if (counts[i] > 0) {
            printf("%c: %d\n", 'a' + i, counts[i]);
        }
    }
    return 0;
}
