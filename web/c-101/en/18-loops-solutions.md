# 18. Loops — Homework solutions

The `.c` solution files are in `exercises/18/homework/solutions/`.

## Problem 1 — Up and down

**Problem.** Even numbers from 2 to 20 with `for`, then from 20 down to
2 with `while`.

**How to think about it.** Find the three parts of each loop: where it
starts, when it stops, how it moves. Up: start at 2, stop after 20, add
2. Down: start at 20, stop after 2, subtract 2. In the `for`, all three
go into the header. In the `while`, the start goes before the loop, the
condition into the parentheses, and the step at the end of the block.

**Worked solution.**

```c
// Homework 18, problem 1 -- solution.
//
// The for loop starts at 2 and adds 2 each round; i <= 20 keeps the
// 20. The while loop needs its counter declared before the loop and
// changed at the end of the body, or it never stops.

#include <stdio.h>

int main(void) {
    for (int i = 2; i <= 20; i += 2) {
        printf("%d ", i);
    }
    printf("\n");

    int n = 20;
    while (n >= 2) {
        printf("%d ", n);
        n -= 2;
    }
    printf("\n");
    return 0;
}
```

Output:

    2 4 6 8 10 12 14 16 18 20
    20 18 16 14 12 10 8 6 4 2

**Common mistakes.**

- `i < 20` instead of `i <= 20`. The first line stops at 18.
- Forgetting `n -= 2;` in the `while`. `n` stays 20, and the program
  prints `20` until you press Ctrl + C.
- Writing `n - 2;` instead of `n -= 2;`. That works out a value and
  throws it away; GCC warns `statement with no effect`, and the loop
  never ends.
- Adding 1 and skipping the odd numbers with `continue`. It works, but
  a step of 2 says the same thing in less code.

## Problem 2 — Off by one

**Problem.** The table of 7 starts at the wrong number and stops at the
wrong number.

**How to think about it.** Run it and check the first and the last
line, as the chapter suggests. The first line is `7 x 0 = 0` and the
last is `7 x 9 = 63`. The loop runs ten rounds, but with `i` from 0 to
9. The numbers are for people, so use the shape "start at 1, use `<=`":
`i = 1` and `i <= 10`.

**Worked solution.**

```c
// Homework 18, problem 2 -- solution.
//
// The loop started at 0 and stopped before 10, so it printed 7 x 0 to
// 7 x 9: ten lines, but the wrong ten. Starting at 1 and keeping 10
// with <= gives 7 x 1 to 7 x 10.

#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 10; i++) {
        printf("7 x %d = %d\n", i, 7 * i);
    }
    return 0;
}
```

Output:

    7 x 1 = 7
    7 x 2 = 14
    7 x 3 = 21
    7 x 4 = 28
    7 x 5 = 35
    7 x 6 = 42
    7 x 7 = 49
    7 x 8 = 56
    7 x 9 = 63
    7 x 10 = 70

**Common mistakes.**

- Fixing only the start: `i = 1; i < 10`. Now it starts right but stops
  at `7 x 9`, and there are only nine lines.
- Fixing only the end: `i = 0; i <= 10`. Eleven lines, from `7 x 0`.
- Leaving the loop alone and printing `i + 1`. The output is right, but
  the loop now says something different from what it does, which is
  how the next bug gets in.

## Problem 3 — Spaced letters

**Problem.** Print a word in capitals with one space between the
letters.

**How to think about it.** Go through the word with
`for (size_t i = 0; word[i] != '\0'; i++)`. Printing `"%c "` for each
letter leaves a space after the last one. Turn it around: a space goes
in *front* of every letter except the first. The first letter is the
one at position 0, so print the space when `i > 0`. `toupper` gives the
capital letter, which `%c` prints.

**Worked solution.**

```c
// Homework 18, problem 3 -- solution.
//
// The loop stops at the '\0' that ends the word. A space goes in
// front of every letter except the first, so there is none after the
// last one.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    for (size_t i = 0; word[i] != '\0'; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%c", toupper(word[i]));
    }
    printf("\n");
    return 0;
}
```

Typing `Keiko`, the output is:

    Word: Keiko
    K E I K O

**Common mistakes.**

- Skipping the `strcspn` line. The newline is then the last character
  of `word`; the loop prints a space and the newline, and the output
  ends with an extra blank line.
- `for (int i = 0; i < strlen(word); i++)`. It works, but GCC warns
  about comparing an `int` with a `size_t` (`-Wsign-compare`).
- Printing the result of `toupper` with `%s`. It is one character, so
  the placeholder is `%c`.

## Problem 4 — Pick a level

**Problem.** Ask for a level from 1 to 5 until the answer is valid;
stop when the input ends.

**How to think about it.** This is the shape of
`exercises/18/07-ask-until-valid.c`: the question must be asked before
it can be checked, so the check goes at the bottom, in
`do ... while`. Three things decide what happens after each answer:

1. `fgets` gave `NULL`: the input has ended. Print the message and
   `return 1;`.
2. The line holds a whole number from 1 to 5: `valid` is true, and the
   loop ends.
3. Anything else: print the message and go round again.

**Worked solution.**

```c
// Homework 18, problem 4 -- solution.
//
// The question has to be asked once before the answer can be checked,
// so the check sits at the bottom, in do ... while. fgets gives NULL
// when the input has ended; without that check the loop would ask
// forever.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int level = 0;
    bool valid = false;

    do {
        printf("Level (1-5): ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nNo more input.\n");
            return 1;
        }
        valid = sscanf(line, "%d", &level) == 1 && level >= 1 && level <= 5;
        if (!valid) {
            printf("Levels go from 1 to 5.\n");
        }
    } while (!valid);

    printf("Starting level %d.\n", level);
    return 0;
}
```

Typing `9`, `two` and `3`, the output is:

    Level (1-5): 9
    Levels go from 1 to 5.
    Level (1-5): two
    Levels go from 1 to 5.
    Level (1-5): 3
    Starting level 3.

Typing `0` and then ending the input:

    Level (1-5): 0
    Levels go from 1 to 5.
    Level (1-5):
    No more input.

**Common mistakes.**

- Forgetting the semicolon after `while (!valid)`. GCC stops with
  `expected ';' before 'printf'`.
- `while (valid)` instead of `while (!valid)`. The loop ends after the
  first invalid answer and goes round again after a valid one, the
  opposite of what is wanted.
- Leaving out the `NULL` check. At Ctrl + D the program prints
  `Level (1-5): Levels go from 1 to 5.` over and over, because `line`
  keeps its last text.
- Declaring `valid` inside the block: `bool valid = sscanf(...)`. The
  condition after `while` is outside the braces and cannot see it. GCC
  stops with `'valid' undeclared (first use in this function)`. Declare
  it before `do`.
- Using `atoi` instead of `sscanf`. `atoi("two")` is 0, which happens to
  be outside the range, but `atoi` cannot tell `0` typed on purpose from
  text that is not a number.

## Challenge — Line lengths

**Problem.** Number each line and print its length; mark lines that
were cut, throw away the rest, and count the lines.

**How to think about it.** Start from `exercises/18/06-read-lines.c`
for the outer loop, and from `exercises/18/08-discard-rest.c` for the
too-long case. With `char line[11]`, `fgets` reads at most 10
characters. After each read, there are three cases:

- **The newline is in `line`.** The whole line fit. Remove the newline
  and print the length.
- **No newline, and the next character is a newline or `EOF`.** The
  line was exactly 10 characters (or it was the last line, without a
  newline). Nothing was cut. Reading that one character also takes the
  waiting newline out of the queue.
- **No newline, and the next character is something else.** The line
  was cut. Keep reading with `getchar` until the newline or `EOF`.

The `else` branch of `08-discard-rest.c` could not tell the second case
from the third; here a `bool cut` records which one it was, and the
printing happens after the decision.

**Worked solution.**

```c
// Homework 18, challenge -- solution.
//
// fgets keeps the newline only when the whole line fit. Without a
// newline, the next character tells what happened: a newline or the
// end of the input means the line was exactly 10 characters long;
// anything else means it was cut, and getchar reads the rest away.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[11] = "";
    int count = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        count++;
        bool cut = false;

        size_t end = strcspn(line, "\n");
        if (line[end] == '\n') {
            line[end] = '\0';
        } else {
            int c = getchar();
            if (c != '\n' && c != EOF) {
                cut = true;
            }
            while (c != '\n' && c != EOF) {
                c = getchar();
            }
        }

        if (cut) {
            printf("%d: %s (cut)\n", count, line);
        } else {
            printf("%d: %s (%zu)\n", count, line, strlen(line));
        }
    }

    printf("%d lines\n", count);
    return 0;
}
```

Typing `hello`, `Keiko Tanaka`, `0123456789` and an empty line, then
ending the input:

    hello
    1: hello (5)
    Keiko Tanaka
    2: Keiko Tana (cut)
    0123456789
    3: 0123456789 (10)

    4:  (0)
    4 lines

**Common mistakes.**

- Leaving out the whole `else` branch. `Keiko Tanaka` then shows up
  as two lines, `2: Keiko Tana (10)` and `3: ka (2)`, and the count is
  wrong.
- Marking every line without a newline as cut. `0123456789` is then
  reported as `(cut)` although nothing was lost.
- Leaving out `c != EOF` in the throw-away loop. When the input ends in
  the middle of a long line, `getchar` gives `EOF` on every call, and
  the loop never ends.
- Storing the result of `getchar` in a `char`. Use an `int`, so `EOF`
  cannot be mistaken for a character.

## Done?

You can now repeat code with `while`, `for` and `do ... while`, stop or
skip rounds with `break` and `continue`, walk through a string, and read
input until it ends. The next chapter, **Nested loops**, puts one loop
inside another to print grids, tables and shapes.
