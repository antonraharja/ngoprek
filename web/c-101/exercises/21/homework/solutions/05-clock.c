// Homework 21, challenge -- solution.
//
// read_in_range is the function from exercises/21/09-read-in-range.c.
// print_12_hour turns 0 into 12, 13-23 into 1-11, and picks AM or PM
// from the original hour.

#include <stdbool.h>
#include <stdio.h>

int read_in_range(int low, int high) {
    char line[50] = "";
    int number = 0;

    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return low - 1;
        }
        if (sscanf(line, "%d", &number) == 1 && number >= low && number <= high) {
            return number;
        }
        printf("Enter a number from %d to %d: ", low, high);
    }
}

void print_12_hour(int hour, int minute) {
    char suffix = 'A';
    if (hour >= 12) {
        suffix = 'P';
    }

    int shown = hour % 12;
    if (shown == 0) {
        shown = 12;
    }

    printf("Time: %d:%02d %cM\n", shown, minute, suffix);
}

int main(void) {
    printf("Hour (0 to 23): ");
    int hour = read_in_range(0, 23);
    if (hour < 0) {
        puts("No time given.");
        return 1;
    }

    printf("Minute (0 to 59): ");
    int minute = read_in_range(0, 59);
    if (minute < 0) {
        puts("No time given.");
        return 1;
    }

    print_12_hour(hour, minute);
    return 0;
}
