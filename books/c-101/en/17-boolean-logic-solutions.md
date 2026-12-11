# 17. Boolean logic in depth — Homework solutions

The `.c` solution files are in `exercises/17/homework/solutions/`.

## Problem 1 — Ticket price

**Problem.** Read an age, reject impossible input, and charge 5 or 10.

**How to think about it.** Collect the cases by message. "That is not
an age" has three causes: no number, below 0, above 130. Any one of them
is enough, so `||` joins them. The cheap ticket has two causes, under
12 or 65 and over, joined with `||` again. Everything else pays 10.

Put the `sscanf` call first in the first condition. If it found no
number, `!= 1` is true, `||` has its answer, and the two age tests are
skipped: they would test an `age` that was never read.

**Worked solution.**

```c
// Homework 17, problem 1 -- solution.
//
// The first condition joins three reasons to reject the input with ||.
// sscanf comes first: if it found no number, || stops there and the
// two age tests are skipped. The second condition joins the two
// cheap groups.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int age = 0;

    printf("Age: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d", &age) != 1 || age < 0 || age > 130) {
        puts("That is not an age.");
    } else if (age < 12 || age >= 65) {
        puts("Ticket: 5");
    } else {
        puts("Ticket: 10");
    }
    return 0;
}
```

    Age: 8
    Ticket: 5

    Age: 64
    Ticket: 10

    Age: 65
    Ticket: 5

    Age: 200
    That is not an age.

**Common mistakes.**

- `age < 12 && age >= 65`. No age is both, so everyone pays 10.
- `age > 65` instead of `age >= 65`. A 65-year-old then pays 10. Test
  the boundaries: 11, 12, 64, 65.
- `age < 0 || > 130`. Each side of `||` must be a whole condition; GCC
  stops with `expected expression before '>' token`.

## Problem 2 — Leap year

**Problem.** One expression that says whether a year is a leap year.

**How to think about it.** Split the rule into its two ways to be a leap
year:

- divides by 4 **and** does not divide by 100, or
- divides by 400.

"Divides by" is `year % 4 == 0`; "does not divide by" is
`year % 100 != 0`. The first way is an `&&` group, the second a single
test, and `||` joins them. `&&` is done first anyway, but GCC warns about
`&&` inside `||` without parentheses, and the parentheses show the two
groups.

Check the result against the four test years: 2024 (by 4, not by 100:
leap), 2023 (not by 4: not leap), 1900 (by 100, not by 400: not leap),
2000 (by 400: leap).

**Worked solution.**

```c
// Homework 17, problem 2 -- solution.
//
// "Divides by 4 but not by 100" is one group, joined with &&.
// "Divides by 400" is the other. Either is enough, so || joins
// them. The parentheses are not needed, because && goes first, but
// they show the two groups and keep GCC from warning.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Year: ");
    fgets(line, sizeof line, stdin);
    int year = atoi(line);

    bool is_leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;

    if (is_leap) {
        printf("%d is a leap year.\n", year);
    } else {
        printf("%d is not a leap year.\n", year);
    }
    return 0;
}
```

    Year: 2024
    2024 is a leap year.

    Year: 1900
    1900 is not a leap year.

    Year: 2000
    2000 is a leap year.

**Common mistakes.**

- `year % 4 == 0 && year % 100 != 0 && year % 400 == 0`. A year that
  divides by 400 also divides by 100, so the middle test fails: no year
  is a leap year.
- `year % 4 == 0 || year % 400 == 0`. The exception for 100 is lost,
  and 1900 counts as a leap year.
- `year / 4 == 0`. `/` gives the quotient, `%` the remainder; "divides
  by" means the remainder is 0.

## Problem 3 — Without the outer not

**Problem.** Rewrite `!(hp > 0 && has_shield)` and
`!(day == 6 || day == 7)` without the outer `!`.

**How to think about it.** Apply De Morgan step by step: negate each
part, then swap the operator.

1. `!(hp > 0 && has_shield)` becomes `!(hp > 0) || !has_shield`. The
   negation of `hp > 0` is `hp <= 0`, so: `hp <= 0 || !has_shield`.
   "Vulnerable when out of health or without a shield."
2. `!(day == 6 || day == 7)` becomes `!(day == 6) && !(day == 7)`,
   which is `day != 6 && day != 7`. "A working day is neither Saturday
   nor Sunday."

To check, try each combination: `hp` at `0` and `5`, `has_shield`
`true` and `false`, `day` at `3`, `6` and `7`, and compare with the
original program.

**Worked solution.**

```c
// Homework 17, problem 3 -- solution.
//
// De Morgan: !(a && b) is !a || !b, and !(a || b) is !a && !b.
// The ! of a comparison is the opposite comparison: !(hp > 0) is
// hp <= 0, and !(day == 6) is day != 6. A bool takes a plain !.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int hp = 0;
    bool has_shield = true;
    int day = 3;    // 1 is Monday, 7 is Sunday

    if (hp <= 0 || !has_shield) {
        puts("Vulnerable.");
    } else {
        puts("Protected.");
    }

    if (day != 6 && day != 7) {
        puts("Working day.");
    } else {
        puts("Weekend.");
    }
    return 0;
}
```

With the values in the file, both versions print:

    Vulnerable.
    Working day.

**Common mistakes.**

- `day != 6 || day != 7`. Every day differs from at least one of 6 and
  7, so this is always true, and Saturday becomes a working day.
- Negating `hp > 0` as `hp < 0`. The opposite of "greater than" is
  "less than or equal": with `hp` at `0`, `hp < 0` is false and the
  player counts as protected.
- Removing the `!` without changing anything else. That swaps the two
  messages.

## Problem 4 — Login

**Problem.** Read a name and a password; check both in one condition.

**How to think about it.** Three messages, checked in order:

1. An empty name. After `strcspn`, an empty answer is the string `""`,
   whose first character is the `'\0'`. So `name[0] == '\0'` tests for
   it without calling a function. (`strcmp(name, "") == 0` works too.)
2. Both name and password right: two `strcmp(...) == 0` tests joined
   with `&&`.
3. Anything else.

The message for step 3 does not say which part was wrong. A login that
says "wrong password" tells someone guessing that the name exists.

**Worked solution.**

```c
// Homework 17, problem 4 -- solution.
//
// An empty string has '\0' as its first character, so name[0] == '\0'
// tests for it. Both strcmp calls must give 0, so && joins them.
// When the name is wrong, && skips the second strcmp.

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";
    char password[50] = "";

    printf("Name:     ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Password: ");
    fgets(password, sizeof password, stdin);
    password[strcspn(password, "\n")] = '\0';

    if (name[0] == '\0') {
        puts("Name is empty.");
    } else if (strcmp(name, "keiko") == 0 && strcmp(password, "swordfish") == 0) {
        printf("Welcome, %s.\n", name);
    } else {
        puts("Wrong name or password.");
    }
    return 0;
}
```

    Name:     keiko
    Password: swordfish
    Welcome, keiko.

    Name:     Keiko
    Password: swordfish
    Wrong name or password.

**Common mistakes.**

- `if (strcmp(name, "keiko") && strcmp(password, "swordfish"))`
  without `== 0`. Each `strcmp` is nonzero when the strings *differ*, so
  this is true only when both are wrong.
- `name == ""`. GCC warns `comparison with string literal results in
  unspecified behavior`, and the test is never true.
- Testing the empty name last. An empty name is not `keiko`, so the
  chain stops at `Wrong name or password.` first.

## Challenge — Triangle

**Problem.** Read three sides; reject impossible ones; name the kind of
triangle.

**How to think about it.** Write each rule as a `bool`:

- `all_positive`: `a > 0 && b > 0 && c > 0`. A chain of `&&` is true only
  when every part is.
- `sides_fit`: every pair together is longer than the third side:
  `a + b > c && a + c > b && b + c > a`. With `1 2 3`, `1 + 2` is not
  longer than `3`, so the "triangle" is flat.
- `all_equal`: `a == b && b == c`. Two comparisons are enough: if `a`
  equals `b` and `b` equals `c`, then `a` equals `c`.
- `two_equal`: `a == b || b == c || a == c`.

Then order the chain. Reject first: `!all_positive || !sides_fit`. Then
equilateral before isosceles, because three equal sides also make
`two_equal` true. Scalene is what is left.

**Worked solution.**

```c
// Homework 17, challenge -- solution.
//
// Each rule gets a bool with a name, so the if chain at the end reads
// like the task. The checks for "equilateral" come before "isosceles",
// because three equal sides also have two equal sides.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int a = 0;
    int b = 0;
    int c = 0;

    printf("Three sides: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d %d %d", &a, &b, &c) != 3) {
        puts("Type three whole numbers, such as 3 4 5.");
    } else {
        bool all_positive = a > 0 && b > 0 && c > 0;
        bool sides_fit = a + b > c && a + c > b && b + c > a;
        bool all_equal = a == b && b == c;
        bool two_equal = a == b || b == c || a == c;

        if (!all_positive || !sides_fit) {
            puts("Not a triangle.");
        } else if (all_equal) {
            puts("Equilateral: all three sides are equal.");
        } else if (two_equal) {
            puts("Isosceles: two sides are equal.");
        } else {
            puts("Scalene: no sides are equal.");
        }
    }
    return 0;
}
```

    Three sides: 3 4 5
    Scalene: no sides are equal.

    Three sides: 2 2 2
    Equilateral: all three sides are equal.

    Three sides: 1 2 3
    Not a triangle.

    Three sides: 3 4
    Type three whole numbers, such as 3 4 5.

**Common mistakes.**

- `a == b == c`. Like `1 <= x <= 10`, it compiles, with the warning
  `suggest parentheses around comparison in operand of '=='`. `a == b`
  gives 0 or 1, which is then compared with `c`. `2 2 2` is then not
  equilateral, because `1 == 2` is false.
- Testing `two_equal` before `all_equal`. `2 2 2` then prints
  `Isosceles`.
- Checking only `a + b > c`. `1 10 2` passes that test and is not a
  triangle.

## Done?

Move on to [Chapter 18 — Loops](18-loops.html), where the program can
repeat a question until the answer is valid.
