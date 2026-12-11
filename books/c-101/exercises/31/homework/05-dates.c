// Homework 31, challenge: Dates.
//
// Define struct date with year, month and day. Write:
//   bool is_leap_year(int year)
//       (divisible by 4 and not by 100, or divisible by 400)
//   int days_in_month(int year, int month)
//   bool valid_date(struct date d)
//   struct date next_day(struct date d)
//   struct date date_add(struct date d, int days)
//   void print_date(struct date d)       (as YYYY-MM-DD)
// main reads a date in the form 2024-02-27 and a number of days of at
// least 0, and prints the date that many days later. Two runs:
//   Date (YYYY-MM-DD): 2024-02-27
//   Days to add: 3
//   2024-02-27 + 3 days = 2024-03-01
//
//   Date (YYYY-MM-DD): 2023-12-30
//   Days to add: 40
//   2023-12-30 + 40 days = 2024-02-08
// A date that does not exist, such as 2023-02-29, prints
// "Not a valid date." and the program returns 1.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o dates exercises/31/homework/05-dates.c
// Run:     ./dates

#include <stdbool.h>
#include <stdio.h>

// TODO: define struct date and write the functions here.

int main(void) {
    char line[50] = "";

    printf("Date (YYYY-MM-DD): ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    // TODO: read the date and the number of days, and print the result.
    puts("TODO: replace this line");
    return 0;
}
