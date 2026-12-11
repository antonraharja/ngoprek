# 20. Loop patterns — Homework solutions

The `.c` solution files are in `exercises/20/homework/solutions/`.

## Problem 1 — Factorial

**Problem.** Multiply 1 through 20 together and print the result.

**How to think about it.** This is the accumulate pattern with `*=`
instead of `+=`. The start value is `1`, the neutral value for
multiplication. The result has 19 digits, while an `int` stops at
2147483647 (Chapter 11), so the product needs a `long long`, printed with
`%lld`.

**Worked solution.**

```c
// Homework 20, problem 1 -- solution.
//
// Accumulate with *= instead of +=. The product starts at 1, because
// starting at 0 would make every product 0. 20! is far larger than
// the largest int, so the product is a long long.

#include <stdio.h>

int main(void) {
    long long product = 1;

    for (int i = 1; i <= 20; i++) {
        product *= i;
    }

    printf("20! = %lld\n", product);
    return 0;
}
```

Output:

    20! = 2432902008176640000

**Common mistakes.**

- Starting the product at `0`. Every multiplication keeps it at `0`, and
  the program prints `20! = 0`.
- Using an `int`. The product passes the largest `int` at 13!, and the
  result is wrong. On Linux this program printed `20! = -2102132736`.
  GCC does not warn: the overflow happens while the program runs.
- Printing a `long long` with `%d`. GCC warns that `%d` expects an `int`.

## Problem 2 — Count kinds of characters

**Problem.** Count the letters, digits and spaces in a line.

**How to think about it.** Count pattern, three times, in one loop over
the string. Each character is at most one of the three kinds, so one
`if` / `else if` chain is enough. `isalpha` and `isdigit` from
`<ctype.h>` (Chapter 13) do the tests; a space is compared directly.

**Worked solution.**

```c
// Homework 20, problem 2 -- solution.
//
// One loop over the characters, one counter per kind. A character is
// at most one kind, so the tests form one if / else if chain.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int letters = 0;
    int digits = 0;
    int spaces = 0;

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (isalpha(line[i])) {
            letters++;
        } else if (isdigit(line[i])) {
            digits++;
        } else if (line[i] == ' ') {
            spaces++;
        }
    }

    printf("%d letters, %d digits, %d spaces\n", letters, digits, spaces);
    return 0;
}
```

    Text: Room 42, floor 3
    9 letters, 3 digits, 3 spaces

The comma is none of the three kinds, so no counter changes for it.

**Common mistakes.**

- Declaring the counters inside the loop. Each round would start them at
  `0` again, and GCC stops at the `printf` after the loop with
  `'letters' undeclared`.
- Skipping the `strcspn` line. Without it the newline is the last
  character of `line`; here that does not change the counts, but a test
  for "anything else" would count it.

## Problem 3 — Double letter

**Problem.** Find the first character that is followed by the same
character.

**How to think about it.** Search pattern with a flag. Each round
compares `word[i]` with the character after it, `word[i + 1]`. On the
first match, store the position, set the flag and `break`. After the
loop, the flag decides which line to print.

Reading `word[i + 1]` is safe: the loop only runs while `word[i]` is not
`'\0'`, so `i + 1` is at most the position of the `'\0'`, which is still
inside the string. On the last letter, `word[i + 1]` is the `'\0'`, and a
letter never equals it.

**Worked solution.**

```c
// Homework 20, problem 3 -- solution.
//
// Compare each character with the next one. word[i + 1] is safe to
// read: word[i] is not '\0', so word[i + 1] is at most the '\0' at the
// end, and a letter never equals '\0'.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";
    bool found = false;
    size_t position = 0;

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    for (size_t i = 0; word[i] != '\0'; i++) {
        if (word[i] == word[i + 1]) {
            found = true;
            position = i;
            break;
        }
    }

    if (found) {
        printf("Double '%c' at position %zu\n", word[position], position);
    } else {
        puts("No double letter.");
    }
    return 0;
}
```

    Word: bookkeeper
    Double 'o' at position 1

    Word: keiko
    No double letter.

`bookkeeper` has three doubles, `oo`, `kk` and `ee`. The `break` stops at
the first.

**Common mistakes.**

- Forgetting `break`. The loop runs on, and `position` ends at the last
  double, `ee` at position 6.
- Comparing with the previous character, `word[i - 1]`, starting at
  `i = 0`. That reads `word[-1]`, which is outside the array. If you
  compare backwards, start the loop at `i = 1`.
- Printing `position` without checking `found`. For `keiko` it would
  print `Double 'k' at position 0`.

## Problem 4 — Initials

**Problem.** Build a string of the upper-case initials of a full name.

**How to think about it.** Build-text pattern. A `size_t len` counts the
initials so far and is the index of the next one. The test for an
initial has two parts: the character is a letter, and it is the first
character or follows a space. Before adding, check that there is room:
`initials` holds 10 characters, one of which is the `'\0'`.

**Worked solution.**

```c
// Homework 20, problem 4 -- solution.
//
// len counts the initials so far and is also the index where the next
// one goes. The check at the top of the loop keeps one place free for
// the '\0' that is written after each letter.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";
    char initials[10] = "";
    size_t len = 0;

    printf("Full name: ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    for (size_t i = 0; name[i] != '\0'; i++) {
        if (len == sizeof(initials) - 1) {
            break;
        }
        if (isalpha(name[i]) && (i == 0 || name[i - 1] == ' ')) {
            initials[len] = toupper(name[i]);
            len++;
            initials[len] = '\0';
        }
    }

    printf("Initials: %s\n", initials);
    return 0;
}
```

    Full name: keiko ana tanaka
    Initials: KAT

`(i == 0 || name[i - 1] == ' ')` relies on short-circuit evaluation
(Chapter 17). When `i` is `0`, the left side is true and
`name[i - 1]` is never read, so the program never looks at `name[-1]`.

A name with more than nine words gives nine initials. With `" a b c d e
f g h i j k"` as input, the program prints `Initials: ABCDEFGHI`.

**Common mistakes.**

- Leaving out `i == 0`. The first letter has no space before it, so the
  first initial is missing: `AT` instead of `KAT`.
- Leaving out `len++`. Every initial is written to position 0 and then
  overwritten by the `'\0'` on the next line, so the program prints an
  empty `Initials: `.
- No room check. With a long enough name, the loop writes past the end of
  `initials`. GCC does not warn, and the program can print garbage or
  crash.
- Declaring `len` as an `int` and testing `len < sizeof(initials) - 1`.
  GCC warns about comparing signed and unsigned values.

## Challenge — Temperature log

**Problem.** Read temperatures until a blank line or the end of input,
skip bad lines, then print count, lowest, highest, average and the number
below zero.

**How to think about it.** Start from the sentinel loop of
`exercises/20/06-sentinel.c`:

1. Read a line. At the end of input or on a blank line, leave the loop.
2. If `sscanf` does not find a number, print `Skipped.` and `continue`.
3. Otherwise update five variables: lowest, highest, the below-zero
   counter, the total and the count.

The lowest and highest start from the first reading. `count == 0` is true
exactly once, for the first valid reading, so it plays the role that
`day == 1` played in `exercises/20/02-min-max.c`. That only works if
`count++` comes **after** the two checks.

**Worked solution.**

```c
// Homework 20, challenge -- solution.
//
// A sentinel loop that counts, accumulates, tracks the lowest and the
// highest, and counts the readings below zero. lowest and highest take
// the first reading (count == 0), not a made-up starting number.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int count = 0;
    int total = 0;
    int lowest = 0;
    int highest = 0;
    int below_zero = 0;

    while (true) {
        printf("Temperature: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (line[0] == '\n') {
            break;
        }

        int temp = 0;
        if (sscanf(line, "%d", &temp) != 1) {
            puts("Skipped.");
            continue;
        }

        if (count == 0 || temp < lowest) {
            lowest = temp;
        }
        if (count == 0 || temp > highest) {
            highest = temp;
        }
        if (temp < 0) {
            below_zero++;
        }
        total += temp;
        count++;
    }

    if (count == 0) {
        puts("No readings.");
    } else {
        printf("%d readings\n", count);
        printf("lowest %d, highest %d\n", lowest, highest);
        printf("average %.1f\n", (double) total / count);
        printf("%d below zero\n", below_zero);
    }
    return 0;
}
```

    Temperature: 4
    Temperature: -2
    Temperature: abc
    Skipped.
    Temperature: 9
    Temperature: -4
    Temperature: 4
    Temperature: 
    5 readings
    lowest -4, highest 9
    average 2.2
    2 below zero

The total is 4 - 2 + 9 - 4 + 4 = 11, and 11 / 5 = 2.2. With a blank line
as the first answer, the program prints `No readings.`.

**Common mistakes.**

- Starting `lowest` and `highest` at `0`. For a log of only warm days,
  such as `12`, `15`, `9`, the lowest comes out as `0`.
- Putting `count++` before the lowest and highest checks. `count == 0` is
  then never true, and the made-up start value `0` takes part again.
- Dividing without a cast. `double average = total / count;` gives
  `2.0`: `11 / 5` is divided as two `int` values, giving `2`, before the
  result becomes a `double`.
- Computing the average when `count` is `0`. The `if (count == 0)` check
  comes first, so the division only runs when there is at least one
  reading.

## Done?

That ends the chapters of Part 4. Your programs can now decide with `if`
and `switch`, combine conditions with `&&`, `||` and `!`, repeat with
`while`, `for` and `do ... while`, nest loops, and use the loop patterns
of this chapter. Part 4 has two mini-projects:
[Number Guess](project-03-number-guess.html) and
[Rock-Paper-Scissors](project-rock-paper-scissors.html).
