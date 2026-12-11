// Chapter 19 example: count how many times the inner body runs.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-runs exercises/19/07-count-runs.c
// Run:     ./count-runs

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("n: ");
    fgets(line, sizeof line, stdin);
    int n = atoi(line);

    long long square = 0;
    for (int row = 1; row <= n; row++) {
        for (int col = 1; col <= n; col++) {
            square++;
        }
    }

    long long triangle = 0;
    for (int row = 1; row <= n; row++) {
        for (int col = 1; col <= row; col++) {
            triangle++;
        }
    }

    printf("Square:   %lld runs\n", square);
    printf("Triangle: %lld runs\n", triangle);
    return 0;
}
