// Chapter 20 example: lowest and highest value, starting from the first one.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o min-max exercises/20/02-min-max.c
// Run:     ./min-max

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const int DAYS = 5;
    char line[50] = "";
    int lowest = 0;
    int highest = 0;

    for (int day = 1; day <= DAYS; day++) {
        printf("Temperature on day %d: ", day);
        fgets(line, sizeof line, stdin);
        int temp = atoi(line);

        if (day == 1 || temp < lowest) {
            lowest = temp;
        }
        if (day == 1 || temp > highest) {
            highest = temp;
        }
    }

    printf("Lowest %d, highest %d\n", lowest, highest);
    return 0;
}
