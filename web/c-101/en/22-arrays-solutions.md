# 22. Arrays — Homework solutions

The `.c` solution files are in `exercises/22/homework/solutions/`.

## Problem 1 — Daily steps

**Problem.** Print the steps of each day, the total and the average.

**How to think about it.** One loop over the array does two jobs: print
`steps[i]` and add it to the total. The count comes from
`sizeof(steps) / sizeof(steps[0])`, so the loop does not repeat the 7
from the declaration. Day numbers start at 1, indexes at 0, so the day
printed is `i + 1`. The average needs the `(double)` cast from Chapter
20.

**Worked solution.**

```c
// Homework 22, problem 1 -- solution.
//
// The count comes from sizeof, so the loop still fits if days are added
// to the list. The day number is the index plus 1.

#include <stdio.h>

int main(void) {
    int steps[7] = {4200, 8100, 6500, 10300, 3900, 12000, 7600};
    size_t count = sizeof(steps) / sizeof(steps[0]);
    int total = 0;

    for (size_t i = 0; i < count; i++) {
        printf("Day %zu: %d\n", i + 1, steps[i]);
        total += steps[i];
    }

    printf("Total: %d\n", total);
    printf("Average: %.1f\n", (double) total / count);
    return 0;
}
```

Output:

    Day 1: 4200
    Day 2: 8100
    Day 3: 6500
    Day 4: 10300
    Day 5: 3900
    Day 6: 12000
    Day 7: 7600
    Total: 52600
    Average: 7514.3

**Common mistakes.**

- Printing `i` instead of `i + 1`. The week then runs from day 0 to day
  6.
- Leaving out the cast: `total / count` divides two whole numbers. As
  `count` is a `size_t`, the result is a `size_t` too, and printing it
  with `%.1f` makes GCC warn that `%f` expects a `double`.
- Writing `i <= count`. The last round reads `steps[7]`, past the end of
  the array.

## Problem 2 — Reverse order

**Problem.** Read five numbers into an array and print them backwards.

**How to think about it.** Printing backwards is only possible because
all five numbers are kept. The first loop fills `numbers[0]` to
`numbers[4]`. The second loop goes from the end to the start. The
counter is a `size_t`, which cannot go below 0, so the loop uses the
shape from Chapter 18: start at `count`, run while `i > 0`, and read
`numbers[i - 1]`.

**Worked solution.**

```c
// Homework 22, problem 2 -- solution.
//
// The first loop fills the array from index 0 up. The second loop
// counts down with a size_t, so it stops before 0 and reads i - 1.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int numbers[5] = {0};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);
    char line[50] = "";

    for (size_t i = 0; i < count; i++) {
        printf("Number %zu: ", i + 1);
        fgets(line, sizeof line, stdin);
        numbers[i] = atoi(line);
    }

    printf("Reversed:");
    for (size_t i = count; i > 0; i--) {
        printf(" %d", numbers[i - 1]);
    }
    printf("\n");
    return 0;
}
```

    Number 1: 3
    Number 2: 8
    Number 3: 1
    Number 4: 9
    Number 5: 4
    Reversed: 4 9 1 8 3

The space is printed before each number, so the line has no space at the
end.

**Common mistakes.**

- Counting down with `for (size_t i = count - 1; i >= 0; i--)`. GCC warns
  that `i >= 0` is always true for an unsigned value, and the loop reads
  far outside the array when `i` wraps around (Chapter 18).
- Starting at `i = count` and reading `numbers[i]`. The first round reads
  `numbers[5]`, one past the end.
- Using one `int` variable for the input, without an array. Then only the
  last number is left when it is time to print.

## Problem 3 — Count above a limit

**Problem.** Write `count_above` and use it on two arrays of different
lengths.

**How to think about it.** Inside the function this is the count pattern
of Chapter 20 over `values[0]` to `values[count - 1]`. The function only
reads the elements, so the parameter is `const int values[]`. The counts
are worked out in `main`, where `sizeof` still sees the arrays, and
passed in.

**Worked solution.**

```c
// Homework 22, problem 3 -- solution.
//
// The function cannot find out how long the array is, so the caller
// passes the count. The same function then works for both arrays.

#include <stdio.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("\n");
}

size_t count_above(const int values[], size_t count, int limit) {
    size_t above = 0;
    for (size_t i = 0; i < count; i++) {
        if (values[i] > limit) {
            above++;
        }
    }
    return above;
}

int main(void) {
    int morning[6] = {12, 55, 70, 41, 50, 63};
    int evening[3] = {80, 20, 35};
    size_t morning_count = sizeof(morning) / sizeof(morning[0]);
    size_t evening_count = sizeof(evening) / sizeof(evening[0]);

    print_values(morning, morning_count);
    print_values(evening, evening_count);

    printf("Morning: %zu above 50\n", count_above(morning, morning_count, 50));
    printf("Evening: %zu above 50\n", count_above(evening, evening_count, 50));
    return 0;
}
```

    12, 55, 70, 41, 50, 63
    80, 20, 35
    Morning: 3 above 50
    Evening: 1 above 50

`50` in the morning list is not above 50, so the count is 3: 55, 70 and
63.

**Common mistakes.**

- Using `sizeof(values) / sizeof(values[0])` inside the function. GCC
  warns with `-Wsizeof-array-argument`, and the result is 2 for both
  arrays: the size of a pointer (8) divided by the size of an `int` (4).
- Testing `>=` instead of `>`. The morning count becomes 4.
- Passing the wrong count, such as 6 for `evening`. The function then
  reads three elements past the end of `evening`. The compiler cannot
  check that the count matches the array; keeping the count next to the
  `sizeof` line makes it hard to get wrong.

## Problem 4 — Capitalise words

**Problem.** Change a line in place so that each word starts with a
capital letter and the rest is lower case.

**How to think about it.** The test for the start of a word is the one
from the initials problem in Chapter 20: `i == 0 || text[i - 1] == ' '`.
Every character gets one of two treatments, so one `if` / `else`
decides between `toupper` and `tolower`. The function changes the
caller's array, so the parameter is `char text[]`, without `const`. It
needs no count: the loop stops at the `'\0'`.

**Worked solution.**

```c
// Homework 22, problem 4 -- solution.
//
// text is not const: the function changes the caller's characters.
// No count is passed, because the loop stops at the '\0'.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

void capitalise(char text[]) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (i == 0 || text[i - 1] == ' ') {
            text[i] = toupper(text[i]);
        } else {
            text[i] = tolower(text[i]);
        }
    }
}

int main(void) {
    char line[50] = "";

    printf("Name: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    capitalise(line);
    puts(line);
    return 0;
}
```

    Name: keIKo ana TANAKA
    Keiko Ana Tanaka

`toupper` and `tolower` leave characters that are not letters unchanged,
so spaces and digits pass through.

**Common mistakes.**

- Only making the first letters upper case, without the `else`. The rest
  of each word keeps its case: `KeIKo Ana TANAKA`.
- Declaring the parameter as `const char text[]`. The assignments to
  `text[i]` then stop the compile with `assignment of read-only
  location`.
- Building the result in a new local array and printing it inside the
  function. That works, but the caller's `line` is unchanged; the task
  is to change it.

## Challenge — Letter counts

**Problem.** Count each letter of a line, ignoring case, and print the
letters that appear.

**How to think about it.** Twenty-six separate counters would be
twenty-six variables. An `int counts[26] = {0}` holds them all, and the
letter itself chooses the counter: for a lower-case letter `c`, the
index is `c - 'a'`. That works because the codes of `'a'` to `'z'` are
97 to 122, one after the other (Chapter 13), so `'a' - 'a'` is 0 and
`'z' - 'a'` is 25.

1. Loop over the line. For each letter, turn it into lower case and add
   1 to its counter. Skip everything that is not a letter.
2. Loop over the 26 counters. For each one above 0, the letter is
   `'a' + i`, the same calculation backwards.

**Worked solution.**

```c
// Homework 22, challenge -- solution.
//
// counts[0] is for 'a', counts[1] for 'b', and so on: a lower-case
// letter c belongs at index c - 'a'. The letters a to z have codes that
// follow each other, so the index is 0 to 25.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int counts[26] = {0};

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (isalpha(line[i])) {
            char c = tolower(line[i]);
            counts[c - 'a']++;
        }
    }

    for (int i = 0; i < 26; i++) {
        if (counts[i] > 0) {
            printf("%c: %d\n", 'a' + i, counts[i]);
        }
    }
    return 0;
}
```

    Text: Keiko Tanaka
    a: 3
    e: 1
    i: 1
    k: 3
    n: 1
    o: 1
    t: 1

The `K` of `Keiko` and the `k`s in it count together, because every
letter goes through `tolower` first. The second loop uses an `int`
counter, so `'a' + i` is an `int` and can be printed with `%c`.

**Common mistakes.**

- Leaving out `tolower`. For `'K'`, `c - 'a'` is 75 - 97 = -22, an index
  before the start of the array. GCC does not warn, and the program
  writes to memory it does not own.
- Leaving out the `isalpha` test. A space gives `' ' - 'a'`, which is
  -65, the same problem.
- Declaring `int counts[26];` without `= {0}`. The counters start with
  garbage, and the output shows large random numbers.

## Done?

You can now keep many values of one type in an array, loop over them,
copy them, and pass them to functions together with their count. The
next chapter, **Working with arrays**, uses that to search, sort,
insert and remove, and adds arrays with two dimensions and arrays of
strings.
