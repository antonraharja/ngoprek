// Homework 16, problem 3 -- solution.
//
// Integer division drops the last digit: 73 / 10 is 7. That leaves
// eleven possible values, 0 to 10, which a switch can list. 100 / 10
// is 10, so case 10 shares the A with case 9. The range check comes
// first, so -5 or 250 never reach the switch.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Score: ");
    fgets(line, sizeof line, stdin);
    int score = atoi(line);

    if (score < 0) {
        puts("Score must be from 0 to 100.");
    } else if (score > 100) {
        puts("Score must be from 0 to 100.");
    } else {
        switch (score / 10) {
        case 10:
        case 9:
            puts("Grade: A");
            break;
        case 8:
            puts("Grade: B");
            break;
        case 7:
            puts("Grade: C");
            break;
        case 6:
            puts("Grade: D");
            break;
        default:
            puts("Grade: F");
            break;
        }
    }
    return 0;
}
