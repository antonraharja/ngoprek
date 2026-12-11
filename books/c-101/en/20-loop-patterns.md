# 20. Loop patterns

Most loops have one of a few shapes. Once you know them by name, you stop
working out each loop from scratch and pick the shape that fits the job.
This chapter covers eight:

1. **Count**: how many values pass a test?
2. **Accumulate**: a total, and from it an average.
3. **Lowest and highest**: the smallest and largest value seen so far.
4. **Search**: find the first match and stop.
5. **Count characters**: the count pattern over a string.
6. **Build text**: add characters to a string one at a time.
7. **Sentinel**: read until a blank line or the end of input.
8. **Read, validate, repeat**: ask again until the answer is good.

The first two loop over a range of numbers, the rest read from the
keyboard or walk through a string. Every example is a complete program in
`exercises/20/`.

## 1 and 2. Count and accumulate

A **counter** is a variable that starts at `0` and goes up by one each
time a test passes. An **accumulator** starts at a neutral value and
takes in every value: `total += i` for a sum. Both follow the same three
steps:

- **before** the loop: set the start value,
- **inside** the loop: update it,
- **after** the loop: use it.

This is `exercises/20/01-count-and-sum.c`:

```c
// Chapter 20 example: count, accumulate and average in one loop.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-sum exercises/20/01-count-and-sum.c
// Run:     ./count-sum

#include <stdio.h>

int main(void) {
    int count = 0;
    int total = 0;

    for (int i = 1; i <= 30; i++) {
        if (i % 3 == 0) {
            count++;
            total += i;
        }
    }

    printf("Multiples of 3 from 1 to 30: %d\n", count);
    printf("Their total: %d\n", total);
    if (count > 0) {
        printf("Their average: %.2f\n", (double) total / count);
    }
    return 0;
}
```

Output:

    Multiples of 3 from 1 to 30: 10
    Their total: 165
    Their average: 16.50

The `if` inside the loop is the test. `count++` and `total += i` run
only for 3, 6, 9 and so on.

The average needs two details:

- **Cast before dividing.** `total` and `count` are both `int`, so
  `total / count` is whole-number division and gives `16`. `(double)
  total / count` turns `total` into a `double` first, so the division
  keeps the fraction (Chapter 12). The cast has to come before the
  division: `(double) (total / count)` divides first and gives `16.00`.
- **Check the count first.** With no values, `count` is `0`, and
  integer division by zero stops the program (Chapter 16). `if (count >
  0)` guards it. Here the count is always 10, but the same code reading
  values from the user can end up with none.

The start value depends on the operation. A sum starts at `0`. A product
starts at `1`: starting at `0` would make every product `0`.

## 3. Lowest and highest

To find the smallest value, keep a variable `lowest` and replace it
whenever a smaller value comes along. The question is what `lowest` holds
before the first value. This is `exercises/20/02-min-max.c`, which reads
five temperatures:

```c
// Chapter 20 example: lowest and highest value, starting from the first one.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o min-max exercises/20/02-min-max.c
// Run:     ./min-max

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const int DAYS = 5;
    char line[50] = "";
    int lowest = 0;
    int highest = 0;

    for (int day = 1; day <= DAYS; day++) {
        printf("Temperature on day %d: ", day);
        fgets(line, sizeof line, stdin);
        int temp = atoi(line);

        if (day == 1 || temp < lowest) {
            lowest = temp;
        }
        if (day == 1 || temp > highest) {
            highest = temp;
        }
    }

    printf("Lowest %d, highest %d\n", lowest, highest);
    return 0;
}
```

A winter week:

    Temperature on day 1: -3
    Temperature on day 2: -8
    Temperature on day 3: -1
    Temperature on day 4: -5
    Temperature on day 5: -12
    Lowest -12, highest -1

`day == 1 ||` makes the **first value** the start value for both. From
the second value on, `||` (Chapter 17) falls through to the comparison.

It is tempting to start `highest` at `0` and drop the `day == 1` part.
That works as long as at least one value is above `0`. Here every value
is below zero, nothing ever beats `0`, and the program prints:

    Lowest -12, highest 0

`0` is not one of the temperatures. A made-up start value can win the
comparison; the first real value cannot be wrong. So: start from the
first value.

::: try-this
Run `exercises/20/02-min-max.c` with the five temperatures above. Then
remove `day == 1 || ` from both `if` lines, compile, and run it again
with the same input.
:::

## 4. Search: find the first match and stop

When you only need the **first** value that passes a test, stop the loop
with `break` the moment you find it. Two variables carry the answer out
of the loop: a `bool` that says whether anything was found, and the
position where it was found. This is `exercises/20/03-search.c`:

```c
// Chapter 20 example: search a line for the first digit with a found flag.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o search exercises/20/03-search.c
// Run:     ./search

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    bool found = false;
    size_t position = 0;

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (isdigit(line[i])) {
            found = true;
            position = i;
            break;
        }
    }

    if (found) {
        printf("First digit: %c at position %zu\n", line[position], position);
    } else {
        puts("No digit in the text.");
    }
    return 0;
}
```

Two runs:

    Text: Room 42, floor 3
    First digit: 4 at position 5

    Text: no digits here
    No digit in the text.

Positions count from `0`, so the `4` in `Room 42` is at position 5.

`found` is the **flag**. It starts `false` and becomes `true` only inside
the `if`. After the loop it answers the question "was there a match?",
and only when it is `true` does `position` mean anything. Without the
flag, `position` would be `0` both for "found at position 0" and for
"not found at all".

`found` and `position` are declared **before** the loop. A variable
declared inside the loop's braces no longer exists after the loop, and
GCC stops with `'found' undeclared`.

Sometimes the question is only "is there any digit?". Then the flag alone
is the answer, and `position` can go. Keep the `break`: once the flag is
`true`, more rounds cannot change the answer.

## 5. Counting characters in a string

The count pattern works on any loop, including the loop over a string
from Chapter 18. This is `exercises/20/04-count-vowels.c`:

```c
// Chapter 20 example: count the characters in a line that match a test.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o vowels exercises/20/04-count-vowels.c
// Run:     ./vowels

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int vowels = 0;
    int spaces = 0;

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        char c = tolower(line[i]);
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            vowels++;
        } else if (c == ' ') {
            spaces++;
        }
    }

    printf("%zu characters, %d vowels, %d spaces\n", strlen(line), vowels, spaces);
    return 0;
}
```

    Text: Keiko Tanaka likes C
    20 characters, 8 vowels, 3 spaces

Two counters, one loop. `tolower` (Chapter 13) turns each character into
lower case once, so the test needs five comparisons instead of ten. The
`else if` is right here because a character cannot be a vowel and a
space at the same time. When two tests can both be true for the same
value, use two separate `if` statements.

## 6. Building text one character at a time

Chapter 14 built strings with `snprintf`. When each character of the
result depends on a test, build the string in a loop instead: keep a
**length** variable, write the next character at that index, and move
the length on. `exercises/20/05-build-slug.c` turns a title into a
*slug*, the lower-case, dash-separated form used in web addresses:

```c
// Chapter 20 example: build a new string one character at a time.
// Letters and digits are kept in lower case, a space becomes '-',
// anything else is left out.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o slug exercises/20/05-build-slug.c
// Run:     ./slug

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    char slug[20] = "";
    size_t len = 0;

    printf("Title: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (len == sizeof(slug) - 1) {
            break;                  // slug is full: keep room for '\0'
        }

        char c = line[i];
        if (isalnum(c)) {
            slug[len] = tolower(c);
            len++;
        } else if (c == ' ') {
            slug[len] = '-';
            len++;
        }
        slug[len] = '\0';
    }

    printf("Slug: %s (%zu characters)\n", slug, len);
    return 0;
}
```

    Title: Hello, World 2026!
    Slug: hello-world-2026 (16 characters)

    Title: The Longest Title In This Whole Book
    Slug: the-longest-title-i (19 characters)

`isalnum` is one more `<ctype.h>` test: a letter or a digit. Three
details make the loop safe:

- **Two indexes.** `i` walks through `line`; `len` counts the characters
  in `slug` and is also the index where the next one goes. They move at
  different speeds: the comma and the `!` move `i` but not `len`.
- **Write the `'\0'` every round.** `slug[len] = '\0'` after each step
  keeps `slug` a complete string at all times, so it is correct wherever
  the loop stops.
- **Check the room first.** `slug` holds 20 characters, and one of them
  must be the `'\0'`, so at most 19 can be text. When `len` reaches
  `sizeof(slug) - 1`, the loop stops before writing past the end. The
  second run shows it: the slug is cut at 19 characters. Without the
  check, a long title would write past the end of `slug`, and nothing
  would stop it.

`len` is a `size_t`, the type `sizeof` and `strlen` give (Chapter 13),
so it can be compared with `sizeof(slug) - 1` without the signedness
warning from Chapter 18. The loop counter `i` is a `size_t` for the
same reason.

## 7. Sentinel: read until there is no more

Often a program does not know how many values are coming. A **sentinel**
is an input that means "that is all". A blank line is a good sentinel for
line input: the user presses Enter on an empty line. The end of input
(Ctrl+D on a new line, Chapter 18) has to end the loop too. This
is `exercises/20/06-sentinel.c`:

```c
// Chapter 20 example: read scores until a blank line or the end of input.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sentinel exercises/20/06-sentinel.c
// Run:     ./sentinel

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int total = 0;
    int count = 0;

    puts("Enter scores from 1 to 100, one per line. A blank line ends.");

    while (true) {
        printf("Score: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;                  // end of input
        }
        if (line[0] == '\n') {
            break;                  // blank line: the sentinel
        }

        int score = 0;
        if (sscanf(line, "%d", &score) != 1 || score < 1 || score > 100) {
            puts("Skipped.");
            continue;
        }

        total += score;
        count++;
    }

    if (count > 0) {
        printf("%d scores, average %.2f\n", count, (double) total / count);
    } else {
        puts("No scores entered.");
    }
    return 0;
}
```

A session:

    Enter scores from 1 to 100, one per line. A blank line ends.
    Score: 80
    Score: abc
    Skipped.
    Score: 91
    Score: 150
    Skipped.
    Score: 74
    Score: 
    3 scores, average 81.67

Step by step:

- **`while (true)`** (Chapter 18) repeats until a `break`. The loop has two ways out,
  both at the top of the body, right after the read.
- **`fgets(...) == NULL`** is the end of input. `fgets` returns `NULL`
  when there was nothing left to read, and leaves `line` unchanged.
  Ctrl+D does not move the cursor to a new line, so `printf("\n")`
  does, before the result is printed.
- **`line[0] == '\n'`** is the blank line. `fgets` keeps the newline, so
  an empty line is just `"\n"`. The check comes before `sscanf`: the
  sentinel is text, not a number.
- **`sscanf(...) != 1`** catches `abc`, as in Chapter 16. `||` joins the
  range check, and short-circuit evaluation (Chapter 17) means
  `score < 1` is only tested once `sscanf` has filled `score`.
- **`continue`** goes back to the prompt without adding or counting the
  bad value.

Inside the loop are the patterns from the start of the chapter: `total`
accumulates and `count` counts, and `count > 0` guards the average.

Why not use a number such as `0` as the sentinel? It works only as long
as `0` can never be a real value, and it mixes "no more data" with the
data itself. A blank line or the end of input cannot be confused with a
score.

## 8. Read, validate, repeat

The last pattern asks one question until the answer is acceptable. The
loop has one way out, a valid answer, and every other answer prints a
message and asks again. This is `exercises/20/07-validate.c`:

```c
// Chapter 20 example: ask again until the answer is valid.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o validate exercises/20/07-validate.c
// Run:     ./validate

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int level = 0;

    while (true) {
        printf("Level (1 to 99): ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nNo level given.\n");
            return 1;
        }
        if (sscanf(line, "%d", &level) == 1 && level >= 1 && level <= 99) {
            break;
        }
        puts("That is not a level from 1 to 99.");
    }

    printf("Level set to %d\n", level);
    return 0;
}
```

    Level (1 to 99): abc
    That is not a level from 1 to 99.
    Level (1 to 99): 150
    That is not a level from 1 to 99.
    Level (1 to 99): 12
    Level set to 12

Compared with the `do ... while` loop of Chapter 18, this shape puts the
test in the middle of the body. That lets it print a message for a bad
answer and still leave the loop at once for a good one.

`level` is declared before the loop, because it is used after it. The
valid test is one condition: `sscanf` found a number **and** it is in the
range. `&&` stops at the first false part, so the range is only checked
on a number that was read.

::: warn
A validation loop must also stop when the input runs out. Without the
`fgets(...) == NULL` check, every later `fgets` fails, `line` keeps the
last bad answer, and the loop prints its message forever. Stop such a
program with **Ctrl + C**. Here, the end of input ends the program with
`No level given.`: the `return 1;` inside the loop leaves `main` at once
and, as in Chapter 18, tells whoever started the program that it did not
finish its job.
:::

::: try-this
Run `exercises/20/07-validate.c`, type `abc`, then press Ctrl+D at the
next prompt. Then run `exercises/20/06-sentinel.c`, type a
few scores, and end it the same way instead of with a blank line.
:::

## Mixing the patterns

Real loops combine these shapes. The sentinel loop above already counted
and accumulated in the same pass. Add the lowest and highest patterns and
the same loop gives a full summary. The Challenge in the homework does
exactly that. The two mini-projects that end Part 4 use these patterns
too: the Number Guess game is a read-validate-repeat loop with a counter,
and Rock-Paper-Scissors is a loop that keeps score until the player
quits.

## Homework

Homework files are in `exercises/20/homework/`. Each starter compiles and
runs as it is and prints a placeholder line. Replace it with your own
code.

::: homework
### Problem 1 — Factorial

Open `exercises/20/homework/01-factorial.c`. Using the accumulate pattern,
multiply the numbers 1 to 20 together and print:

    20! = 2432902008176640000

The result is far larger than an `int` can hold. Use a `long long` and
`%lld` (Chapter 11).

### Problem 2 — Count kinds of characters

Open `exercises/20/homework/02-count-kinds.c`. Read a line and count its
letters, digits and spaces. For `Room 42, floor 3` it prints:

    9 letters, 3 digits, 3 spaces

### Problem 3 — Double letter

Open `exercises/20/homework/03-double-letter.c`. Read a word and find the
first place where the same character appears twice in a row. Use a found
flag and `break`. For `bookkeeper` it prints:

    Double 'o' at position 1

and for `keiko`:

    No double letter.

### Problem 4 — Initials

Open `exercises/20/homework/04-initials.c`. Read a full name and build a
string of its initials in upper case, one character at a time, in a
`char initials[10]`. A letter is an initial when it is the first
character of the line or comes right after a space. Stop adding when the
array is full. For `keiko ana tanaka` it prints:

    Initials: KAT

### Challenge — Temperature log

Open `exercises/20/homework/05-temperatures.c`. Read whole-number
temperatures, one per line, until a blank line or the end of input. Skip
a line that is not a number with the message `Skipped.`. Then print the
number of readings, the lowest, the highest, the average with one
decimal, and how many were below zero. With no readings, print `No
readings.` instead. For `4`, `-2`, `abc`, `9`, `-4`, `4` and a blank
line, the output ends with:

    5 readings
    lowest -4, highest 9
    average 2.2
    2 below zero
:::

Stuck or finished? Open the
[homework solutions page](20-loop-patterns-solutions.html).
