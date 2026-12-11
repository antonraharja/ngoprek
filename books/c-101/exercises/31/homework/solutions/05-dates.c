// Homework 31, challenge -- solution.
//
// next_day works on a copy and returns it: add one day, and when the
// day passes the end of the month, go to day 1 of the next month; when
// the month passes 12, go to January of the next year. date_add calls
// it days times. valid_date checks the parts before anything else uses
// them, so days_in_month never sees month 0 or 13.

#include <stdbool.h>
#include <stdio.h>

struct date {
    int year;
    int month;
    int day;
};

bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int days_in_month(int year, int month) {
    const int DAYS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap_year(year)) {
        return 29;
    }
    return DAYS[month - 1];
}

bool valid_date(struct date d) {
    if (d.year < 1 || d.month < 1 || d.month > 12 || d.day < 1) {
        return false;
    }
    return d.day <= days_in_month(d.year, d.month);
}

struct date next_day(struct date d) {
    d.day++;
    if (d.day > days_in_month(d.year, d.month)) {
        d.day = 1;
        d.month++;
        if (d.month > 12) {
            d.month = 1;
            d.year++;
        }
    }
    return d;
}

struct date date_add(struct date d, int days) {
    for (int i = 0; i < days; i++) {
        d = next_day(d);
    }
    return d;
}

void print_date(struct date d) {
    printf("%04d-%02d-%02d", d.year, d.month, d.day);
}

int main(void) {
    char line[50] = "";
    struct date start = {0};
    int days = 0;

    printf("Date (YYYY-MM-DD): ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    if (sscanf(line, "%d-%d-%d", &start.year, &start.month, &start.day) != 3 ||
        !valid_date(start)) {
        puts("Not a valid date.");
        return 1;
    }

    printf("Days to add: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    if (sscanf(line, "%d", &days) != 1 || days < 0) {
        puts("Need a whole number of at least 0.");
        return 1;
    }

    print_date(start);
    printf(" + %d days = ", days);
    print_date(date_add(start, days));
    printf("\n");
    return 0;
}
