// Homework 12, challenge -- solution.
//
// a * a + b * b is computed in int (74), then sqrt turns it into a
// double. round gives a double with nothing after the point (9.0),
// and the cast turns that into the int 9. Compile with -lm at the
// end, as in the starter.

#include <math.h>
#include <stdio.h>

int main(void) {
    int a = 5;
    int b = 7;

    printf("a = %d, b = %d\n", a, b);

    double c = sqrt(a * a + b * b);
    int c_rounded = (int)round(c);

    printf("c = %.2f\n", c);
    printf("c rounded = %d\n", c_rounded);
    return 0;
}
