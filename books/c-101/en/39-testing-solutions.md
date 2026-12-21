# 39. Testing C code — Homework solutions

The solution files are in `exercises/39/homework/solutions/`. Every
test program below was compiled with `-g -fsanitize=address`, and every
run ended without a report unless one is shown.

## Problem 1 — Test clamp

**Problem.** Write the checks for a finished function, then see which
of them catch a broken version.

**How to think about it.** Go through the list of kinds from the
chapter. `clamp` has two comparisons, `x < low` and `x > high`, so
there are three regions (below, inside, above) and two edges where a
comparison changes its answer. One check per region, one per edge,
and two unusual ranges: `low` equal to `high`, and negative numbers.
A comment on each check says which case it is.

**Worked solution.**

```c
static void test_clamp(void) {
    CHECK(clamp(5, 0, 10) == 5);        // inside
    CHECK(clamp(-3, 0, 10) == 0);       // below
    CHECK(clamp(42, 0, 10) == 10);      // above
    CHECK(clamp(0, 0, 10) == 0);        // on the lower edge
    CHECK(clamp(10, 0, 10) == 10);      // on the upper edge
    CHECK(clamp(9, 3, 3) == 3);         // low and high the same
    CHECK(clamp(-50, -20, -10) == -20); // negative range
}
```

```bash
./test-clamp
```

Output:

    All 7 checks passed.

**Breaking it.** The suggested change, `x < low` to `x <= low`, gives:

```bash
./test-clamp
```

Output:

    All 7 checks passed.

No check fails, and none can: when `x` equals `low`, returning `low` and
returning `x` is the same value. The change does not change what the
function does, so there is nothing to catch. The same is true for
`x > high` to `x >= high`. A change that does break it, returning `low`
instead of `high` in the second `if`:

```bash
./test-clamp
```

Output:

    exercises/39/homework/01-test-clamp.c:46: check failed: clamp(42, 0, 10) == 10
    1 of 7 checks failed.

Tests check what a function does, not how it is written. When a change
to the code passes every test, either it changed nothing that matters,
or a case is missing; deciding which is part of the work.

**Common mistakes.**

- Only "nice" values like 5 inside 0 to 10. The edges are where `<`
  and `<=` mix-ups live.
- `CHECK(clamp(42, 0, 10))`: that checks only that the result is not
  0. A check needs the expected value.

## Problem 2 — Find the bug with tests

**Problem.** Add edge-case tests until one finds the bug, then fix the
module.

**How to think about it.** Each case needs its own array, because
`text_trim` changes the string in place, and a `char` array (not a
string literal, which must not be changed: Chapter 28). Then add the
cases one by one. The empty string stops the program at once:

```bash
./test-text
```

Output:

    =================================================================
    ==299196==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x7052f2ff005f at pc 0x60613b086bc9 bp 0x7ffea0b6fd70 sp 0x7ffea0b6fd60
    READ of size 1 at 0x7052f2ff005f thread T0
        #0 0x60613b086bc8 in text_trim exercises/39/homework/02-trim/text.c:15
        #1 0x60613b086583 in test_trim exercises/39/homework/02-trim/test_text.c:25
        #2 0x60613b086aba in main exercises/39/homework/02-trim/test_text.c:50
        #3 0x7452f4e2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7452f4e2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x60613b086224 in _start (/home/budi/c-work/test-text+0x2224) (BuildId: 5fb85a01fec6e7ab75a4f9af5f93fa5e1c78a5ab)

    Address 0x7052f2ff005f is located in stack of thread T0 at offset 95 in frame
        #0 0x60613b0862f8 in test_trim exercises/39/homework/02-trim/test_text.c:19

      This frame has 7 object(s):
        [32, 52) 'both' (line 20)
        [96, 116) 'empty' (line 24) <== Memory access at offset 95 underflows this variable
        [160, 180) 'spaces' (line 28)
        [224, 244) 'none' (line 32)
        [288, 308) 'one' (line 36)
        [352, 372) 'one_padded' (line 40)
        [416, 436) 'inside' (line 44)
    ...
    SUMMARY: AddressSanitizer: stack-buffer-overflow exercises/39/homework/02-trim/text.c:15 in text_trim

Read it as in Chapter 30: a read of 1 byte, in `text_trim` line 15
(`while (s[end] == ' ')`), one byte **before** the array `empty`
("underflows this variable"). For `""`, `strlen(s) - 1` is not -1:
`size_t` cannot be negative, so it wraps around to the largest
`size_t`, and `s[end]` lands one byte before `s`. A string of only
spaces goes wrong the same way: `end` walks down past index 0.

Without AddressSanitizer, the program might print `All 7 checks
passed.`, crash, or fail a different check, depending on what lies
before the array. This is why the tests run under it.

The fix keeps `end` one **past** the last character that stays. Then 0
is a valid value, and the loop checks `end > start` before it reads
`s[end - 1]`:

```c
// Homework 39, problem 2 -- solution.
//
// end is now one past the last character that stays, so it can be 0,
// and the loop checks end > start before looking at s[end - 1]. For ""
// and "   " the old code started at strlen(s) - 1, which for an empty
// string is not -1 but the largest size_t, and read far outside s.

#include <string.h>

#include "text.h"

void text_trim(char *s) {
    size_t start = 0;
    while (s[start] == ' ') {
        start++;
    }

    size_t end = strlen(s);             // one past the last character
    while (end > start && s[end - 1] == ' ') {
        end--;
    }

    size_t length = end - start;
    for (size_t i = 0; i < length; i++) {
        s[i] = s[start + i];
    }
    s[length] = '\0';
}
```

**Worked solution.** The tests:

```c
// Homework 39, problem 2 -- solution: the tests.
//
// Each case gets its own array, because text_trim changes it. The empty
// string and the string of only spaces are the two that found the bug.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-text exercises/39/homework/solutions/02-trim/test_text.c exercises/39/homework/solutions/02-trim/text.c exercises/39/homework/solutions/02-trim/check.c
// Run:     ./test-text

#include <string.h>

#include "check.h"
#include "text.h"

static void test_trim(void) {
    char both[20] = "  hi  ";
    text_trim(both);
    CHECK(strcmp(both, "hi") == 0);

    char empty[20] = "";
    text_trim(empty);
    CHECK(strcmp(empty, "") == 0);

    char spaces[20] = "   ";
    text_trim(spaces);
    CHECK(strcmp(spaces, "") == 0);

    char none[20] = "hello";
    text_trim(none);
    CHECK(strcmp(none, "hello") == 0);

    char one[20] = "x";
    text_trim(one);
    CHECK(strcmp(one, "x") == 0);

    char one_padded[20] = " x ";
    text_trim(one_padded);
    CHECK(strcmp(one_padded, "x") == 0);

    char inside[20] = "  a  b  ";
    text_trim(inside);
    CHECK(strcmp(inside, "a  b") == 0);
}

int main(void) {
    test_trim();
    return check_summary();
}
```

```bash
./test-text
```

Output:

    All 7 checks passed.

**Common mistakes.**

- `char *s = "  hi  "; text_trim(s);`: the literal must not be changed,
  and the program crashes for a reason that has nothing to do with the
  bug.
- Reusing one array for all cases. A case then starts from what the
  previous one left, and a failure is hard to read.
- Fixing only the empty string with `if (s[0] == '\0') return;`. The
  string of only spaces still fails; the check `end > start` covers
  both.

## Problem 3 — Test the list

**Problem.** Tests for a module that you did not write, from its header
alone.

**How to think about it.** The header comments are the promise: what
each function does, and what it does on failure. Each test function
covers one promise, makes its own list and frees it. `struct int_list`
is public, so the tests may read `count`, `capacity` and `data`
directly; a test for an opaque module would use only its functions.

For 100 values, one `CHECK` per value would print 100 lines when
something breaks. The loop collects one `bool` instead, as
`test_stack.c` does.

**Worked solution.**

```c
// Homework 39, problem 3 -- solution: the tests.
//
// Every test makes its own list and frees it at the end, so the tests
// do not depend on each other, and AddressSanitizer's leak check covers
// each one. The loops over many values collect one bool, so that a
// broken module gives one failed check instead of a hundred.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-int-list exercises/39/homework/solutions/03-test-list/test_int_list.c exercises/39/homework/solutions/03-test-list/int_list.c exercises/39/homework/solutions/03-test-list/check.c
// Run:     ./test-int-list

#include <stdbool.h>
#include <stddef.h>

#include "check.h"
#include "int_list.h"

static void test_new_list_is_empty(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list.count == 0);
    int value = 0;
    CHECK(!list_get(&list, 0, &value));
    list_free(&list);
}

static void test_one_value(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list_append(&list, 42));
    CHECK(list.count == 1);
    int value = 0;
    CHECK(list_get(&list, 0, &value) && value == 42);
    CHECK(!list_get(&list, 1, &value));
    list_free(&list);
}

static void test_many_values(void) {
    struct int_list list;
    list_init(&list);
    bool all_appended = true;
    for (int i = 0; i < 100; i++) {
        if (!list_append(&list, i * i)) {
            all_appended = false;
        }
    }
    CHECK(all_appended);
    CHECK(list.count == 100);
    CHECK(list.capacity >= list.count);

    bool all_right = true;
    int value = 0;
    for (int i = 0; i < 100; i++) {
        if (!list_get(&list, (size_t) i, &value) || value != i * i) {
            all_right = false;
        }
    }
    CHECK(all_right);
    list_free(&list);
}

static void test_bad_index(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list_append(&list, 1));
    CHECK(list_append(&list, 2));
    int value = 99;
    CHECK(!list_get(&list, 2, &value));             // index == count
    CHECK(!list_get(&list, 1000000, &value));
    CHECK(value == 99);                             // left alone
    list_free(&list);
}

static void test_free_and_reuse(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list_append(&list, 5));
    list_free(&list);
    CHECK(list.count == 0);
    CHECK(list.data == NULL);

    CHECK(list_append(&list, 6));                   // usable again
    int value = 0;
    CHECK(list_get(&list, 0, &value) && value == 6);
    list_free(&list);
}

int main(void) {
    test_new_list_is_empty();
    test_one_value();
    test_many_values();
    test_bad_index();
    test_free_and_reuse();
    return check_summary();
}
```

```bash
./test-int-list
```

Output:

    All 20 checks passed.

**Breaking it.** Starting `capacity` at 1 instead of 4:

```bash
./test-int-list
```

Output:

    All 20 checks passed.

The list grows more often, but holds the same values; only
`capacity >= count` looks at the capacity, and it is still true. As in
Problem 1, a change that does not change behaviour cannot fail a test.
Forgetting `list->count++` in `list_append`:

```bash
./test-int-list
```

Output:

    exercises/39/homework/03-test-list/test_int_list.c:38: check failed: list.count == 1
    exercises/39/homework/03-test-list/test_int_list.c:40: check failed: list_get(&list, 0, &value) && value == 42
    exercises/39/homework/03-test-list/test_int_list.c:55: check failed: list.count == 100
    exercises/39/homework/03-test-list/test_int_list.c:65: check failed: all_right
    exercises/39/homework/03-test-list/test_int_list.c:91: check failed: list_get(&list, 0, &value) && value == 6
    5 of 20 checks failed.

**Common mistakes.**

- Testing `list.capacity == 128` after 100 appends. That tests how the
  list grows today, not what it promises, and fails as soon as the
  growth rule changes.
- Not testing that a freed list can be used again. `list_free` promises
  it ("The list can be used again afterwards"), and it is the part that
  breaks if `list_free` forgets to call `list_init`.
- A test that frees nothing. The leak report then hides a real leak in
  the module among the test's own.

## Problem 4 — End-to-end tests for grades

**Problem.** Write input and expected files for a program, from its
rules.

**How to think about it.** The rules are: 90 and up is A, 80 B, 70 C,
60 D, below F; a line that is not a whole number from 0 to 100 gets a
message with its line number and the program goes on; the exit status
is 1 if any line was bad. Each case tests one of those rules:

| Case | Input | Tests |
|---|---|---|
| `empty` | nothing | no output, status 0 |
| `boundaries` | 100, 90, 89, 80, 79, 70, 69, 60, 59, 0 | both sides of every grade limit |
| `bad-lines` | `ninety`, 101, -1, 7.5, an empty line | each kind of bad line, status 1 |
| `mixed` | 88, `abc`, 92 | the program goes on after a bad line |

The expected files are written from the rules, before running. For
`mixed`, the first try was in the order of the input:

    88 B
    grades: line 2: not a score from 0 to 100: [abc]
    92 A
    exit status 1

and the test failed:

```bash
bash exercises/39/homework/04-grades-tests/run-tests.sh
```

Output:

    pass: bad-lines
    pass: basic
    pass: boundaries
    pass: empty
    1d0
    < 88 B
    2a2
    > 88 B
    FAIL: mixed
    1 test(s) failed.

The program is right; the expectation was not. Into a file, `stdout`
waits in its buffer until the program ends, and `stderr` is written at
once, so the message comes first. The expected file must say so.

**Worked solution.** The files in
`exercises/39/homework/solutions/04-grades-tests/tests/`, for example
`mixed-expected.txt`:

    grades: line 2: not a score from 0 to 100: [abc]
    88 B
    92 A
    exit status 1

and `bad-lines-expected.txt`:

Output:

    grades: line 1: not a score from 0 to 100: [ninety]
    grades: line 2: not a score from 0 to 100: [101]
    grades: line 3: not a score from 0 to 100: [-1]
    grades: line 4: not a score from 0 to 100: [7.5]
    grades: line 5: not a score from 0 to 100: []
    exit status 1

```bash
bash exercises/39/homework/solutions/04-grades-tests/run-tests.sh
```

Output:

    pass: bad-lines
    pass: basic
    pass: boundaries
    pass: empty
    pass: mixed
    All tests passed.

**Common mistakes.**

- Running the program and copying its output into the expected files.
  The tests then pass by definition, and test nothing.
- Testing only 95, 85, 75: the boundary 90/89 is where a `>` instead of
  `>=` shows.
- Leaving out the exit status. A program that prints the right
  messages and returns 0 would pass.

## Challenge — Test first

**Problem.** Decide the rules of `parse_time` as checks, then write the
function.

**How to think about it.** The rules, one per check: exactly five
characters, a digit in places 0, 1, 3 and 4, a colon in place 2, hours
up to 23, minutes up to 59, and `*minutes` unchanged on failure. Every
rule gets a text that breaks only that rule: `7:30` (length), `ab:cd`
(digits), `07-30` (colon), `24:00` (hours), `12:60` (minutes). The good
times include both ends of the day, `00:00` and `23:59`.

Against the first version, which checks only the length:

```bash
./parse-time
```

Output:

    exercises/39/homework/05-parse-time.c:52: check failed: parse_time("07:30", &m) && m == 450
    exercises/39/homework/05-parse-time.c:53: check failed: parse_time("12:05", &m) && m == 725
    exercises/39/homework/05-parse-time.c:54: check failed: parse_time("23:59", &m) && m == 1439
    exercises/39/homework/05-parse-time.c:56: check failed: !parse_time("24:00", &m)
    exercises/39/homework/05-parse-time.c:57: check failed: !parse_time("12:60", &m)
    exercises/39/homework/05-parse-time.c:60: check failed: !parse_time("07-30", &m)
    exercises/39/homework/05-parse-time.c:61: check failed: !parse_time("ab:cd", &m)
    exercises/39/homework/05-parse-time.c:64: check failed: !parse_time("+7:30", &m)
    exercises/39/homework/05-parse-time.c:67: check failed: !parse_time("99:99", &m)
    exercises/39/homework/05-parse-time.c:68: check failed: m == 99
    10 of 15 checks failed.

Four of the five that pass are texts of the wrong length, the one
thing the first version checks. The fifth, `00:00`, passes by luck: the
first version always stores 0. The failures are now a to-do list.

`parse_int` does not fit here: it accepts `+7` and ` 7`, which are not
two digits. The function checks the form character by character with
`isdigit` (Chapter 13), and computes only when the form is right.

**Worked solution.**

```c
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
```

```bash
./parse-time
```

Output:

    All 15 checks passed.

**Common mistakes.**

- `sscanf(text, "%d:%d", &h, &m) == 2`. It accepts `7:30`, `07:3`,
  ` 7:30` and `07:30abc`; each of those needs a check of its own
  afterwards.
- Storing into `*minutes` before the range check. `99:99` then changes
  `m`, and the last check fails.
- Writing all the code first and the tests after. The tests then
  follow what the code does, and `+7:30` is easy to miss.

## Done?

You can now write a test program without a framework, with a `CHECK`
macro that reports file, line and condition; test a module from its own
`test_<module>.c`; choose cases at the edges, including the error
paths; run every test under AddressSanitizer; test a whole program with
input files and `diff`; and write the tests before the code. The next
chapter, [Building with make](40-building-with-make.html), builds the
program and its tests with one command, so that running them is never
too much work.
