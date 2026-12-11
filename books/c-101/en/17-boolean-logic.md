# 17. Boolean logic in depth

Chapter 16 asked one question per condition. Real decisions often need
several: *is the level high enough **and** does the player have the
key?* This chapter joins conditions with `&&`, `||` and `!`, and looks
at what C counts as true.

## Three logical operators

| Operator | Name | True when                       |
|----------|------|---------------------------------|
| `&&`     | and  | **both** sides are true         |
| `\|\|`   | or   | **at least one** side is true   |
| `!`      | not  | its one operand is false        |

The level gate from the Chapter 16 homework needed an `if` inside an
`if`. With `&&` the main question fits in one condition:

```c
int level = 12;
bool has_key = true;

if (level >= 10 && has_key) {
    puts("You can enter the dungeon.");
}
if (level < 10 || !has_key) {
    puts("You are blocked.");
}
```

Output:

    You can enter the dungeon.

Read `&&` as "and", `||` as "or", and `!has_key` as "not has key". The
`|` key is usually above Enter, typed with Shift.

`&&` and `||` are written double. A single `&` or `|` is a different
operator that works on the bits of a number, which this book does not
use. With `bool` values it often gives the same answer by accident,
which makes the typo hard to spot.

## Truth tables

There are only four combinations of two true/false values, so the whole
behaviour of the operators fits in one table. This is
`exercises/17/01-truth-table.c`:

```c
bool t = true;
bool f = false;

puts("a  b  a&&b  a||b  !a");
printf("%d  %d  %d     %d     %d\n", t, t, t && t, t || t, !t);
printf("%d  %d  %d     %d     %d\n", t, f, t && f, t || f, !t);
printf("%d  %d  %d     %d     %d\n", f, t, f && t, f || t, !f);
printf("%d  %d  %d     %d     %d\n", f, f, f && f, f || f, !f);
```

Output:

    a  b  a&&b  a||b  !a
    1  1  1     1     0
    1  0  0     1     0
    0  1  0     1     1
    0  0  0     0     1

Two rows to remember: `&&` is 1 only in the first row, and `||` is 0
only in the last row. `!` turns 1 into 0 and 0 into 1. Like the
comparisons, the three operators give an `int`, `1` or `0`.

## Any nonzero value is true

In C a condition is a number. `0` means false, and **every other
value** means true: `1`, `3`, `-20`, all of them. `<stdbool.h>` defines
`true` as `1` and `false` as `0`, but `if` does not need a `bool`.
`exercises/17/02-nonzero.c`:

```c
int lives = 3;
int gold = 0;
int debt = -20;

if (lives) {
    puts("lives is not zero: true");
}
if (gold) {
    puts("gold is not zero: true");
} else {
    puts("gold is zero: false");
}
if (debt) {
    puts("debt is not zero: true");
}

printf("!lives = %d\n", !lives);
printf("!gold  = %d\n", !gold);

bool has_gold = gold;
bool in_debt = debt;
printf("has_gold = %d, in_debt = %d\n", has_gold, in_debt);
```

Output:

    lives is not zero: true
    gold is zero: false
    debt is not zero: true
    !lives = 0
    !gold  = 1
    has_gold = 0, in_debt = 1

The last line shows a property of `bool`: storing any nonzero value in
it stores `1`. That is why Chapter 13 put the results of `isdigit` and
the other `<ctype.h>` tests into a `bool` before printing them. Those
functions promise only "nonzero" for yes, not `1`; with glibc,
`isdigit('7')` gives 2048. In a condition you can use them directly:

```c
char c = '7';
if (isdigit(c)) {
    puts("a digit");
}
```

This rule explains three things seen so far:

- `if (lives = 0)` from Chapter 16 is false, because the assignment's
  value is 0.
- `if (strcmp(a, b))` is true when the strings **differ**, because
  `strcmp` returns nonzero then. Write `strcmp(a, b) == 0` or
  `strcmp(a, b) != 0`; both say what they test.
- `if (has_key)` needs no comparison, because a `bool` is already 0 or 1.

Writing `if (lives)` for `if (lives != 0)` is common in C code you will
read. This book writes the comparison for numbers and leaves it off for
`bool` variables, so the condition reads as a question either way.

## Named conditions with `bool`

A condition is a value, so it can be stored. A `bool` with a good name
turns a long condition into a short, readable `if`.
`exercises/17/03-named-conditions.c`:

```c
int level = 12;
bool has_key = true;
bool is_night = false;

bool can_enter = level >= 10 && has_key;
bool needs_torch = is_night || level < 5;

if (can_enter) {
    puts("You can enter the dungeon.");
}
if (!needs_torch) {
    puts("No torch needed.");
}
printf("can_enter = %d, needs_torch = %d\n", can_enter, needs_torch);
```

Output:

    You can enter the dungeon.
    No torch needed.
    can_enter = 1, needs_torch = 0

No parentheses are needed in `level >= 10 && has_key`: comparisons are
done before `&&` and `||`, the way `*` is done before `+`. Name `bool`
variables so they read as a yes/no question or statement: `can_enter`,
`has_key`, `is_night`.

## Short-circuit evaluation

`&&` and `||` work out the left side first, and stop as soon as the
answer is certain:

- `a && b`: if `a` is false, the answer is false, and `b` is **never
  evaluated**.
- `a || b`: if `a` is true, the answer is true, and `b` is never
  evaluated.

This is called **short-circuit evaluation**. It lets the left side
*guard* the right side. `exercises/17/04-short-circuit.c`:

```c
char line[50] = "";
int total = 0;
int count = 0;

printf("Total and count: ");
fgets(line, sizeof line, stdin);

if (sscanf(line, "%d %d", &total, &count) != 2) {
    puts("Please type two whole numbers, such as 90 3.");
} else if (count != 0 && total / count > 20) {
    printf("High average: %d\n", total / count);
} else {
    puts("No high average.");
}
```

    Total and count: 90 3
    High average: 30

    Total and count: 90 0
    No high average.

With `90 0`, `count != 0` is false, so `&&` never works out
`total / count`, and the division by zero never happens. Swap the two
sides, `total / count > 20 && count != 0`, and the division runs first:
the program stops at it with `Floating point exception`, as in
Chapter 16, without printing anything more.

The order of `&&` and `||` is therefore part of the meaning, not only of
the style. Put the check that makes the rest safe on the left.

::: try-this
Open `exercises/17/04-short-circuit.c`. Run it with `90 3` and `90 0`.
Then swap the two sides of `&&`, compile, and run it with `90 0` again.
Put them back afterwards.
:::

`sscanf` in Chapter 16 relied on the same rule, in an `else if` chain
instead of `&&`: each test ran only when the one before it had passed.

## Precedence and parentheses

The order, from first to last:

1. `!`
2. `<`, `>`, `<=`, `>=`
3. `==`, `!=`
4. `&&`
5. `||`

Two consequences cause bugs.

**`&&` goes before `||`.** `a || b && c` means `a || (b && c)`. GCC
warns when the two are mixed without parentheses: `suggest parentheses
around '&&' within '||'`. Write the parentheses you mean.
`exercises/17/07-precedence.c` shows that the grouping changes the
answer:

```c
printf("t || (f && f) = %d\n", t || (f && f));
printf("(t || f) && f = %d\n", (t || f) && f);
```

Output:

    t || (f && f) = 1
    (t || f) && f = 0

**`!` goes before comparisons.** `!lives == target` means
`(!lives) == target`: first `!lives`, which is 0 or 1, then the
comparison. That is almost never what was meant. GCC warns:
`logical not is only applied to the left hand side of comparison`. To
negate the comparison, put it in parentheses, `!(lives == target)`, or
better, use the opposite operator: `lives != target`.

## Ranges

"Between 1 and 10" is two comparisons joined with `&&`:

```c
bool inside = x >= 1 && x <= 10;
```

"Outside 1 to 10" is either too small or too big, so `||`:

```c
bool outside = x < 1 || x > 10;
```

Write the range with the variable on the left of both comparisons, or
in the order of a number line, `1 <= x && x <= 10`. Both are common.

### `1 <= x <= 10` compiles, and is wrong

In mathematics, `1 ≤ x ≤ 10` is a range. In C,
`exercises/17/06-chained-compare.c` writes it that way:

```c
if (1 <= x <= 10) {
    printf("%d is in range.\n", x);
} else {
    printf("%d is out of range.\n", x);
}
```

It compiles, with two warnings:

    exercises/17/06-chained-compare.c: In function 'main':
    exercises/17/06-chained-compare.c:18:16: warning: comparison of constant '10' with boolean expression is always true [-Wbool-compare]
       18 |     if (1 <= x <= 10) {
          |                ^~
    exercises/17/06-chained-compare.c:18:11: warning: comparisons like 'X<=Y<=Z' do not have their mathematical meaning [-Wparentheses]
       18 |     if (1 <= x <= 10) {
          |         ~~^~~~

C reads it from left to right as `(1 <= x) <= 10`. `1 <= x` gives `0`
or `1`, and both are `<= 10`. So the condition is always true, as the
first warning says:

    A number from 1 to 10: 50
    50 is in range.

    A number from 1 to 10: -3
    -3 is in range.

::: try-this
Compile `exercises/17/06-chained-compare.c` and read both warnings. Run
it with `50`. Then write the condition as `x >= 1 && x <= 10` and run it
with `0`, `1`, `10` and `11`.
:::

## De Morgan's laws

A condition with `!` around a group can be rewritten without it. The
two rules are called **De Morgan's laws**:

- `!(a && b)` is the same as `!a || !b`
- `!(a || b)` is the same as `!a && !b`

In words: to negate a group, negate each part and swap `&&` with `||`.
"Not (rich and famous)" is "not rich, or not famous".

The negation of a comparison is the opposite comparison:

| Comparison | Its negation |
|------------|--------------|
| `x == y`   | `x != y`     |
| `x < y`    | `x >= y`     |
| `x > y`    | `x <= y`     |

So "not inside 1 to 10" becomes the "outside" condition from above.
`exercises/17/05-range.c` computes both:

```c
bool inside = x >= 1 && x <= 10;
bool outside_not = !(x >= 1 && x <= 10);
bool outside_or = x < 1 || x > 10;
```

    A number from 1 to 10: 5
    inside:  1
    !(x >= 1 && x <= 10): 0
    x < 1 || x > 10:      0

    A number from 1 to 10: 11
    inside:  0
    !(x >= 1 && x <= 10): 1
    x < 1 || x > 10:      1

The two versions always agree. Use whichever reads more naturally; a
condition without `!(...)` is usually easier to check.

A common slip is to negate only half: `!(x >= 1 && x <= 10)` rewritten
as `x < 1 && x > 10`, with `&&` kept. No number is both below 1 and
above 10, so that condition is always false.

::: try-this
Run `exercises/17/05-range.c` with `0`, `1`, `10` and `11`. Then add a
line that prints `x < 1 && x > 10` and check that it is `0` for every
number you try.
:::

## Homework

Homework files are in `exercises/17/homework/`. Problems 1, 2, 4 and the
Challenge compile, run and print a placeholder line, which you replace
with your own code. Problem 3 is a working program to rewrite.

::: homework
### Problem 1 — Ticket price

Open `exercises/17/homework/01-ticket-price.c`. Read an age with
`fgets` and `sscanf`. If there was no number, or the age is below 0 or
above 130, print `That is not an age.` Children under 12 and adults of
65 or older pay 5, everyone else 10:

    Age: 8
    Ticket: 5

Join the conditions with `||`, so each message appears in the code only
once.

### Problem 2 — Leap year

Open `exercises/17/homework/02-leap-year.c`. A year is a leap year when
it divides by 4, except years that divide by 100, which are leap years
only when they also divide by 400. Store the answer in a `bool` named
`is_leap`, using one expression, then print `2024 is a leap year.` or
`1900 is not a leap year.` Try 2024, 2023, 1900 and 2000.

### Problem 3 — Without the outer not

Open `exercises/17/homework/03-without-not.c`. Two conditions have the
form `!( ... )`. Rewrite each without the outer `!`, using De Morgan's
laws. The output must stay the same for every value of the variables at
the top.

### Problem 4 — Login

Open `exercises/17/homework/04-login.c`. Read a name and a password.
Print `Name is empty.` if nothing was typed for the name,
`Welcome, keiko.` if the name is `keiko` and the password is
`swordfish`, and `Wrong name or password.` otherwise. Check name and
password in one condition with `&&`.

### Challenge — Triangle

Open `exercises/17/homework/05-triangle.c`. Read three whole side
lengths from one line. If they cannot form a triangle (a side that is
not positive, or two sides together not longer than the third), print
`Not a triangle.` Otherwise print whether it is equilateral, isosceles
or scalene. Store each rule in a `bool` with a good name:

    Three sides: 5 5 8
    Isosceles: two sides are equal.
:::

Stuck or finished? Open the
[homework solutions page](17-boolean-logic-solutions.html).
