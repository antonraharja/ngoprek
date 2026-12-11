// Homework 24, problem 2 -- solution.
//
// 1. count is a local variable of main, so print_report cannot see it.
//    It becomes a second parameter.
// 2. best was declared inside the if, so it was gone before the next
//    round and after the loop. It is declared once, before the loop,
//    and only assigned inside.
// 3. i belongs to the for loop. After the loop, the number of scores
//    checked is count.

#include <stdio.h>

void print_report(int passed, size_t count) {
    printf("%d of %zu passed\n", passed, count);
}

int main(void) {
    int scores[5] = {72, 45, 90, 58, 81};
    size_t count = sizeof(scores) / sizeof(scores[0]);
    int passed = 0;
    int best = 0;

    for (size_t i = 0; i < count; i++) {
        if (scores[i] >= 60) {
            passed++;
        }
        if (i == 0 || scores[i] > best) {
            best = scores[i];
        }
    }

    printf("Checked %zu scores\n", count);
    printf("Best score: %d\n", best);
    print_report(passed, count);
    return 0;
}
