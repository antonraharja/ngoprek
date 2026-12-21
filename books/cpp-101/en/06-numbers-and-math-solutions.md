# 06. Numbers and math — Homework solutions

The solution files are in `exercises/06/homework/solutions/`.

## Problem 1 — Minutes

**How to think about it.** How many whole hours fit? That is `/`. What
is left over? That is `%`.

```cpp
constexpr int minutes_per_hour = 60;
int total_minutes = 135;

int hours = total_minutes / minutes_per_hour;
int minutes = total_minutes % minutes_per_hour;

std::cout << hours << " h " << minutes << " min\n";
```

Test it with 59, 60 and 0 as well. Values at the edges are where
mistakes show up.

## Problem 2 — Percent

**How to think about it.** Trace the original. `correct / questions` is
17 / 20, which is 0 in whole numbers. Then 0 * 100 is 0.

Multiply first, so the division happens on a large number:

```cpp
int percent = correct * 100 / questions;
```

1700 / 20 is 85.

**Common mistakes.**

- Changing `percent` to `double`. The whole-number division still
  happens first.

Using `static_cast<double>(correct) / questions * 100` is also correct,
if you want decimals in the result.

## Problem 3 — Last digits

**How to think about it.** `code % 10` gives the last digit. `code /=
10` removes it. Then repeat.

```cpp
int code = 4827;

std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
code /= 10;
std::cout << code % 10 << "\n";
return 0;
```

The same two lines appear again and again. Chapter 10 replaces them with
a loop, which also handles numbers of any length.

## Challenge — Change

**How to think about it.** Start with the largest note. `/` tells how
many fit, `%` tells what remains. Continue with the remainder.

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

Check it: 50000 + 20000 + 10000 + 5000 + 2000 + 500 = 87500.
