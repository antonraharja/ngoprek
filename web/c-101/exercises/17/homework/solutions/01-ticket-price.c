// Homework 17, problem 1 -- solution.
//
// The first condition joins three reasons to reject the input with ||.
// sscanf comes first: if it found no number, || stops there and the
// two age tests are skipped. The second condition joins the two
// cheap groups.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int age = 0;

    printf("Age: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d", &age) != 1 || age < 0 || age > 130) {
        puts("That is not an age.");
    } else if (age < 12 || age >= 65) {
        puts("Ticket: 5");
    } else {
        puts("Ticket: 10");
    }
    return 0;
}
