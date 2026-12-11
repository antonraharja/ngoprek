// Chapter 19 example: break leaves only the loop it is in.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o break-inner exercises/19/05-break-inner.c
// Run:     ./break-inner

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    // Every pair a x b = 12 with a and b from 1 to 9. The break ends
    // the inner loop; the outer loop carries on with the next a.
    printf("All pairs:\n");
    for (int a = 1; a <= 9; a++) {
        for (int b = 1; b <= 9; b++) {
            if (a * b == 12) {
                printf("%d x %d\n", a, b);
                break;
            }
        }
    }

    // Only the first pair. The flag stops the outer loop as well.
    printf("First pair:\n");
    bool found = false;
    for (int a = 1; a <= 9 && !found; a++) {
        for (int b = 1; b <= 9; b++) {
            if (a * b == 12) {
                printf("%d x %d\n", a, b);
                found = true;
                break;
            }
        }
    }
    return 0;
}
