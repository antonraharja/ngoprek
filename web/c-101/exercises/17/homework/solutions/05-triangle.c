// Homework 17, challenge -- solution.
//
// Each rule gets a bool with a name, so the if chain at the end reads
// like the task. The checks for "equilateral" come before "isosceles",
// because three equal sides also have two equal sides.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int a = 0;
    int b = 0;
    int c = 0;

    printf("Three sides: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d %d %d", &a, &b, &c) != 3) {
        puts("Type three whole numbers, such as 3 4 5.");
    } else {
        bool all_positive = a > 0 && b > 0 && c > 0;
        bool sides_fit = a + b > c && a + c > b && b + c > a;
        bool all_equal = a == b && b == c;
        bool two_equal = a == b || b == c || a == c;

        if (!all_positive || !sides_fit) {
            puts("Not a triangle.");
        } else if (all_equal) {
            puts("Equilateral: all three sides are equal.");
        } else if (two_equal) {
            puts("Isosceles: two sides are equal.");
        } else {
            puts("Scalene: no sides are equal.");
        }
    }
    return 0;
}
