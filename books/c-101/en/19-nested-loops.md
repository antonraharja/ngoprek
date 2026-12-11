# 19. Nested loops

The block of a loop can hold any code, including another loop. That is
a **nested loop**: the inner loop runs all its rounds during *each*
round of the outer one. Anything with rows and columns, such as a grid,
a table or a shape made of characters, is built this way.

## A loop inside a loop

This is `exercises/19/01-pairs.c`:

```c
// Chapter 19 example: a loop inside a loop.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o pairs exercises/19/01-pairs.c
// Run:     ./pairs

#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 2; col++) {
            printf("row %d, col %d\n", row, col);
        }
    }
    return 0;
}
```

Output:

    row 1, col 1
    row 1, col 2
    row 2, col 1
    row 2, col 2
    row 3, col 1
    row 3, col 2

Follow the order:

1. The outer loop starts: `row` is 1.
2. The inner loop runs completely: `col` is 1, then 2. Two lines.
3. The inner loop has ended, so the outer round is over. `row++` makes
   `row` 2, and the inner loop starts again *from the beginning*:
   `int col = 1` runs again.
4. The same for `row` 3. Then `row` becomes 4, `row <= 3` is false, and
   the whole thing ends.

The inner `printf` ran 3 × 2 = 6 times. The inner counter changes
fastest, like the last digit of a counter or the minutes on a clock;
the outer one changes only when the inner loop is done.

::: try-this
Before you run it, write down the output of `exercises/19/01-pairs.c`
with the two `for` lines swapped, so `col` is the outer loop. Then swap
them and check.
:::

## Building a grid row by row

The terminal prints left to right, top to bottom. It cannot go back up
a line. So a grid is printed one row at a time: the outer loop chooses
the row, the inner loop prints the characters of that row, and a
newline after the inner loop ends it. This is `exercises/19/02-grid.c`:

```c
// Chapter 19 example: a rectangle of stars, one row at a time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grid exercises/19/02-grid.c
// Run:     ./grid

#include <stdio.h>

int main(void) {
    const int WIDTH = 6;
    const int HEIGHT = 3;

    for (int row = 1; row <= HEIGHT; row++) {
        for (int col = 1; col <= WIDTH; col++) {
            printf("*");
        }
        printf("\n");           // end of the row
    }
    return 0;
}
```

Output:

    ******
    ******
    ******

Where the `printf("\n")` sits decides the shape:

- **Inside the inner loop**: every star gets its own line, 18 lines of
  one star.
- **After the inner loop, inside the outer one** (as above): one newline
  per row.
- **After both loops**: all 18 stars on one line.

## Naming the counters

`row` and `col` say what each counter is for. `i` and `j` are also
common, as long as the two loops use **different** variables. Sharing
one is a bug that compiles without a warning:

```c
int i = 0;
for (i = 1; i <= 3; i++) {
    for (i = 1; i <= 4; i++) {
        printf("*");
    }
    printf("\n");
}
```

Output:

    ****

One row instead of three. The inner loop ends with `i` at 5; the outer
step makes it 6, and `6 <= 3` is false. Both loops counted with the same
variable.

Declaring a second `int i` in the inner `for` is legal: the inner `i` is
a new variable that hides the outer one until the inner loop ends.
GCC does not warn about this with the flags this book uses (the extra
flag `-Wshadow` does), but inside the inner loop the outer count is now
out of reach. Use two names.

## A multiplication table

A table is a grid of numbers. `exercises/19/03-times-table.c` prints a
header row, a line, and then one row per number:

```c
// Chapter 19 example: a multiplication table with a header row.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o times exercises/19/03-times-table.c
// Run:     ./times

#include <stdio.h>

int main(void) {
    const int SIZE = 9;

    // Header row: the numbers along the top.
    printf("   |");
    for (int col = 1; col <= SIZE; col++) {
        printf("%4d", col);
    }
    printf("\n");

    // A line under the header: 4 characters + 4 per column.
    for (int i = 0; i < 4 + 4 * SIZE; i++) {
        printf("-");
    }
    printf("\n");

    // One row per number, with the number at the start.
    for (int row = 1; row <= SIZE; row++) {
        printf("%2d |", row);
        for (int col = 1; col <= SIZE; col++) {
            printf("%4d", row * col);
        }
        printf("\n");
    }
    return 0;
}
```

Output:

       |   1   2   3   4   5   6   7   8   9
    ----------------------------------------
     1 |   1   2   3   4   5   6   7   8   9
     2 |   2   4   6   8  10  12  14  16  18
     3 |   3   6   9  12  15  18  21  24  27
     4 |   4   8  12  16  20  24  28  32  36
     5 |   5  10  15  20  25  30  35  40  45
     6 |   6  12  18  24  30  36  42  48  54
     7 |   7  14  21  28  35  42  49  56  63
     8 |   8  16  24  32  40  48  56  64  72
     9 |   9  18  27  36  45  54  63  72  81

Things to notice:

- **`%4d`** (Chapter 09) prints every number 4 characters wide, right
  aligned, so the columns line up whether a number has one digit or
  two.
- **Each row starts with a label.** `printf("%2d |", row)` runs once per
  row, before the inner loop, and the newline runs once per row, after
  it. Code in the outer block runs once per row; code in the inner block
  runs once per cell.
- **Not every loop here is nested.** The header and the line are single
  loops that run before the table. Only the body of the table needs two.
- **`SIZE` is used everywhere.** Change it to 5 and the header, the line
  and the table all shrink together.

::: try-this
Change `SIZE` in `exercises/19/03-times-table.c` to 12. The table still
lines up. Then change it to 32 and look at the last rows: which numbers
break the columns, and what would you change to fix it?
:::

## Triangles: the inner loop depends on the row

The inner loop does not have to run the same number of rounds every
time. If its condition uses the outer counter, each row can be a
different length. This is the first part of
`exercises/19/04-triangles.c`:

```c
const int HEIGHT = 4;

// Row 1 has 1 star, row 2 has 2, and so on.
for (int row = 1; row <= HEIGHT; row++) {
    for (int col = 1; col <= row; col++) {
        printf("*");
    }
    printf("\n");
}
```

Output:

    *
    **
    ***
    ****

The only change from the rectangle is `col <= row` instead of
`col <= WIDTH`. In row 1 the inner loop runs once; in row 4, four times.

Counting the outer loop down turns the triangle upside down:

```c
for (int row = HEIGHT; row >= 1; row--) {
    for (int col = 1; col <= row; col++) {
        printf("*");
    }
    printf("\n");
}
```

    ****
    ***
    **
    *

To make it lean the other way, each row needs spaces before the stars:
3 spaces and 1 star, then 2 and 2, then 1 and 3, then 0 and 4. The
spaces are `HEIGHT - row`, the stars are `row`. That is two inner loops,
one after the other, inside the same outer loop:

```c
for (int row = 1; row <= HEIGHT; row++) {
    for (int col = 1; col <= HEIGHT - row; col++) {
        printf(" ");
    }
    for (int col = 1; col <= row; col++) {
        printf("*");
    }
    printf("\n");
}
```

       *
      **
     ***
    ****

Both inner loops can use the name `col`: each `int col` belongs to its
own loop, and the first is gone before the second starts.

The way to design any of these shapes: write down, for each row, how
many of each character it has. Then find the rule that turns the row
number into those counts. The rule goes into the inner loop's condition.

::: try-this
In `exercises/19/04-triangles.c`, set `HEIGHT` to 6. Then make the
right-leaning triangle twice as wide, so row 1 has 2 stars and row 6 has
12. Which two conditions change?
:::

## `break` leaves only the inner loop

`break` (Chapter 18) leaves the loop it is in, and only that one. In a
nested loop, a `break` in the inner loop ends the inner loop; the outer
loop goes on with its next round. `exercises/19/05-break-inner.c` looks
for numbers `a` and `b` from 1 to 9 with `a * b == 12`:

```c
for (int a = 1; a <= 9; a++) {
    for (int b = 1; b <= 9; b++) {
        if (a * b == 12) {
            printf("%d x %d\n", a, b);
            break;
        }
    }
}
```

    2 x 6
    3 x 4
    4 x 3
    6 x 2

For each `a`, the `break` stops the search for `b` once one is found,
and the outer loop moves on to the next `a`. If that is what you want,
good. If you want only the first pair, the outer loop has to be told to
stop too. Use a `bool` that both loops can see, and check it in the
outer condition:

```c
bool found = false;
for (int a = 1; a <= 9 && !found; a++) {
    for (int b = 1; b <= 9; b++) {
        if (a * b == 12) {
            printf("%d x %d\n", a, b);
            found = true;
            break;
        }
    }
}
```

    2 x 6

The `break` ends the inner loop. Then the outer step runs, `a++`, and
the outer condition is checked: `!found` is now false, so the outer
loop ends too. `continue` works the same way: it skips to the next round
of the loop it is in, the inner one.

Once you write functions of your own (Chapter 21), `return` gives
another way out: it leaves the function, and every loop in it, at once.

## Nested loops over a string

The outer counter can also be a position in a string. In
`exercises/19/06-staircase.c`, the outer loop goes through the positions
of a word, and the inner loop prints the word from the start up to that
position:

```c
// Chapter 19 example: nested loops over the characters of a string.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o staircase exercises/19/06-staircase.c
// Run:     ./staircase

#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    // Row 0 prints word[0], row 1 prints word[0] and word[1], ...
    for (size_t row = 0; word[row] != '\0'; row++) {
        for (size_t col = 0; col <= row; col++) {
            printf("%c", word[col]);
        }
        printf("\n");
    }
    return 0;
}
```

    Word: Keiko
    K
    Ke
    Kei
    Keik
    Keiko

It is the triangle again, with letters instead of stars. The outer loop
stops at the `'\0'` (Chapter 18), so the number of rows is the length of
the word. The inner loop never reaches past `row`, so it never reads the
`'\0'` either. Both counters are `size_t`, because both are positions.

## How many times does the inner block run?

Multiply. An outer loop of 3 rounds around an inner loop of 2 runs the
inner block 3 × 2 = 6 times. For a triangle, the inner loop runs 1, 2,
3, ... up to `n` times, which adds up to about half of `n × n`.
`exercises/19/07-count-runs.c` counts the rounds for a square and a
triangle of size `n`:

```c
long long square = 0;
for (int row = 1; row <= n; row++) {
    for (int col = 1; col <= n; col++) {
        square++;
    }
}
```

The triangle version is the same with `col <= row`. The counts are
`long long` (Chapter 12), because they get large:

    n: 10
    Square:   100 runs
    Triangle: 55 runs

    n: 1000
    Square:   1000000 runs
    Triangle: 500500 runs

Ten times the size gives a hundred times the work. On the computer used
to write this book, `n` of 10000 (100 million rounds) took about a
quarter of a second, and `n` of 100000 (10 billion rounds) about half a
minute, for a loop that does nothing but count. With a third loop
inside, 1000 × 1000 × 1000 is already a billion.

None of this matters for a 9 × 9 table. It matters when the sizes come
from the user or from a file: before nesting a loop, multiply the
largest sizes you expect, and see whether the number is reasonable.

## Homework

Homework files are in `exercises/19/homework/`. Each starter compiles
and runs as it is. Problems 1, 2, 3 and the Challenge print a
placeholder line, which you replace with your own code. Problem 4 is a
working program with a bug to fix.

::: homework
### Problem 1 — Rectangle

Open `exercises/19/homework/01-rectangle.c`. It reads a width and a
height from one line. Print a rectangle of `#` that wide and that tall.
For `5 3`:

    #####
    #####
    #####

### Problem 2 — Coordinates

Open `exercises/19/homework/02-coordinates.c`. Print every `(row,col)`
pair for `row` and `col` from 1 to 3, one row of the grid per line:

    (1,1) (1,2) (1,3)
    (2,1) (2,2) (2,3)
    (3,1) (3,2) (3,3)

### Problem 3 — Number triangle

Open `exercises/19/homework/03-number-triangle.c`. Print this triangle,
with one space between the numbers and none after the last one:

    1
    1 2
    1 2 3
    1 2 3 4
    1 2 3 4 5

### Problem 4 — One row only

Open `exercises/19/homework/04-one-row-only.c`. It should print a block
of dots 4 wide and 3 tall, but prints only one row. Trace the counter by
hand to find out why, then fix it, using `row` and `col` as the names of
the counters.

### Challenge — Hollow box

Open `exercises/19/homework/05-hollow-box.c`. It reads a size. Print a
square of that size where only the border is `#` and the inside is
spaces. For size 5:

    #####
    #   #
    #   #
    #   #
    #####

Size 1 prints a single `#`; size 0 or less prints nothing.
:::

Stuck or finished? Open the
[homework solutions page](19-nested-loops-solutions.html).
