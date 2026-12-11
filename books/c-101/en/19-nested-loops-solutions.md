# 19. Nested loops — Homework solutions

The `.c` solution files are in `exercises/19/homework/solutions/`.

## Problem 1 — Rectangle

**Problem.** Print a rectangle of `#` with the width and height the user
typed.

**How to think about it.** This is `exercises/19/02-grid.c` with the
sizes read instead of fixed. The outer loop counts rows up to `height`,
the inner loop prints `width` characters, and the newline comes after
the inner loop, once per row.

**Worked solution.**

```c
// Homework 19, problem 1 -- solution.
//
// The outer loop counts rows, the inner loop prints one row of #.
// The newline goes after the inner loop, once per row.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int width = 0;
    int height = 0;

    printf("Width and height: ");
    fgets(line, sizeof line, stdin);
    sscanf(line, "%d %d", &width, &height);

    for (int row = 1; row <= height; row++) {
        for (int col = 1; col <= width; col++) {
            printf("#");
        }
        printf("\n");
    }
    return 0;
}
```

Typing `5 3`, the output is:

    Width and height: 5 3
    #####
    #####
    #####

**Common mistakes.**

- Swapping the two sizes: `row <= width` and `col <= height`. For
  `5 3` that prints 5 rows of 3. The outer loop is the rows, so its
  limit is the height.
- Putting `printf("\n")` inside the inner loop. Every `#` lands on its
  own line.
- Putting it after both loops. All 15 characters end up on one line.

## Problem 2 — Coordinates

**Problem.** Print every `(row,col)` pair from 1 to 3, one grid row per
line.

**How to think about it.** Nine pairs in three lines of three: an outer
loop for the line, an inner loop for the three pairs on it. The inner
`printf` prints one pair and a space, with both counters as values.

**Worked solution.**

```c
// Homework 19, problem 2 -- solution.
//
// The inner loop prints the three pairs of one row; the outer loop
// moves to the next row and ends each one with a newline.

#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 3; col++) {
            printf("(%d,%d) ", row, col);
        }
        printf("\n");
    }
    return 0;
}
```

Output:

    (1,1) (1,2) (1,3)
    (2,1) (2,2) (2,3)
    (3,1) (3,2) (3,3)

**Common mistakes.**

- Printing `(col,row)`. The first line becomes `(1,1) (2,1) (3,1)`.
  The order of the values in `printf` decides what is printed, not the
  order of the loops.
- Printing `row` twice. Copying a line and forgetting to change a name
  is the usual cause; the output shows it at once.

## Problem 3 — Number triangle

**Problem.** Print rows `1`, `1 2`, ... `1 2 3 4 5`, with single spaces
between the numbers.

**How to think about it.** The shape is the triangle from
`exercises/19/04-triangles.c`: the inner loop runs up to `row`. Instead
of a star, print the inner counter. For the spaces, use the trick from
Homework 18, problem 3: a space goes in front of every number except
the first, so print it when `col > 1`.

**Worked solution.**

```c
// Homework 19, problem 3 -- solution.
//
// The inner loop runs up to row, so each row is one number longer.
// The space goes in front of every number except the first.

#include <stdio.h>

int main(void) {
    const int HEIGHT = 5;

    for (int row = 1; row <= HEIGHT; row++) {
        for (int col = 1; col <= row; col++) {
            if (col > 1) {
                printf(" ");
            }
            printf("%d", col);
        }
        printf("\n");
    }
    return 0;
}
```

Output:

    1
    1 2
    1 2 3
    1 2 3 4
    1 2 3 4 5

**Common mistakes.**

- Printing `row` instead of `col`. Every row repeats its own number:
  `2 2`, `3 3 3`, and so on.
- `col < row`. The first row is empty, and the last row stops at `4`.
- `printf("%d ", col)` with the space after the number. The output
  looks the same, but every line ends with a space, which the problem
  asked to avoid.

## Problem 4 — One row only

**Problem.** A block of dots 4 wide and 3 tall prints only one row.

**How to think about it.** Trace `i`. The outer loop sets it to 1. The
inner loop sets it to 1 again and counts it up to 4, printing four dots;
it ends when `i` is 5. The newline prints. Now the outer step runs:
`i++` makes `i` 6, and the outer condition `6 <= 3` is false. The outer
loop is over after one row. Both loops change the same variable, so the
inner loop wrecks the outer count. Each loop needs its own counter,
declared in its own `for`.

**Worked solution.**

```c
// Homework 19, problem 4 -- solution.
//
// Both loops used the same i. After the first row the inner loop left
// i at 5, the outer i++ made it 6, and 6 <= 3 was false, so the outer
// loop ended. Each loop needs its own counter.

#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 4; col++) {
            printf(".");
        }
        printf("\n");
    }
    return 0;
}
```

Output:

    ....
    ....
    ....

**Common mistakes.**

- Renaming only the inner loop's counter in its condition, such as
  `for (i = 1; col <= 4; i++)`. GCC stops with `'col' undeclared`.
  Change all three parts of the header.
- Keeping the `int i = 0;` line at the top. It does no harm, but
  nothing uses it any more. GCC with `-Wall` warns
  `unused variable 'i'`.

## Challenge — Hollow box

**Problem.** A square of `#` with a hollow inside.

**How to think about it.** Do not try to print "the top line", "the
sides" and "the bottom line" as separate pieces. Use one nested loop
that visits every position, as for a full square, and decide for each
position which character it gets. A position is on the border when it is
in the first or last row, or in the first or last column:

    row == 1 || row == size || col == 1 || col == size

That is a named condition with `||` (Chapter 17). Everything not on the
border prints a space.

Check the edge cases by tracing them: for size 1, the single position is
in the first row, so it prints `#`. For size 2, every position is on the
border, so it prints a full 2 × 2 square. For size 0, `row <= 0` is false
at once, and nothing prints.

**Worked solution.**

```c
// Homework 19, challenge -- solution.
//
// Every position gets one character. It is on the border when it is in
// the first or last row, or the first or last column; everything else
// is inside.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Size: ");
    fgets(line, sizeof line, stdin);
    int size = atoi(line);

    for (int row = 1; row <= size; row++) {
        for (int col = 1; col <= size; col++) {
            bool on_border = row == 1 || row == size || col == 1 || col == size;
            if (on_border) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}
```

Typing `5`, the output is:

    Size: 5
    #####
    #   #
    #   #
    #   #
    #####

**Common mistakes.**

- Joining the row test and the column test with `&&`:
  `(row == 1 || row == size) && (col == 1 || col == size)`. A position
  is then a border only when it is in an edge row *and* an edge column:
  only the four corners print `#`.
- Not printing anything for inside positions. The `#` of the right side
  then moves left, next to the left side, and the box collapses:
  `##` on the middle rows.
- Checking `row == 0` or `col == size + 1`. With counters from 1 to
  `size`, the first row is 1 and the last is `size`.

## Done?

You can now put loops inside loops to print grids, tables and shapes,
and you know that `break` only leaves the loop it is in. The next
chapter, **Loop patterns**, collects the jobs loops do most often:
counting, adding up, finding the smallest and largest value, searching,
and building text.
