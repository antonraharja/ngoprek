// Homework 39, challenge -- solution.
//
// The tests came first, so the rules are written down as checks before
// any code: the length, a digit in each of the four places, the colon,
// and both ranges. parse_time checks the form before it computes
// anything, and stores into *minutes only at the very end, so a text
// that fails leaves it alone. parse_int is not used: it would accept
// "+7" and " 7", which are not two digits.

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int checks_run = 0;
static int checks_failed = 0;

static void check_record(bool ok, const char *text, const char *file, int line) {
    checks_run++;
    if (!ok) {
        checks_failed++;
        fprintf(stderr, "%s:%d: check failed: %s\n", file, line, text);
    }
}

#define CHECK(cond) check_record((cond), #cond, __FILE__, __LINE__)

// Converts a time written HH:MM to minutes since midnight and stores it
// in *minutes. Returns false, and leaves *minutes unchanged, when text
// is not exactly two digits, a colon and two digits, or the hours are
// above 23 or the minutes above 59.
bool parse_time(const char *text, int *minutes) {
    if (strlen(text) != 5 || text[2] != ':') {
        return false;
    }
    const size_t digit_places[4] = {0, 1, 3, 4};
    for (size_t i = 0; i < 4; i++) {
        bool is_digit = isdigit(text[digit_places[i]]);
        if (!is_digit) {
            return false;
        }
    }

    int hours = (text[0] - '0') * 10 + (text[1] - '0');
    int mins = (text[3] - '0') * 10 + (text[4] - '0');
    if (hours > 23 || mins > 59) {
        return false;
    }
    *minutes = hours * 60 + mins;
    return true;
}

static void test_parse_time(void) {
    int m = 0;
    CHECK(parse_time("00:00", &m) && m == 0);       // first minute
    CHECK(parse_time("07:30", &m) && m == 450);
    CHECK(parse_time("12:05", &m) && m == 725);
    CHECK(parse_time("23:59", &m) && m == 1439);    // last minute

    CHECK(!parse_time("24:00", &m));                // hours too large
    CHECK(!parse_time("12:60", &m));                // minutes too large
    CHECK(!parse_time("7:30", &m));                 // one digit for hours
    CHECK(!parse_time("07:3", &m));                 // one digit for minutes
    CHECK(!parse_time("07-30", &m));                // no colon
    CHECK(!parse_time("ab:cd", &m));                // no digits
    CHECK(!parse_time("", &m));                     // empty
    CHECK(!parse_time("07:30 ", &m));               // something after
    CHECK(!parse_time("+7:30", &m));                // a sign is not a digit

    m = 99;
    CHECK(!parse_time("99:99", &m));
    CHECK(m == 99);                                 // unchanged after a failure
}

int main(void) {
    test_parse_time();

    if (checks_failed > 0) {
        printf("%d of %d checks failed.\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed.\n", checks_run);
    return EXIT_SUCCESS;
}
