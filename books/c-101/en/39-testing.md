# 39. Testing C code

Every program in this book has been tested by hand: compile, run, type
some input, look at the output, decide whether it is right. That works
once. It does not work the tenth time, after a small change to a
function that five other functions use, when nobody remembers which
inputs mattered.

A **test** is a piece of code that calls your code with a known input
and checks the result against the answer it should give. A **test
program** is a collection of tests that runs them all and reports which
ones failed. It runs in a second, as often as you like, and it never
forgets a case.

Many languages come with a test tool. C does not: the standard library
has `assert` (Chapter 38), and nothing else. There are test frameworks
for C, but you do not need one. This chapter builds a test runner of
about twenty lines and uses it for everything:

1. A `CHECK` macro that reports the file, line and text of a failed
   check, and an exit status.
2. A test program for a module, in its own file.
3. Choosing test cases: empty, one, many, boundaries, bad input.
4. Testing `parse_int` from Chapter 38 and the stack from Chapter 35,
   including their error paths.
5. Running tests under AddressSanitizer, every time.
6. Testing a whole program from the outside, with input files and
   `diff`.
7. Writing the tests first.

The examples are in `exercises/39/`.

## A first test program

The function to test is `is_leap_year`. A year is a leap year when it
is divisible by 4, except years divisible by 100, except again years
divisible by 400. This is `exercises/39/01-check.c`:

```c
// Chapter 39 example: a test program with no framework. CHECK(cond)
// counts a check and, when cond is false, prints where it is and what it
// says. main returns EXIT_FAILURE if any check failed.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o check exercises/39/01-check.c
// Run:     ./check

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// The function under test.
bool is_leap_year(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    return year % 4 == 0;
}

// The test runner: two counters, a function that records one check,
// and a macro that calls it with the text and place of the check.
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

static void test_is_leap_year(void) {
    CHECK(is_leap_year(2024));          // divisible by 4
    CHECK(!is_leap_year(2023));         // not divisible by 4
    CHECK(!is_leap_year(1900));         // divisible by 100
    CHECK(!is_leap_year(2100));
    CHECK(is_leap_year(2000));          // divisible by 400
    CHECK(is_leap_year(1600));
}

int main(void) {
    test_is_leap_year();

    if (checks_failed > 0) {
        printf("%d of %d checks failed.\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed.\n", checks_run);
    return EXIT_SUCCESS;
}
```

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o check exercises/39/01-check.c
./check
```

Output:

    All 6 checks passed.

The program has three parts.

**The function under test**, unchanged from how it would be in a
program.

**The test runner.** Two counters, `checks_run` and `checks_failed`,
and `check_record`, which counts one check and prints a message when
it failed. Both counters and the function are `static`: private to
this file (Chapter 25).

**The tests.** `test_is_leap_year` is one `CHECK` per case, each with a
comment saying which rule it tests. The checks are plain conditions:
`is_leap_year(2024)` must be true, `!is_leap_year(1900)` must be true.
`main` runs the tests, then prints a summary and returns
`EXIT_FAILURE` if any check failed.

### `CHECK` is a macro

The new part is the line with `#define`:

```c
#define CHECK(cond) check_record((cond), #cond, __FILE__, __LINE__)
```

Chapter 25 used `#define` for a name that stands for a value. A
`#define` with brackets right after the name is a **function-like
macro**: it takes arguments, and every use of it is replaced by its
text, with the arguments filled in, before the program is compiled.
`gcc -E` shows a program after this replacement. The last three checks
of `01-check.c` become:

```bash
gcc -E exercises/39/01-check.c | grep 'check_record((' | tail -3
```

Output:

        check_record((!is_leap_year(2100)), "!is_leap_year(2100)", "exercises/39/01-check.c", 41);
        check_record((is_leap_year(2000)), "is_leap_year(2000)", "exercises/39/01-check.c", 42);
        check_record((is_leap_year(1600)), "is_leap_year(1600)", "exercises/39/01-check.c", 43);

Three things in the macro could not be done with a function:

- **`#cond`** turns the argument into a string literal, with the exact
  text that was written in the brackets: `"is_leap_year(2000)"`. This
  is called **stringising**. A function receives only the value, `0`
  or `1`, never the code that computed it.
- **`__FILE__`** is the name of the source file, as a string. It is
  replaced where the macro is used, so it is the test's file.
- **`__LINE__`** is the line number, an `int`, again of the line where
  `CHECK` is written, not of the macro.

`(cond)` keeps the brackets around the argument, so that a condition
with operators is evaluated as one value. The rest of the work is in
an ordinary function, `check_record`, where it can be read and
debugged as normal code. That is the way this book uses macros: as
thin as possible, and only for what a function cannot do.

A macro is text replacement, without types and without the checks
that a function call gets. Keep its arguments simple, give every
argument brackets in the replacement text, and write its name in
`ALL_CAPS`, so that a reader knows it is not a function.

### `CHECK` versus `assert`

Chapter 35 tested the stack with `assert`. `CHECK` differs in three
ways:

- **A failed check does not stop the program.** The other checks still
  run, so one run shows every failure, not just the first.
- **It never disappears.** `NDEBUG` removes `assert`, and every call
  inside it (Chapter 38). `CHECK` is your own macro, and stays.
- **There is a count and an exit status**, which scripts and `make`
  (Chapter 40) can use.

## A failing check

A test is only useful if it can fail. `exercises/39/02-failing-check.c`
has the same tests, and a common bug in `is_leap_year`: the rule for
400 is missing.

```c
bool is_leap_year(int year) {
    if (year % 100 == 0) {              // BUG: forgets years divisible by 400
        return false;
    }
    return year % 4 == 0;
}
```

```bash
./failing-check
```

Output:

    exercises/39/02-failing-check.c:39: check failed: is_leap_year(2000)
    exercises/39/02-failing-check.c:40: check failed: is_leap_year(1600)
    2 of 6 checks failed.

```bash
echo $?
```

Output:

    1

Each failure is one line in the form GCC uses for its messages,
`file:line: text`, so VS Code turns it into a link to the check.
The text is the condition as written in the test. Together they say
which input gave the wrong answer: 2000 and 1600, the two years
divisible by 400. That points straight at the missing rule.

Failures go to `stderr` and the summary to `stdout`, like errors and
results in Chapter 38.

::: try-this
Put a mistake into `is_leap_year` in `exercises/39/01-check.c`: change
`year % 4 == 0` to `year % 4 != 0`. Before running it, write down which
checks you expect to fail. Then run it and compare.
:::

## Testing a module

A test program is most useful for a module (Chapter 35): code behind a
header, used by other programs. The tests go in a separate file named
after the module, `test_<module>.c`, with its own `main`. It is
compiled together with the module's `.c` file, **instead of** the
program's `main.c`:

    program:  main.c       + parse.c   ->  ./sum
    tests:    test_parse.c + parse.c + check.c  ->  ./test-parse

The module itself does not change, and does not know it is being
tested. The test file uses only what the header offers, like any
other user of the module.

The runner moves into a module of its own, `check.h` and `check.c`,
so that every test program can use it. This is
`exercises/39/03-test-parse/check.h`:

```c
// Chapter 39 example: the interface of the check module, a minimal test
// runner. A test program includes this file and is compiled with
// check.c.

#ifndef CHECK_H
#define CHECK_H

#include <stdbool.h>

// Records whether cond is true. A failed check prints the file, the
// line and the text of the condition to stderr.
#define CHECK(cond) check_record((cond), #cond, __FILE__, __LINE__)

// Counts one check. Prints a message to stderr when ok is false. Called
// through CHECK, not directly.
void check_record(bool ok, const char *text, const char *file, int line);

// Prints how many checks ran and how many failed. Returns EXIT_SUCCESS
// when none failed, EXIT_FAILURE otherwise, for main to return.
int check_summary(void);

#endif
```

and `check.c`:

```c
// Chapter 39 example: the check module. The two counters are private to
// this file.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "check.h"

static int checks_run = 0;
static int checks_failed = 0;

void check_record(bool ok, const char *text, const char *file, int line) {
    checks_run++;
    if (!ok) {
        checks_failed++;
        fprintf(stderr, "%s:%d: check failed: %s\n", file, line, text);
    }
}

int check_summary(void) {
    if (checks_failed > 0) {
        printf("%d of %d checks failed.\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed.\n", checks_run);
    return EXIT_SUCCESS;
}
```

The macro is in the header, because every test file that uses it must
see it. It calls `check_record`, which is now a normal function of the
module, with the name prefix of Chapter 25. `check_summary` prints the
result and returns the exit status, so `main` ends with
`return check_summary();`.

`parse.h` and `parse.c` hold `parse_int` from Chapter 38, unchanged.

## Choosing test cases

The hard part of testing is not the code but the cases. Running a
function with ten ordinary inputs tests the same path ten times. Bugs
live at the edges. For each function, go through this list:

| Kind | Examples |
|---|---|
| **Empty** | the empty string, an empty list, 0 values |
| **One** | one character, one element, one node |
| **Many** | enough to make a list grow several times |
| **Boundaries** | the first and last allowed value, and one past each: 0 and 100 for a score, `INT_MAX` and `INT_MAX + 1` |
| **Bad input** | text that is not a number, a missing item, a value that is out of range |
| **What a failure leaves** | the out-parameter after a `false`, the list after a failed remove |

Most of these have shown up already in this book: the four places of an
insert in Chapter 34, the empty list in `list_largest`, the off-by-one
loops of Chapter 22. A test makes such a case permanent.

### Testing `parse_int`

`parse_int` has a written promise, in its comment in `parse.h`. The
tests check every part of it. This is
`exercises/39/03-test-parse/test_parse.c`:

```c
// Chapter 39 example: tests for the parse module. It is compiled with
// parse.c and check.c instead of a program's main.c, and uses parse_int
// only through parse.h. The limits assume a 4-byte int, as on Ubuntu.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-parse exercises/39/03-test-parse/test_parse.c exercises/39/03-test-parse/parse.c exercises/39/03-test-parse/check.c
// Run:     ./test-parse

#include <limits.h>

#include "check.h"
#include "parse.h"

static void test_whole_numbers(void) {
    int n = 0;
    CHECK(parse_int("0", &n) && n == 0);
    CHECK(parse_int("42", &n) && n == 42);
    CHECK(parse_int("-17", &n) && n == -17);
    CHECK(parse_int("+5", &n) && n == 5);
    CHECK(parse_int("007", &n) && n == 7);
}

static void test_spaces(void) {
    int n = 0;
    CHECK(parse_int("  8", &n) && n == 8);  // before the number: allowed
    CHECK(!parse_int("8 ", &n));            // after it: not allowed
    CHECK(!parse_int(" ", &n));
}

static void test_not_numbers(void) {
    int n = 0;
    CHECK(!parse_int("", &n));
    CHECK(!parse_int("abc", &n));
    CHECK(!parse_int("-", &n));
    CHECK(!parse_int("12abc", &n));
    CHECK(!parse_int("4.5", &n));
    CHECK(!parse_int("0x1F", &n));
    CHECK(!parse_int("1 2", &n));
    CHECK(!parse_int("12\n", &n));          // the newline must be removed first
}

static void test_limits(void) {
    int n = 0;
    CHECK(parse_int("2147483647", &n) && n == INT_MAX);
    CHECK(parse_int("-2147483648", &n) && n == INT_MIN);
    CHECK(!parse_int("2147483648", &n));    // one more than INT_MAX
    CHECK(!parse_int("-2147483649", &n));   // one less than INT_MIN
    CHECK(!parse_int("99999999999999999999", &n));  // too large for long
}

static void test_failure_leaves_out_alone(void) {
    int n = 123;
    CHECK(!parse_int("abc", &n));
    CHECK(n == 123);
    CHECK(!parse_int("2147483648", &n));
    CHECK(n == 123);
}

int main(void) {
    test_whole_numbers();
    test_spaces();
    test_not_numbers();
    test_limits();
    test_failure_leaves_out_alone();
    return check_summary();
}
```

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-parse exercises/39/03-test-parse/test_parse.c exercises/39/03-test-parse/parse.c exercises/39/03-test-parse/check.c
./test-parse
```

Output:

    All 25 checks passed.

- **One test function per kind of case.** The name says what is
  tested, and a failure's line number lands in the right group.
- **`parse_int(...) && n == 42`** checks both answers in one
  condition: it returned `true`, and the value is right. `&&` reads `n`
  only when the call worked.
- **The boundaries are on both sides.** `INT_MAX` must work, and one
  more must not; the same for `INT_MIN`. The text of those numbers
  assumes a 4-byte `int`, as on every system this book uses, and the
  comment at the top says so.
- **`"12\n"`** is a test of a decision: the caller must remove the
  newline. If someone later changes `parse_int` to accept it, this
  check reports that the promise changed.
- **`test_failure_leaves_out_alone`** checks the part of the promise
  that is easy to forget: after `false`, `*out` has its old value.

To see that the tests can catch something, delete the check
`if (*end != '\0')` from `parse.c` and run them again:

```bash
./test-parse
```

Output:

    exercises/39/03-test-parse/test_parse.c:24: check failed: !parse_int("8 ", &n)
    exercises/39/03-test-parse/test_parse.c:33: check failed: !parse_int("12abc", &n)
    exercises/39/03-test-parse/test_parse.c:34: check failed: !parse_int("4.5", &n)
    exercises/39/03-test-parse/test_parse.c:35: check failed: !parse_int("0x1F", &n)
    exercises/39/03-test-parse/test_parse.c:36: check failed: !parse_int("1 2", &n)
    exercises/39/03-test-parse/test_parse.c:37: check failed: !parse_int("12\n", &n)
    6 of 25 checks failed.

Six failures, every one a text with something after the number. Put
the check back before going on.

::: try-this
Remove a different check from `parse_int` in
`exercises/39/03-test-parse/parse.c`: `value < INT_MIN || value > INT_MAX`,
leaving `errno == ERANGE`. Which checks fail? Why does the check with
`99999999999999999999` still pass?
:::

## Testing the stack module

`exercises/39/04-test-stack/` has the stack module of Chapter 35,
unchanged, and its tests rewritten with `CHECK`. This is
`test_stack.c`:

```c
// Chapter 39 example: the stack tests of Chapter 35, written with CHECK.
// A failed check no longer stops the program, so one run shows every
// failure, and the calls inside CHECK run in every build.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-stack exercises/39/04-test-stack/test_stack.c exercises/39/04-test-stack/stack.c exercises/39/04-test-stack/check.c
// Run:     ./test-stack

#include <stdbool.h>
#include <stddef.h>

#include "check.h"
#include "stack.h"

static void test_new_stack_is_empty(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {                    // nothing else can be tested
        return;
    }
    CHECK(stack_count(s) == 0);

    int value = 99;
    CHECK(!stack_pop(s, &value));
    CHECK(!stack_peek(s, &value));
    CHECK(value == 99);                 // a failed pop leaves value alone
    stack_free(s);
}

static void test_one_value(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {
        return;
    }
    int value = 0;
    CHECK(stack_push(s, 7));
    CHECK(stack_count(s) == 1);
    CHECK(stack_pop(s, &value) && value == 7);
    CHECK(stack_count(s) == 0);
    CHECK(!stack_pop(s, &value));       // empty again
    stack_free(s);
}

static void test_last_in_first_out(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {
        return;
    }
    CHECK(stack_push(s, 10));
    CHECK(stack_push(s, 20));
    CHECK(stack_push(s, 30));

    int value = 0;
    CHECK(stack_peek(s, &value) && value == 30);
    CHECK(stack_count(s) == 3);         // peek does not take it off
    CHECK(stack_pop(s, &value) && value == 30);
    CHECK(stack_pop(s, &value) && value == 20);
    CHECK(stack_pop(s, &value) && value == 10);
    CHECK(!stack_pop(s, &value));
    stack_free(s);
}

static void test_many_values(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {
        return;
    }
    // 1000 values: the block grows from 4 to 1024, eight times.
    bool all_pushed = true;
    for (int i = 0; i < 1000; i++) {
        if (!stack_push(s, i)) {
            all_pushed = false;
        }
    }
    CHECK(all_pushed);
    CHECK(stack_count(s) == 1000);

    bool all_in_order = true;
    int value = 0;
    for (int i = 999; i >= 0; i--) {
        if (!stack_pop(s, &value) || value != i) {
            all_in_order = false;
        }
    }
    CHECK(all_in_order);
    CHECK(stack_count(s) == 0);
    stack_free(s);
}

static void test_free_null(void) {
    stack_free(NULL);                   // must not crash
}

int main(void) {
    test_new_stack_is_empty();
    test_one_value();
    test_last_in_first_out();
    test_many_values();
    test_free_null();
    return check_summary();
}
```

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-stack exercises/39/04-test-stack/test_stack.c exercises/39/04-test-stack/stack.c exercises/39/04-test-stack/check.c
./test-stack
```

Output:

    All 26 checks passed.

- **Each test makes its own stack and frees it.** Tests that share
  state depend on their order, and a failure in one shows up in
  another.
- **`CHECK(s != NULL)` and then `return`.** A check does not stop the
  program, so a test that cannot go on has to stop itself; the next
  line would use a `NULL` pointer.
- **Calls inside `CHECK` are fine.** `CHECK(stack_push(s, 10))` always
  calls `stack_push`, unlike the same call inside `assert`.
- **Loops collect one `bool`.** Checking each of 1000 pops with its own
  `CHECK` would print 1000 lines when something breaks. `all_in_order`
  turns them into one check.
- **One value, three values, 1000 values.** One is an edge case on its
  own: the stack goes from empty to one and back. 1000 pushes make the
  block grow from 4 to 1024, so `grow` runs eight times.

## Testing the error paths

Code that handles failures runs less often than the rest, so it is
where bugs stay hidden longest. Every way a function can fail is a
case of its own, with two questions: does it report the failure, and
is everything still right afterwards? The tests above have both kinds:

- **The failure is reported**: `CHECK(!stack_pop(s, &value))` on an
  empty stack, `CHECK(!parse_int("abc", &n))`.
- **Nothing changed**: `value` is still 99 after the failed pop, `n`
  still 123 after the failed parse, and the count is still 0. Chapter
  35's modules promise to change nothing on failure; this is how that
  promise is checked.

Some failures are hard to cause on purpose. `malloc` returns `NULL`
only when memory runs out, and a test cannot easily arrange that. Those
paths are checked by reading the code (every `malloc` has an `if`, the
`if` frees what was made before it) and kept short, so that there is
little to get wrong. The failures that come from input, the most common
kind, are the easy ones: give the function bad input, and check what it
says.

## Run tests under AddressSanitizer

Every test command in this chapter has `-g -fsanitize=address`. The
checks see only what the code returns; AddressSanitizer sees what it
does with memory. Some bugs give correct answers and still read past
an array, use freed memory, or leak.

Remove the line `free(s->values);` from `stack_free` in `stack.c` and
run the tests again:

```bash
./test-stack
```

Output:

    All 26 checks passed.

    =================================================================
    ==305523==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 4096 byte(s) in 1 object(s) allocated from:
        #0 0x74cb3952a6cf in realloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:81
        #1 0x58d28aa08184 in grow exercises/39/04-test-stack/stack.c:40
        #2 0x58d28aa08278 in stack_push exercises/39/04-test-stack/stack.c:51
        #3 0x58d28aa07d96 in test_many_values exercises/39/04-test-stack/test_stack.c:72
        #4 0x58d28aa07fb3 in main exercises/39/04-test-stack/test_stack.c:99
        ...
    SUMMARY: AddressSanitizer: 4128 byte(s) leaked in 3 allocation(s).

```bash
echo $?
```

Output:

    1

Every check passed: the stack gives the right values. The leak report
says otherwise, and the exit status is 1 (Chapter 30), so the run
counts as failed even though the summary line looks good. 4096 bytes
is the block of 1024 `int`s from `test_many_values`; the other two
leaks are the smaller blocks of the other tests.

That is why the rule is: **every test run is under AddressSanitizer**,
and a run passes only with all checks passed, no report, and exit
status 0. Put the line back.

## Testing a program from the outside

Some things only the whole program does: reading `stdin`, the exact
output, the messages and the exit status. To test those, run the
program with an input file and compare what it prints with a file that
holds the expected output. `exercises/39/05-sum/` has a small program,
`sum`, that adds one whole number per line:

```c
// Chapter 39 example: sum, the program that run-tests.sh tests from the
// outside. It reads one whole number per line from stdin, skips empty
// lines, and prints the sum. A line that is not a whole number stops it
// with a message on stderr and exit status 1.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sum exercises/39/05-sum/main.c exercises/39/05-sum/parse.c
// Run:     ./sum < exercises/39/05-sum/tests/simple-input.txt

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parse.h"

int main(void) {
    char line[50] = "";
    int line_number = 0;
    long long sum = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line_number++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        int number = 0;
        if (!parse_int(line, &number)) {
            fprintf(stderr, "sum: line %d: not a whole number: [%s]\n", line_number, line);
            return EXIT_FAILURE;
        }
        sum += number;
    }

    printf("%lld\n", sum);
    return EXIT_SUCCESS;
}
```

```bash
gcc -std=c17 -Wall -Wextra -pedantic -o sum exercises/39/05-sum/main.c exercises/39/05-sum/parse.c
printf '5\n7\n' | ./sum
```

Output:

    12

The folder `tests/` holds pairs of files: `NAME-input.txt` is fed to
the program, and `NAME-expected.txt` is what it must print. The last
line of each expected file is the exit status:

```bash
cat exercises/39/05-sum/tests/bad-line-input.txt
```

Output:

    5
    7
    seven
    9

```bash
cat exercises/39/05-sum/tests/bad-line-expected.txt
```

Output:

    sum: line 3: not a whole number: [seven]
    exit status 1

The cases follow the list from before: `simple`, `empty` (an empty
file, sum 0), `blank-lines`, `bad-line`, `large` (two times `INT_MAX`,
which only fits because `sum` is a `long long`), and `crlf` (a file
with Windows line ends).

A short bash script runs them all. This is
`exercises/39/05-sum/run-tests.sh`:

```bash
#!/bin/bash
# Chapter 39 example: end-to-end tests for ./sum. For every
# tests/NAME-input.txt it runs ./sum with that file as input, and
# compares everything the program printed, plus its exit status, with
# tests/NAME-expected.txt.
# Run from ~/c-work, after compiling ./sum:
#   bash exercises/39/05-sum/run-tests.sh

tests="$(dirname "$0")/tests"
failed=0

for input in "$tests"/*-input.txt; do
    name=$(basename "$input" -input.txt)
    { ./sum < "$input" 2>&1; echo "exit status $?"; } > actual.txt
    if diff "$tests/$name-expected.txt" actual.txt; then
        echo "pass: $name"
    else
        echo "FAIL: $name"
        failed=$((failed + 1))
    fi
done
rm -f actual.txt

if [ "$failed" -gt 0 ]; then
    echo "$failed test(s) failed."
    exit 1
fi
echo "All tests passed."
```

```bash
bash exercises/39/05-sum/run-tests.sh
```

Output:

    pass: bad-line
    pass: blank-lines
    pass: crlf
    pass: empty
    pass: large
    pass: simple
    All tests passed.

Bash is a language of its own; these are the parts the script uses:

- **`$(dirname "$0")`**: `$0` is the path the script was started with,
  and `dirname` removes the file name from it, so `tests` is the
  `tests/` folder next to the script, wherever you run it from.
- **`for input in "$tests"/*-input.txt; do ... done`** runs the body
  once for each matching file, in alphabetical order.
- **`basename "$input" -input.txt`** removes the folder and the ending:
  `.../tests/bad-line-input.txt` becomes `bad-line`.
- **`{ ./sum < "$input" 2>&1; echo "exit status $?"; } > actual.txt`**
  runs `sum` with the file as its input. `2>&1` sends `stderr` where
  `stdout` goes, so the messages are compared too. Then `echo` adds the
  exit status. The braces group both commands, so that both outputs go
  into `actual.txt`.
- **`diff expected actual.txt`** prints nothing and succeeds when the
  two files are equal. Otherwise it prints the lines that differ, and
  fails, and the `if` takes the `else` branch.
- **`failed=$((failed + 1))`** is arithmetic in bash. At the end, the
  script itself exits with 1 when a test failed, so it can be used in
  `&&` chains and by `make`.

`.sh` is the usual ending for a shell script. `bash file.sh` runs it;
Chapter 40 shows how to run it from a `Makefile`.

### When a test fails

Make `sum` an `int` in `main.c` (and print it with `%d`), compile, and
run the tests:

```bash
bash exercises/39/05-sum/run-tests.sh
```

Output:

    pass: bad-line
    pass: blank-lines
    pass: crlf
    pass: empty
    1c1
    < 4294967294
    ---
    > -2
    FAIL: large
    pass: simple
    1 test(s) failed.

`diff` reads as an instruction to turn the first file into the second:
`1c1` means "line 1 changed into line 1". Lines with `<` are from the
expected file, lines with `>` from the actual output. The program
printed -2, the sum of two `INT_MAX`s after it overflowed an `int`.

::: note
Write each expected file by hand, from what the program **should**
print. Copying the program's current output into the expected file
only records what it does now, bugs included.
:::

One more detail: when `stdout` goes to a file, it waits in a buffer
until the program ends (Chapter 36), while `stderr` is written at once.
A program that prints both results and error messages produces them in
a different order in `actual.txt` than in the terminal: all error
lines first. `sum` stops at the first error and prints nothing else,
so it does not matter here; Homework Problem 4 meets it.

## Writing the test first

So far the tests were written for code that already existed. It also
works the other way round: write the tests first, from a list of
cases, and then the function. Writing the cases first makes you decide
what the function should do in every situation before you are busy
with how.

The function: `count_words`, which counts words separated by one or
more spaces. The cases, before any code:

| Text | Words | Why |
|---|---|---|
| `""` | 0 | empty |
| `"hello"` | 1 | one word |
| `"hello world"` | 2 | the normal case |
| `"a b c d"` | 4 | words of one letter |
| `"   "` | 0 | only spaces |
| `"  hello"` | 1 | spaces before |
| `"hello  "` | 1 | spaces after |
| `"one   two"` | 2 | several spaces between |

Each line becomes a `CHECK`. The first version of the function is the
obvious one: count the spaces, plus one.

```c
size_t count_words(const char *text) {
    size_t count = 1;
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            count++;
        }
    }
    return count;
}
```

```bash
./test-first
```

Output:

    exercises/39/06-test-first.c:38: check failed: count_words("") == 0
    exercises/39/06-test-first.c:42: check failed: count_words("   ") == 0
    exercises/39/06-test-first.c:43: check failed: count_words("  hello") == 1
    exercises/39/06-test-first.c:44: check failed: count_words("hello  ") == 1
    exercises/39/06-test-first.c:45: check failed: count_words("one   two") == 2
    5 of 8 checks failed.

It passes the three normal cases, which are the ones that a quick try
by hand would use, and fails every edge case. Counting spaces is the
wrong idea: a word starts where a non-space follows a space, or at the
start. The second version keeps track of whether it is inside a word,
and counts the moments it enters one. This is the function in
`exercises/39/06-test-first.c`:

```c
size_t count_words(const char *text) {
    size_t count = 0;
    bool in_word = false;
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            in_word = false;
        } else if (!in_word) {
            in_word = true;
            count++;
        }
    }
    return count;
}
```

```bash
./test-first
```

Output:

    All 8 checks passed.

(The line numbers in the first run belong to the first version of the
file.) The tests stayed the same while the function changed; they are
what says the second version is done.

## Code that is easy to test

Some code is easy to test, and some hardly at all. The difference is
in how it is split:

- **A function that returns its result** can be checked with one
  `CHECK`. A function that prints its result can only be tested from
  the outside, by comparing output.
- **Keep reading and deciding apart.** `parse_int` takes a string, not
  a `FILE *`, so a test can give it any text without a file. `sum`
  does the reading in `main`, and the deciding in `parse_int`.
- **Modules with a header** can be tested without the program: the
  test file replaces `main.c`.
- **Functions that report failure** (Chapter 38) can be tested for
  failure: `CHECK(!stack_pop(s, &value))`. A function that prints a
  message and calls `exit` cannot.

When a function is hard to test, that is often a sign that it does two
jobs, and splitting it makes both the code and the tests simpler.

## Homework

Homework files are in `exercises/39/homework/`. Each starter compiles
and runs. Compile every test program with `-g -fsanitize=address`, as
in the Compile lines.

::: homework
### Problem 1 — Test clamp

Open `exercises/39/homework/01-test-clamp.c`. `clamp` is finished and
`test_clamp` has one check. Add checks for a value below and above the
range, both edges, a range where `low` and `high` are the same, and a
negative range. Then break `clamp` on purpose and see which checks
catch it:

    All 7 checks passed.

### Problem 2 — Find the bug with tests

Folder: `exercises/39/homework/02-trim/`. `text_trim` removes spaces at
both ends of a string, in place. It passes the one test in
`test_text.c` and still has a bug. Add a check for each edge case
(empty, only spaces, no spaces, one character, spaces inside), run
under AddressSanitizer, and fix `text.c` until every check passes and
the run is clean.

### Problem 3 — Test the list

Folder: `exercises/39/homework/03-test-list/`. The `int_list` of
Chapter 32 is a module now, with a new `list_get`. Write
`test_int_list.c`: a new list is empty, one value, 100 values, a bad
index leaves the value alone, and a freed list can be used again. Then
break the module on purpose and see which checks catch it.

### Problem 4 — End-to-end tests for grades

Folder: `exercises/39/homework/04-grades-tests/`. `grades.c` is the
solution of Homework 38, Problem 4, and `run-tests.sh` runs it on
every case in `tests/`. There is one case. Add cases for empty input,
every grade boundary, bad lines, and good and bad lines mixed, with
the expected files written by hand from the rules:

```bash
bash exercises/39/homework/04-grades-tests/run-tests.sh
```

Output:

    pass: bad-lines
    pass: basic
    pass: boundaries
    pass: empty
    pass: mixed
    All tests passed.

### Challenge — Test first

Open `exercises/39/homework/05-parse-time.c`. `parse_time` turns a time
written `HH:MM` into minutes since midnight. The starter has a first
version that only checks the length. Write the tests first, for times
that must work and texts that must not, run them against the first
version, then finish `parse_time` until they all pass.
:::

Stuck or finished? Open the
[homework solutions page](39-testing-solutions.html).
