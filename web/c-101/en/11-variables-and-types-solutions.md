# 11. Variables and types — Homework solutions

The `.c` solution files are in `exercises/11/homework/solutions/`.

## Problem 1 — Before and after

**Problem.** Declare two variables, print them, change them, print them
again.

**How to think about it.** The declarations come first, with the type
`int` and a starting value. The print line needs two `%d`, one for each
variable, in the same order as the values after the format string. For
the change, the variables already exist, so the lines are plain
assignments with no `int` in front. The second `printf` is an exact copy
of the first: the same call prints different output because the values
in the variables have changed.

**Worked solution.**

```c
// Homework 11, problem 1 -- solution.
//
// The variables are declared once, with a type. The second time only
// = is used, which replaces the old values.

#include <stdio.h>

int main(void) {
    int gold = 100;
    int level = 1;

    printf("Gold: %d, level: %d\n", gold, level);

    gold = 250;
    level = 2;
    printf("Gold: %d, level: %d\n", gold, level);
    return 0;
}
```

Output:

    Gold: 100, level: 1
    Gold: 250, level: 2

**Common mistakes.**

- Writing `int gold = 250;` for the change. That declares `gold` a
  second time, and GCC stops with `redefinition of 'gold'`.
- Printing with the numbers typed in, `printf("Gold: 250, ...")`. The
  output looks right, but the program no longer shows the value of the
  variable.

## Problem 2 — Choose the types

**Problem.** Pick a type for each of five values and print them.

**How to think about it.** Ask what each value is:

- `32` students: a count, a whole number, so `int`.
- `1.65` metres: has a decimal point, so `double`.
- the letter C: one character, so `char`, written `'C'` with single
  quotes.
- `true`: a yes/no value, so `bool`, which needs `#include <stdbool.h>`.
- `40` seats that never change: an `int` with `const` in front. The name
  `SEATS` is already in capitals, as constants are.

Then choose the placeholder that matches each type: `%d`, `%.2f`, `%c`,
`%d` for the `bool`, and `%d`.

**Worked solution.**

```c
// Homework 11, problem 2 -- solution.
//
// Whole numbers are int, a decimal is double, one letter is char,
// true/false is bool (from stdbool.h). SEATS never changes, so it is
// const and written in capitals.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int students = 32;
    double height = 1.65;
    char row = 'C';
    bool locked = true;
    const int SEATS = 40;

    printf("Students: %d\n", students);
    printf("Height: %.2f\n", height);
    printf("Row: %c\n", row);
    printf("Locked: %d\n", locked);
    printf("Seats: %d\n", SEATS);
    return 0;
}
```

Output:

    Students: 32
    Height: 1.65
    Row: C
    Locked: 1
    Seats: 40

**Common mistakes.**

- `int height = 1.65;`. It compiles without a warning, and `height`
  holds `1`. Then `%.2f` with an `int` gets a format warning.
- `char row = "C";` with double quotes. `"C"` is a string, not a
  character, and GCC reports `initialization of 'char' from 'char *'`.
- Printing `height` with `%f`. It works, but prints `1.650000`.
- Forgetting `#include <stdbool.h>`. GCC stops with `unknown type name
  'bool'` and suggests the missing line.

## Problem 3 — Fix the errors

**Problem.** Make a broken file compile and print the expected output.

**How to think about it.** Compile, then read the first message. GCC
reports four errors and a warning:

    exercises/11/homework/03-fix-the-errors.c: In function 'main':
    exercises/11/homework/03-fix-the-errors.c:16:5: error: unknown type name 'bool'
       16 |     bool alive = true;
          |     ^~~~
    exercises/11/homework/03-fix-the-errors.c:12:1: note: 'bool' is defined in header '<stdbool.h>'; this is probably fixable by adding '#include <stdbool.h>'
       11 | #include <stdio.h>
      +++ |+#include <stdbool.h>
       12 | 
    exercises/11/homework/03-fix-the-errors.c:16:18: error: 'true' undeclared (first use in this function)
       16 |     bool alive = true;
          |                  ^~~~
    exercises/11/homework/03-fix-the-errors.c:16:18: note: 'true' is defined in header '<stdbool.h>'; this is probably fixable by adding '#include <stdbool.h>'
    exercises/11/homework/03-fix-the-errors.c:16:18: note: each undeclared identifier is reported only once for each function it appears in
    exercises/11/homework/03-fix-the-errors.c:18:12: error: assignment of read-only variable 'MAX_HP'
       18 |     MAX_HP = 120;
          |            ^
    exercises/11/homework/03-fix-the-errors.c:19:30: error: 'HP' undeclared (first use in this function); did you mean 'hp'?
       19 |     printf("HP: %d of %d\n", HP, MAX_HP);
          |                              ^~
          |                              hp
    exercises/11/homework/03-fix-the-errors.c:15:9: warning: unused variable 'hp' [-Wunused-variable]
       15 |     int hp = 80;
          |         ^~

Take them one at a time:

1. **`unknown type name 'bool'`** and **`'true' undeclared`** have one
   cause, and the note gives the fix: add `#include <stdbool.h>`.
2. **`assignment of read-only variable 'MAX_HP'`**: `MAX_HP` is `const`.
   The task says the maximum stays 100, so the assignment is the bug.
   Delete the line.
3. **`'HP' undeclared ... did you mean 'hp'?`**: names are case
   sensitive. The variable is `hp`.
4. **`unused variable 'hp'`** disappears with fix 3, because `hp` is now
   read.

**Worked solution.**

```c
// Homework 11, problem 3 -- solution.
//
// Fixes: added #include <stdbool.h> for bool, removed the assignment
// to the constant MAX_HP, and corrected HP to hp (names are case
// sensitive).

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    const int MAX_HP = 100;
    int hp = 80;
    bool alive = true;

    printf("HP: %d of %d\n", hp, MAX_HP);
    printf("Alive: %d\n", alive);
    return 0;
}
```

Output:

    HP: 80 of 100
    Alive: 1

**Common mistakes.**

- Removing `const` to silence the read-only error. The program then
  compiles but prints `HP: 80 of 120`, which is not the expected output.
  The error pointed at a real mistake; `const` did its job.
- Renaming the variable to `HP` instead of fixing the call. It compiles,
  but `HP` in capitals reads as a constant, and `hp` changes during a
  game.

## Challenge — Swap two variables

**Problem.** Exchange the values of `left` and `right`.

**How to think about it.** The obvious attempt does not work:

```c
left = right;    // left is 8, the 3 is gone
right = left;    // right gets 8 too
```

The first assignment overwrites the `3`, and nothing remembers it. Two
cups of different drinks cannot be swapped without a third cup. Save the
value of `left` in a third variable first, then overwrite `left`, then
copy the saved value into `right`. Trace it by hand as in Chapter 04:

| Step | `left` | `right` | `temp` |
|---|---|---|---|
| start | 3 | 8 | |
| `int temp = left;` | 3 | 8 | 3 |
| `left = right;` | 8 | 8 | 3 |
| `right = temp;` | 8 | 3 | 3 |

**Worked solution.**

```c
// Homework 11, challenge -- solution.
//
// left = right alone would lose the 3. So the 3 is saved in a third
// variable first, then copied into right at the end.

#include <stdio.h>

int main(void) {
    int left = 3;
    int right = 8;

    printf("Before: left = %d, right = %d\n", left, right);

    int temp = left;
    left = right;
    right = temp;

    printf("After:  left = %d, right = %d\n", left, right);
    return 0;
}
```

Output:

    Before: left = 3, right = 8
    After:  left = 8, right = 3

A variable can be declared in the middle of `main`, as `temp` is here,
as long as it comes before the line that uses it.

**Common mistakes.**

- The two-line version above, which prints `left = 8, right = 8`.
- Getting the order of the three lines wrong. Each line must copy a
  value that has not been overwritten yet. A trace table like the one
  above shows the problem at once.

## Done?

You can now store values, change them, and choose a type for each. The
next chapter, **Numbers and math**, computes with them: arithmetic,
division with whole numbers and decimals, the `math.h` functions, and
random numbers.
