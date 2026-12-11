// Homework 09, problem 4 -- solution.
//
// One format string for every row. The header uses %7s where the
// data rows use %7d, because the header cells are strings.

#include <stdio.h>

int main(void) {
    printf("%-8s %7s %7s\n", "Name", "Attack", "Defense");
    printf("%-8s %7d %7d\n", "Keiko", 12, 8);
    printf("%-8s %7d %7d\n", "Bo", 7, 15);
    printf("%-8s %7d %7d\n", "Amara", 20, 3);
    return 0;
}
