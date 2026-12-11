// Homework 21, challenge: Clock.
//
// Read an hour from 0 to 23 and a minute from 0 to 59, then print the
// time on a 12-hour clock with AM or PM:
//   Hour (0 to 23): 15
//   Minute (0 to 59): 7
//   Time: 3:07 PM
// Hour 0 is 12 AM, hour 12 is 12 PM.
//
// Write two functions:
//   int read_in_range(int low, int high)
//     As in exercises/21/09-read-in-range.c: read a line, return the
//     number when it is from low to high, otherwise print
//     "Enter a number from <low> to <high>: " and read again. When the
//     input runs out, print a newline and return low - 1.
//   void print_12_hour(int hour, int minute)
//     Print the "Time: ..." line. The minute always has two digits
//     (%02d, Chapter 14).
// main prints each prompt, calls read_in_range, and ends with
// "No time given." and return 1 when the input runs out.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o clock exercises/21/homework/05-clock.c
// Run:     ./clock

#include <stdbool.h>
#include <stdio.h>

// TODO: write read_in_range and print_12_hour here, above main.

int main(void) {
    // TODO: read the hour and the minute and print the time, in place
    // of this placeholder line:
    puts("TODO: replace this line");
    return 0;
}
