// Homework 12, problem 3 -- solution.
//
// 3600 seconds make an hour, 60 a minute. / gives how many whole
// hours fit; % gives what is left over, which is split again.

#include <stdio.h>

int main(void) {
    int total_seconds = 7384;

    printf("Total: %d\n", total_seconds);

    int hours = total_seconds / 3600;
    int rest = total_seconds % 3600;
    int minutes = rest / 60;
    int seconds = rest % 60;

    printf("%d s = %d h %d min %d s\n", total_seconds, hours, minutes, seconds);
    return 0;
}
