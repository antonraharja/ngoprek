// Homework 27, problem 1 -- solution.
//
// end points one past the last element to add, so the loop runs while
// p < end. When start equals end, the loop does not run and the sum is
// 0. Days 3 to 5 are week[2] to week[4], so the range ends at week + 5.

#include <stdio.h>

int sum_range(const int *start, const int *end) {
    int total = 0;
    for (const int *p = start; p < end; p++) {
        total += *p;
    }
    return total;
}

int main(void) {
    int week[7] = {3, 5, 2, 8, 6, 4, 7};
    size_t count = sizeof(week) / sizeof(week[0]);

    printf("Whole week: %d\n", sum_range(week, week + count));
    printf("Days 3 to 5: %d\n", sum_range(week + 2, week + 5));
    printf("Empty range: %d\n", sum_range(week + 3, week + 3));
    return 0;
}
