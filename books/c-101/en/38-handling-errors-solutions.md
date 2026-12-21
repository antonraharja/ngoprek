# 38. Handling errors — Homework solutions

The `.c` solution files are in `exercises/38/homework/solutions/`. The
runs below are real; `$ echo $?` shows the exit status where it
matters.

## Problem 1 — Read in range, checked

**Problem.** Make `read_in_range` accept a line only when all of it is
one whole number in the range.

**How to think about it.** Two changes, and the second one is easy to
miss:

- `sscanf(line, "%d", &number) == 1` becomes
  `parse_int(line, &number)`. The range check stays behind `&&`, so it
  only looks at `number` when `parse_int` stored a number there.
- `parse_int` wants the whole text to be the number, and `fgets` keeps
  the `'\n'` at the end of the line. Without
  `line[strcspn(line, "\n")] = '\0';` every line fails, even `4`.

Leading spaces are fine (` 31` works), because `parse_int` allows them;
`4.5` and `7abc` fail, because something follows the number.

**Worked solution.** The changed function:

```c
bool read_in_range(const char *prompt, int low, int high, int *result) {
    char line[50] = "";
    int number = 0;

    printf("%s", prompt);
    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return false;
        }
        line[strcspn(line, "\n")] = '\0';
        if (parse_int(line, &number) && number >= low && number <= high) {
            *result = number;
            return true;
        }
        printf("Enter a whole number from %d to %d: ", low, high);
    }
}
```

    Month (1 to 12): 7abc
    Enter a whole number from 1 to 12: 4.5
    Enter a whole number from 1 to 12: 13
    Enter a whole number from 1 to 12: 4
    Day (1 to 31):  31
    Month 4, day 31

**Common mistakes.**

- Forgetting to remove the newline. The program then refuses every
  answer, and the loop asks forever until Ctrl+D.
- Checking the range before `parse_int`, or with `||`. `number` holds
  the last good value (or 0), and a bad line can pass the range check
  with it.
- Removing the `NULL` check on `fgets`. At the end of the input,
  `line` keeps its old content and the loop never ends (Chapter 18).

## Problem 2 — Check every call

**Problem.** Add the missing checks to a program that numbers the lines
of a file.

**How to think about it.** First list the calls that can fail, from the
table in the chapter: two `fopen`, `fgets` (end or error: `ferror`),
`fprintf` into the output, `fclose` of the output. `fclose` of the
input file cannot lose data, so it needs no check.

Then the cleanup. There are two files, and a failure after the first
`fopen` must close it. That is the situation of
`exercises/38/06-cleanup.c`, so the work moves into a function with
`goto cleanup`. `main` keeps only the argument check and the exit
status.

The starter crashes when the input file is missing, because `fgets`
reads from a `NULL` stream:

```bash
./number-lines missing.txt numbered.txt
```

Output:

    Segmentation fault (core dumped)

**Worked solution.**

```c
// Homework 38, problem 2 -- solution.
//
// The work moves into a function with one exit path, as in
// exercises/38/06-cleanup.c: both FILE pointers start as NULL, every
// failure jumps to cleanup, and cleanup closes only what was opened.
// The output file is closed with a check, because fclose writes what
// is still in the buffer; with /dev/full that is where the error shows.

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Copies from into to with a line number in front of each line.
// Returns false after printing a message to stderr when a step fails.
bool number_lines(const char *from, const char *to) {
    bool ok = false;
    FILE *in = NULL;
    FILE *out = NULL;
    char line[100] = "";
    int number = 0;

    in = fopen(from, "r");
    if (in == NULL) {
        fprintf(stderr, "number-lines: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    out = fopen(to, "w");
    if (out == NULL) {
        fprintf(stderr, "number-lines: %s: %s\n", to, strerror(errno));
        goto cleanup;
    }

    while (fgets(line, sizeof line, in) != NULL) {
        number++;
        if (fprintf(out, "%3d  %s", number, line) < 0) {
            fprintf(stderr, "number-lines: %s: %s\n", to, strerror(errno));
            goto cleanup;
        }
    }
    if (ferror(in)) {
        fprintf(stderr, "number-lines: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    ok = true;

cleanup:
    if (out != NULL && fclose(out) == EOF) {
        fprintf(stderr, "number-lines: %s: %s\n", to, strerror(errno));
        ok = false;
    }
    if (in != NULL) {
        fclose(in);
    }
    return ok;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s FROM TO\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (!number_lines(argv[1], argv[2])) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
```

```bash
./number-lines exercises/38/homework/scores.txt numbered.txt
echo $?
```

Output:

    0

```bash
head -3 numbered.txt
```

Output:

      1  78
      2  92
      3  

```bash
./number-lines missing.txt numbered.txt
```

Output:

    number-lines: missing.txt: No such file or directory

```bash
./number-lines exercises/38/homework/scores.txt no-dir/numbered.txt
```

Output:

    number-lines: no-dir/numbered.txt: No such file or directory

```bash
./number-lines exercises/38/homework/scores.txt /dev/full
```

Output:

    number-lines: /dev/full: No space left on device

```bash
echo $?
```

Output:

    1

Line 3 of `scores.txt` is empty, so line 3 of the output is only the
number.

**Common mistakes.**

- Checking `fopen` but returning without closing the file that is
  already open. Each early `return` after the first `fopen` needs an
  `fclose(in)`; with `goto cleanup` that is in one place.
- Not checking `fclose(out)`. The `/dev/full` run then ends with status
  0 and no message, and `numbered.txt` would be incomplete on a full
  disk.
- Printing the error with `perror("number-lines")`. It gives
  `number-lines: No space left on device`, which does not say which
  file. `fprintf` with `strerror(errno)` can add the file name.
- Using `fclose(out)` in the cleanup without checking `out != NULL`.
  `fclose(NULL)` is not allowed, unlike `free(NULL)`.

## Problem 3 — Score statistics

**Problem.** Read numbers from a file into a list, report the first bad
line with its number, print the sorted numbers and their average.

**How to think about it.** Plan the resources first: an open file and
the list's memory. Both start empty (`in = NULL`, `list_init`), and
`cleanup` frees both. `list_free` on an empty list frees `NULL`, which
is fine, so the cleanup needs no check for the list.

Then the loop:

1. Count the line, including empty ones, so that the number matches
   the line number an editor shows.
2. Remove `"\r\n"` (Chapter 36); skip an empty line.
3. `parse_int`; on failure, print `FILE:LINE:` and the text in
   brackets, and jump to `cleanup`. Brackets show the text exactly,
   including spaces.
4. `list_append`; on failure, jump to `cleanup` too.

After the loop, `ferror` tells whether `fgets` stopped at the end of
the file or on an error. A file without numbers is not an error: it
prints a message and avoids dividing by zero. The sum is a `long long`,
so that many large scores cannot overflow it.

**Worked solution.** The new function:

```c
// Prints the sorted scores in the file at path and their average.
// Returns false after printing a message to stderr when a step fails.
bool print_stats(const char *path) {
    bool ok = false;
    FILE *in = NULL;
    struct int_list scores;
    list_init(&scores);
    char line[100] = "";
    int line_number = 0;
    int score = 0;

    in = fopen(path, "r");
    if (in == NULL) {
        fprintf(stderr, "score-stats: %s: %s\n", path, strerror(errno));
        goto cleanup;
    }

    while (fgets(line, sizeof line, in) != NULL) {
        line_number++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (!parse_int(line, &score)) {
            fprintf(stderr, "score-stats: %s:%d: not a whole number: [%s]\n",
                    path, line_number, line);
            goto cleanup;
        }
        if (!list_append(&scores, score)) {
            fprintf(stderr, "score-stats: not enough memory\n");
            goto cleanup;
        }
    }
    if (ferror(in)) {
        fprintf(stderr, "score-stats: %s: %s\n", path, strerror(errno));
        goto cleanup;
    }

    if (scores.count == 0) {
        printf("No scores in %s.\n", path);
    } else {
        qsort(scores.data, scores.count, sizeof scores.data[0], compare_ints);
        long long sum = 0;
        printf("%zu scores:", scores.count);
        for (size_t i = 0; i < scores.count; i++) {
            printf(" %d", scores.data[i]);
            sum += scores.data[i];
        }
        printf("\n");
        printf("Average: %.2f\n", (double) sum / scores.count);
    }
    ok = true;

cleanup:
    list_free(&scores);
    if (in != NULL) {
        fclose(in);
    }
    return ok;
}
```

```bash
./score-stats exercises/38/homework/scores.txt
```

Output:

    5 scores: 65 71 78 88 92
    Average: 78.80

```bash
./score-stats exercises/38/homework/bad-scores.txt
```

Output:

    score-stats: exercises/38/homework/bad-scores.txt:4: not a whole number: [8O]

```bash
echo $?
```

Output:

    1

```bash
./score-stats missing.txt
```

Output:

    score-stats: missing.txt: No such file or directory

```bash
./score-stats empty.txt
```

Output:

    No scores in empty.txt.

`scores.txt` has an empty line and a line ` 71` with a space in front;
both are handled. In `bad-scores.txt` the fourth line is `8O`, with the
letter O, a typo that `atoi` would have read as 8.

**Common mistakes.**

- Declaring `struct int_list scores;` after the first `goto`. The jump
  then skips its `list_init`, and `cleanup` frees whatever garbage the
  struct holds. Declare and initialise everything before the first
  `goto`.
- Printing the scores before the whole file was read. A bad line 4
  then comes after three printed scores, and the output looks like a
  result.
- Counting only non-empty lines. The message then points at the wrong
  line of the file.

## Problem 4 — Assert or check?

**Problem.** Find out what the `assert`s do, with and without
`NDEBUG`, and change the one that should be a check.

**How to think about it.** Run the starter first:

```bash
printf '95\n71\nabc\n150\n58\n' | ./grades
```

Output:

    95 A
    71 C
    grades: exercises/38/homework/04-grades.c:82: main: Assertion `parse_int(line, &score)' failed.
    Aborted (core dumped)

One typo in the input, and the program stops with a message about its
own source code. Now with `-DNDEBUG`:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -DNDEBUG -o grades exercises/38/homework/04-grades.c
printf '95\n71\nabc\n150\n58\n' | ./grades
```

Output:

    0 F
    0 F
    0 F
    0 F
    0 F

Every line gives `0 F`. With `NDEBUG`, the whole `assert(...)` is
removed, and with it the call to `parse_int`. `score` keeps its 0. The
assert in `letter_grade` is gone too, which does not matter here.

Now sort the two by the question "could this happen without a bug?":

- **A line that is not a score**: yes, any user can type `abc`. That
  is an error to handle: an `if`, a message, and go on.
- **`letter_grade` called with 150**: only if `main` forgot to check.
  That is a mistake in the program, and the `assert` stays.

So `main` checks both "is it a number" and "is it from 0 to 100"
before calling `letter_grade`. A `bool all_good` remembers that a line
was bad, for the exit status at the end.

**Worked solution.** The new `main`:

```c
int main(void) {
    char line[50] = "";
    int line_number = 0;
    bool all_good = true;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line_number++;
        line[strcspn(line, "\n")] = '\0';
        int score = 0;
        if (!parse_int(line, &score) || score < 0 || score > 100) {
            fprintf(stderr, "grades: line %d: not a score from 0 to 100: [%s]\n",
                    line_number, line);
            all_good = false;
            continue;
        }
        printf("%d %c\n", score, letter_grade(score));
    }

    if (!all_good) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
```

```bash
printf '95\n71\nabc\n150\n58\n' | ./grades
```

Output:

    95 A
    71 C
    grades: line 3: not a score from 0 to 100: [abc]
    grades: line 4: not a score from 0 to 100: [150]
    58 F

```bash
echo $?
```

Output:

    1

The output is the same with and without `-DNDEBUG`.

**Common mistakes.**

- Keeping the call inside the `assert` and adding an `if` after it.
  The call still disappears with `NDEBUG`.
- Removing the `assert` from `letter_grade` too. It costs nothing, and
  if a later change to `main` forgets the range check, it says so at
  once.
- Stopping at the first bad line with `return EXIT_FAILURE`. That is a
  valid design, but the task asked for the good lines to be graded too.

## Challenge — A calculator that cannot be fooled

**Problem.** A command-line calculator where every possible failure
gets its own message.

**How to think about it.** List the failures in the order the program
meets them, and put each check before the step that needs it:

1. Wrong number of arguments: usage message.
2. `argv[1]` or `argv[3]` not a whole number: `parse_int`.
3. `argv[2]` not one of the four operators. It must be exactly one
   character, so `++` and the empty text fail too.
4. Division by zero: checked before dividing (Chapter 16).
5. A result that does not fit. Checking every operation separately for
   overflow is tricky; computing in `long long` is not. The sum,
   difference or product of two `int`s always fits in a `long long`,
   and then one range check covers everything, even `-2147483648 / -1`,
   whose result 2147483648 is one more than `INT_MAX`.

The `x` is there because the shell replaces a `*` on the command line
with the names of all files in the folder before `calc` sees it.

**Worked solution.**

```c
// Homework 38, challenge -- solution.
//
// Each check comes before the step that needs it: both numbers before
// any arithmetic, the operator before the switch, b before dividing.
// The result is computed in long long, where any sum, difference or
// product of two ints fits, and only then compared with INT_MIN and
// INT_MAX. That also catches INT_MIN / -1, the one division whose
// result does not fit in an int.

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Converts text to an int and stores it in *out. Returns false, and
// leaves *out unchanged, when text is not a whole number in base 10,
// has anything after the number, or does not fit in an int. Spaces
// before the number are allowed (strtol skips them); spaces after it
// are not.
bool parse_int(const char *text, int *out) {
    char *end = NULL;
    errno = 0;
    long value = strtol(text, &end, 10);

    if (end == text) {                  // no digits at all
        return false;
    }
    if (*end != '\0') {                 // something after the number
        return false;
    }
    if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return false;                   // too large for long, or for int
    }
    *out = (int) value;
    return true;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "usage: %s NUMBER OP NUMBER (OP is one of + - x /)\n", argv[0]);
        return EXIT_FAILURE;
    }

    int a = 0;
    if (!parse_int(argv[1], &a)) {
        fprintf(stderr, "calc: not a whole number: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    int b = 0;
    if (!parse_int(argv[3], &b)) {
        fprintf(stderr, "calc: not a whole number: %s\n", argv[3]);
        return EXIT_FAILURE;
    }

    const char *op = argv[2];
    if (strlen(op) != 1) {
        fprintf(stderr, "calc: unknown operator: %s\n", op);
        return EXIT_FAILURE;
    }

    long long result = 0;
    switch (op[0]) {
        case '+':
            result = (long long) a + b;
            break;
        case '-':
            result = (long long) a - b;
            break;
        case 'x':
            result = (long long) a * b;
            break;
        case '/':
            if (b == 0) {
                fprintf(stderr, "calc: division by zero\n");
                return EXIT_FAILURE;
            }
            result = (long long) a / b;
            break;
        default:
            fprintf(stderr, "calc: unknown operator: %s\n", op);
            return EXIT_FAILURE;
    }

    if (result < INT_MIN || result > INT_MAX) {
        fprintf(stderr, "calc: result does not fit in an int\n");
        return EXIT_FAILURE;
    }
    printf("%lld\n", result);
    return EXIT_SUCCESS;
}
```

```bash
./calc 12 + 30
```

Output:

    42

```bash
./calc 6 x 7
```

Output:

    42

```bash
./calc -7 / 2
```

Output:

    -3

```bash
./calc 12x + 1
```

Output:

    calc: not a whole number: 12x

```bash
./calc 12 % 5
```

Output:

    calc: unknown operator: %

```bash
./calc 12 ++ 1
```

Output:

    calc: unknown operator: ++

```bash
./calc 7 / 0
```

Output:

    calc: division by zero

```bash
./calc 2147483647 + 1
```

Output:

    calc: result does not fit in an int

```bash
./calc 100000 x 100000
```

Output:

    calc: result does not fit in an int

```bash
./calc -2147483648 / -1
```

Output:

    calc: result does not fit in an int

```bash
./calc 1 2
```

Output:

    usage: ./calc NUMBER OP NUMBER (OP is one of + - x /)

**Common mistakes.**

- `result = a + b;` without the cast. Both operands are `int`, so the
  addition happens in `int` and overflows before the value reaches the
  `long long`. One operand must be converted first:
  `(long long) a + b`.
- Comparing `a + b > INT_MAX` in `int`. A signed `int` overflow is
  undefined behaviour, so the comparison means nothing.
- Checking `op[0]` without checking the length. `++` would then be
  taken as `+`.

## Done?

You can now report a failure from a function and say which one it
was, check every call that can fail, write error messages that say
what and where, give a program a correct exit status, read numbers
with `strtol` through `parse_int`, clean up with one exit path, and
choose between `assert` and error handling. The next chapter,
[Testing C code](39-testing.html), checks functions like `parse_int`
automatically, with a small test program for each module.
