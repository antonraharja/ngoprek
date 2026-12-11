// Homework 27, problem 3 -- solution.
//
// The comparison function receives two const void pointers. It turns
// them back into pointers to double and compares the doubles with < and
// >. It does not return x - y: that is a double, and turned into an int
// a difference such as 0.04 becomes 0, which says "equal".

#include <stdio.h>
#include <stdlib.h>

int compare_doubles(const void *a, const void *b) {
    double x = *(const double *) a;
    double y = *(const double *) b;
    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

int main(void) {
    double prices[7] = {2.25, 0.99, 4.00, 1.20, 0.45, 3.80, 1.25};
    size_t count = sizeof(prices) / sizeof(prices[0]);

    qsort(prices, count, sizeof(prices[0]), compare_doubles);

    printf("Sorted:");
    for (size_t i = 0; i < count; i++) {
        printf(" %.2f", prices[i]);
    }
    printf("\n");

    printf("Cheapest three: %.2f %.2f %.2f\n", prices[0], prices[1], prices[2]);
    printf("Most expensive: %.2f\n", prices[count - 1]);
    return 0;
}
