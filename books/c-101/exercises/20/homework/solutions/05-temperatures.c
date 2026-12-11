// Homework 20, challenge -- solution.
//
// A sentinel loop that counts, accumulates, tracks the lowest and the
// highest, and counts the readings below zero. lowest and highest take
// the first reading (count == 0), not a made-up starting number.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int count = 0;
    int total = 0;
    int lowest = 0;
    int highest = 0;
    int below_zero = 0;

    while (true) {
        printf("Temperature: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (line[0] == '\n') {
            break;
        }

        int temp = 0;
        if (sscanf(line, "%d", &temp) != 1) {
            puts("Skipped.");
            continue;
        }

        if (count == 0 || temp < lowest) {
            lowest = temp;
        }
        if (count == 0 || temp > highest) {
            highest = temp;
        }
        if (temp < 0) {
            below_zero++;
        }
        total += temp;
        count++;
    }

    if (count == 0) {
        puts("No readings.");
    } else {
        printf("%d readings\n", count);
        printf("lowest %d, highest %d\n", lowest, highest);
        printf("average %.1f\n", (double) total / count);
        printf("%d below zero\n", below_zero);
    }
    return 0;
}
