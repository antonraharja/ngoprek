// Homework 20, problem 4 -- solution.
//
// len counts the initials so far and is also the index where the next
// one goes. The check at the top of the loop keeps one place free for
// the '\0' that is written after each letter.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";
    char initials[10] = "";
    size_t len = 0;

    printf("Full name: ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    for (size_t i = 0; name[i] != '\0'; i++) {
        if (len == sizeof(initials) - 1) {
            break;
        }
        if (isalpha(name[i]) && (i == 0 || name[i - 1] == ' ')) {
            initials[len] = toupper(name[i]);
            len++;
            initials[len] = '\0';
        }
    }

    printf("Initials: %s\n", initials);
    return 0;
}
