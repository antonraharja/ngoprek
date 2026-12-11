// Chapter 20 example: read scores until a blank line or the end of input.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sentinel exercises/20/06-sentinel.c
// Run:     ./sentinel

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int total = 0;
    int count = 0;

    puts("Enter scores from 1 to 100, one per line. A blank line ends.");

    while (true) {
        printf("Score: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;                  // end of input
        }
        if (line[0] == '\n') {
            break;                  // blank line: the sentinel
        }

        int score = 0;
        if (sscanf(line, "%d", &score) != 1 || score < 1 || score > 100) {
            puts("Skipped.");
            continue;
        }

        total += score;
        count++;
    }

    if (count > 0) {
        printf("%d scores, average %.2f\n", count, (double) total / count);
    } else {
        puts("No scores entered.");
    }
    return 0;
}
