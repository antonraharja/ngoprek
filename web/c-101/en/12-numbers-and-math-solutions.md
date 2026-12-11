# 12. Numbers and math — Homework solutions

The `.c` solution files are in `exercises/12/homework/solutions/`.

## Problem 1 — A wallet

**Problem.** Apply three changes to `gold` with compound assignment and
print it after each.

**How to think about it.** Each change is one line that updates `gold`,
followed by one `printf`. Finding 40 adds, so `+=`. Buying subtracts, so
`-=`. Doubling multiplies, so `*=`. Each line works on the value left by
the line before: 100, 140, 115, 230.

**Worked solution.**

```c
// Homework 12, problem 1 -- solution.
//
// Each compound assignment updates gold in place: gold += 40 is short
// for gold = gold + 40.

#include <stdio.h>

int main(void) {
    int gold = 100;

    printf("Start: %d\n", gold);

    gold += 40;
    printf("Found 40: %d\n", gold);

    gold -= 25;
    printf("Bought a sword: %d\n", gold);

    gold *= 2;
    printf("Doubled: %d\n", gold);
    return 0;
}
```

Output:

    Start: 100
    Found 40: 140
    Bought a sword: 115
    Doubled: 230

**Common mistakes.**

- `gold + 40;` without the `=`. It computes 140 and throws it away;
  `gold` stays 100. GCC warns `statement with no effect`.
- Writing `gold =+ 40;`. That is `gold = +40;`, which sets `gold` to 40.
  The `=` comes second: `+=`.

## Problem 2 — An average

**Problem.** Print the average of three `int` scores with two decimals.

**How to think about it.** The average is the sum divided by the count.
The sum, `7 + 8 + 8`, is `23`, an `int`. `23 / 3` with two `int` values
is `7`, and the `.67` is lost before anything is stored. Casting the
sum to `double` makes it a decimal division: `23.0 / 3` is `7.666...`,
which `%.2f` rounds to `7.67`.

**Worked solution.**

```c
// Homework 12, problem 2 -- solution.
//
// The sum of three ints is an int, and int / int drops the decimals.
// Casting the sum to double makes the division a decimal division.

#include <stdio.h>

int main(void) {
    int first = 7;
    int second = 8;
    int third = 8;

    printf("Scores: %d %d %d\n", first, second, third);

    int sum = first + second + third;
    double average = (double)sum / 3;
    printf("Average: %.2f\n", average);
    return 0;
}
```

Output:

    Scores: 7 8 8
    Average: 7.67

`sum / 3.0` works as well: one `double` value in the division is enough.

**Common mistakes.**

- `double average = sum / 3;`. Prints `7.00`. Storing the result in a
  `double` comes too late.
- `(double)(sum / 3)`. The brackets make the `int` division happen
  first, and the cast then converts `7` to `7.0`. Also `7.00`.
- `first + second + third / 3`. Without brackets only `third` is
  divided, because `/` comes before `+`. Using a `sum` variable, or
  brackets around the addition, avoids this.

## Problem 3 — Hours, minutes, seconds

**Problem.** Split 7384 seconds into hours, minutes and seconds.

**How to think about it.** An hour is 3600 seconds. `7384 / 3600` is
how many whole hours fit: `2`. `7384 % 3600` is what is left over after
those hours: `184` seconds. Split that the same way with 60: `184 / 60`
is `3` minutes, `184 % 60` is `4` seconds. Check: 2 * 3600 + 3 * 60 + 4
is 7384.

**Worked solution.**

```c
// Homework 12, problem 3 -- solution.
//
// 3600 seconds make an hour, 60 a minute. / gives how many whole
// hours fit; % gives what is left over, which is split again.

#include <stdio.h>

int main(void) {
    int total_seconds = 7384;

    printf("Total: %d\n", total_seconds);

    int hours = total_seconds / 3600;
    int rest = total_seconds % 3600;
    int minutes = rest / 60;
    int seconds = rest % 60;

    printf("%d s = %d h %d min %d s\n", total_seconds, hours, minutes, seconds);
    return 0;
}
```

Output:

    Total: 7384
    7384 s = 2 h 3 min 4 s

With `total_seconds = 3661` it prints `3661 s = 1 h 1 min 1 s`, and with
`59` it prints `59 s = 0 h 0 min 59 s`.

**Common mistakes.**

- `minutes = total_seconds / 60;`. That counts all the minutes, `123`,
  including those already counted as hours. Divide what is left after
  the hours, or use `total_seconds / 60 % 60`.
- Typing the answer, `printf("... 2 h 3 min 4 s\n")`. It matches the
  expected line, but stops being right as soon as `total_seconds`
  changes.

## Problem 4 — Roll two dice

**Problem.** Roll two dice and print both rolls and the total.

**How to think about it.** Three headers: `<stdio.h>` for `printf`,
`<stdlib.h>` for `rand` and `srand`, `<time.h>` for `time`. Seed once at
the start of `main`. Each die is its own `rand() % 6 + 1` call, stored in
its own variable, so the total is computed from the same two values that
were printed.

**Worked solution.**

```c
// Homework 12, problem 4 -- solution.
//
// srand runs once, at the start. Each die gets its own rand() call,
// so the two rolls are independent. rand() % 6 gives 0 to 5; + 1
// makes it 1 to 6.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand(time(NULL));

    int die1 = rand() % 6 + 1;
    int die2 = rand() % 6 + 1;

    printf("Die 1: %d\n", die1);
    printf("Die 2: %d\n", die2);
    printf("Total: %d\n", die1 + die2);
    return 0;
}
```

Output (one run):

    Die 1: 3
    Die 2: 1
    Total: 4

**Common mistakes.**

- `rand() % 6` without `+ 1`. The rolls are `0` to `5`. It looks random
  enough that the bug is easy to miss; a `0` is the giveaway.
- `int die1 = rand() % 6 + 1; int die2 = die1;`. Both dice always show
  the same number. Each die needs its own `rand()` call.
- Printing `rand() % 6 + 1 + rand() % 6 + 1` as the total. That rolls
  two new dice, so the total does not match the two rolls printed above
  it.
- Leaving out `srand`. The program prints the same rolls every run.

## Challenge — The hypotenuse

**Problem.** Compute the long side of a right triangle and print it with
two decimals and rounded to a whole number.

**How to think about it.** `a * a + b * b` is `25 + 49 = 74`, an `int`.
`sqrt` takes a `double`, and C converts the `int` automatically when it
calls a function from `<math.h>`. The result, `8.602...`, goes into a
`double` variable `c`. For the rounded value, `round(c)` gives `9.0`, a
`double`; the cast `(int)` makes it the `int` `9`. Remember `-lm` in the
compile command:

    gcc -std=c17 -Wall -Wextra -pedantic -o hypotenuse exercises/12/homework/05-hypotenuse.c -lm

**Worked solution.**

```c
// Homework 12, challenge -- solution.
//
// a * a + b * b is computed in int (74), then sqrt turns it into a
// double. round gives a double with nothing after the point (9.0),
// and the cast turns that into the int 9. Compile with -lm at the
// end, as in the starter.

#include <math.h>
#include <stdio.h>

int main(void) {
    int a = 5;
    int b = 7;

    printf("a = %d, b = %d\n", a, b);

    double c = sqrt(a * a + b * b);
    int c_rounded = (int)round(c);

    printf("c = %.2f\n", c);
    printf("c rounded = %d\n", c_rounded);
    return 0;
}
```

Output:

    a = 5, b = 7
    c = 8.60
    c rounded = 9

`pow(a, 2) + pow(b, 2)` also works in place of `a * a + b * b`. For a
square, plain multiplication is shorter and exact.

**Common mistakes.**

- `(int)c` instead of `(int)round(c)`. The cast cuts off the decimals
  and gives `8`.
- Printing `round(c)` with `%d`. `round` returns a `double`, and GCC
  warns `format '%d' expects argument of type 'int', but argument 2 has
  type 'double'`.
- `a ^ 2 + b ^ 2`. `^` is not a power operator. GCC warns `suggest
  parentheses around arithmetic in operand of '^'`, which does not point
  at the real problem, and the result is wrong.
- Forgetting `-lm`. The build fails with ``undefined reference to
  `sqrt'``, and the same for `round`. Here `sqrt` works on the variables
  `a` and `b`, so GCC cannot compute it while compiling, and the program
  needs the math library.

## Done?

You can now compute with whole numbers and decimals, convert between
them, use the math library, and roll dice. The next chapter,
**Characters and strings**, turns to text: what a `char` really is, and
how C stores a string in memory.
