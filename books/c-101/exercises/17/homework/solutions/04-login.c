// Homework 17, problem 4 -- solution.
//
// An empty string has '\0' as its first character, so name[0] == '\0'
// tests for it. Both strcmp calls must give 0, so && joins them.
// When the name is wrong, && skips the second strcmp.

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";
    char password[50] = "";

    printf("Name:     ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Password: ");
    fgets(password, sizeof password, stdin);
    password[strcspn(password, "\n")] = '\0';

    if (name[0] == '\0') {
        puts("Name is empty.");
    } else if (strcmp(name, "keiko") == 0 && strcmp(password, "swordfish") == 0) {
        printf("Welcome, %s.\n", name);
    } else {
        puts("Wrong name or password.");
    }
    return 0;
}
