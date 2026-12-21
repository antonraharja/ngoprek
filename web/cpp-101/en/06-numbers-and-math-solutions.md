# 06. Numbers and math — Homework solutions

The solution files are in `exercises/06/homework/solutions/`.

## Problem 1 — Minutes

**How to think about it.** How many whole hours fit? That is `/`. What
is left over? That is `%`.

135 minutes are 2 groups of 60 (120 minutes), with 15 left over. Those
two numbers are exactly `135 / 60` and `135 % 60`. Whenever you split an
amount into large units and a rest, this pair of operators does it.

```cpp
constexpr int minutes_per_hour = 60;
int total_minutes = 135;

int hours = total_minutes / minutes_per_hour;
int minutes = total_minutes % minutes_per_hour;

std::cout << hours << " h " << minutes << " min\n";
```

The 60 has a name, `minutes_per_hour`, so the two calculations explain
themselves.

Test it with 59, 60 and 0 as well. Values at the edges are where
mistakes show up. Work out what the program should print before you run
it:

| `total_minutes` | `/ 60` | `% 60` | Printed |
|---|---|---|---|
| 135 | 2 | 15 | `2 h 15 min` |
| 59 | 0 | 59 | `0 h 59 min` |
| 60 | 1 | 0 | `1 h 0 min` |
| 0 | 0 | 0 | `0 h 0 min` |

60 is the interesting one. It is exactly one hour, and the remainder is
0, not 60. If you get `0 h 60 min`, the calculation is wrong.

**Common mistakes.**

- `total_minutes / 60.0`. That is a `double` division and gives 2.25,
  which is not "2 hours and 15 minutes" but "2 and a quarter hours".
- Subtracting by hand: `minutes = total_minutes - 120`. It works only
  for 135.

## Problem 2 — Percent

**How to think about it.** Trace the original. `correct / questions` is
17 / 20, which is 0 in whole numbers. Then 0 * 100 is 0.

| Step | Value |
|---|---|
| `correct / questions` | 17 / 20 = 0, remainder thrown away |
| `0 * 100` | 0 |

The operators are worked out from left to right, so the division
happens first, while the number is still smaller than the one it is
divided by. Multiply first, so the division happens on a large number:

```cpp
int percent = correct * 100 / questions;
```

1700 / 20 is 85.

| Step | Value |
|---|---|
| `correct * 100` | 1700 |
| `1700 / questions` | 85 |

This works because 1700 divides by 20 without a remainder. With 17 out
of 30, the exact answer is 56.67, and the `int` version prints 56: the
decimals are still cut off, but at the end, where they matter least.

**A wrong attempt.** The obvious fix is to make the result a `double`.
From `exercises/06/13-percent-double.cpp`:

```cpp
double percent = correct / questions * 100;
```

Output:

    0%

Still 0. The right side is worked out with two `int`s, as before, and
only the finished 0 is converted to a `double`. This is the same trap as
`wrong` in the chapter's average example.

**Common mistakes.**

- Changing `percent` to `double`. The whole-number division still
  happens first.
- `correct * (100 / questions)`. The parentheses force `100 / 20`
  first, which is 5, and 17 * 5 is 85. That looks right, but only
  because 100 divides by 20. With 30 questions, `100 / 30` is 3, and the
  result is 51 instead of 56.

Using `static_cast<double>(correct) / questions * 100` is also correct,
if you want decimals in the result.

## Problem 3 — Last digits

**How to think about it.** `code % 10` gives the last digit. `code /=
10` removes it. Then repeat.

Dividing by 10 moves every digit one place to the right, and the last
digit falls off. The remainder of that division is exactly the digit
that fell off. Trace it:

| Step | `code` | `code % 10` printed |
|---|---|---|
| start | 4827 | 7 |
| `code /= 10` | 482 | 2 |
| `code /= 10` | 48 | 8 |
| `code /= 10` | 4 | 4 |

```cpp
int code = 4827;

std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
```

The same two lines appear again and again. Chapter 10 introduces
loops, which repeat lines like these, and Chapter 12 uses one to take a
number of any length apart digit by digit.

**Common mistakes.**

- `code / 10` without the `=`. It calculates the shorter number and
  throws it away, so `code` stays 4827 and every line prints 7.
- `code % 100` for the second digit. That gives 27, the last two digits
  together. Dividing first, then taking `% 10`, gives one digit at a
  time.

## Challenge — Change

**How to think about it.** Start with the largest note. `/` tells how
many fit, `%` tells what remains. Continue with the remainder.

This is what a cashier does: give as many of the largest note as
possible, then continue with what is still owed. For the rupiah notes
in this problem, that always gives the fewest pieces. (It does not work
for every set of values. With coins of 1, 3 and 4, an amount of 6 would
become 4 + 1 + 1, while 3 + 3 uses one coin fewer.)

```cpp
int change = 87500;

std::cout << "50000: " << change / 50000 << "\n";
change %= 50000;
std::cout << "20000: " << change / 20000 << "\n";
```

The rest of the file repeats the same step for each value. Output:

    50000: 1
    20000: 1
    10000: 1
    5000: 1
    2000: 1
    1000: 0
    500: 1

Trace the remainder after each note:

| Note | `change / note` | `change` after `%=` |
|---|---|---|
| 50000 | 1 | 37500 |
| 20000 | 1 | 17500 |
| 10000 | 1 | 7500 |
| 5000 | 1 | 2500 |
| 2000 | 1 | 500 |
| 1000 | 0 | 500 |
| 500 | 1 | 0 |

Check it: 50000 + 20000 + 10000 + 5000 + 2000 + 500 = 87500.

**A wrong attempt.** Dividing the original amount by every note, without
keeping the remainder. From `exercises/06/14-change-no-remainder.cpp`:

```cpp
std::cout << "50000: " << change / 50000 << "\n";
std::cout << "20000: " << change / 20000 << "\n";
std::cout << "10000: " << change / 10000 << "\n";
```

Output:

    50000: 1
    20000: 4
    10000: 8

Each line answers "how many of this note fit into 87500?", which is a
different question. The customer would get 1 + 4 + 8 notes, worth
50000 + 80000 + 80000 = 210000, far more than 87500. The `%=` after each line is what makes the next line work
on what is still owed.

**Common mistakes.**

- Forgetting the `%=` after one of the lines. The next line then counts
  notes for money that has already been paid.
- Going from the smallest note up. 87500 / 500 is 175 coins, and
  nothing is left for the larger notes.
