# 06. Numbers and math

C++ calculates with the usual operators, but division and the size of
numbers have rules you need to know.

## Operators

```cpp
std::cout << 7 + 2 << "\n";
std::cout << 7 - 2 << "\n";
std::cout << 7 * 2 << "\n";
std::cout << 7 / 2 << "\n";
std::cout << 7 % 2 << "\n";
std::cout << 7.0 / 2 << "\n";
std::cout << 2 + 3 * 4 << "\n";
std::cout << (2 + 3) * 4 << "\n";
```

Output:

    9
    5
    14
    3
    1
    3.5
    14
    20

- `*` is multiplication and `/` is division.
- `%` is the **remainder** after a whole-number division, also called
  *modulo*. 7 divided by 2 is 3, remainder 1.
- `*`, `/` and `%` are done before `+` and `-`. Use parentheses when the
  order is not obvious.

## Integer division

The fourth line printed `3`, not `3.5`. When both sides are whole
numbers, the result is a whole number and the rest is thrown away. If
either side is a `double`, the result is a `double`.

This is the most common number bug in C++. From
`exercises/06/02-average.cpp`:

```cpp
int total = 250;
int count = 3;

double wrong = total / count;
double right = static_cast<double>(total) / count;
```

    wrong: 83
    right: 83.3333

`wrong` is a `double`, but that does not help. `total / count` is worked
out first, with two `int`s, and the damage is done before the result is
stored.

`static_cast<double>(total)` makes a `double` with the value of `total`.
The division then keeps its decimals. `static_cast<int>(x)` goes the
other way and cuts off the decimals.

## What % is good for

- `n % 2` is 0 for even numbers.
- `n % 10` is the last digit, and `n / 10` removes the last digit.
- `seconds / 60` and `seconds % 60` split seconds into minutes and the
  seconds left over.

## Short forms

| Short | Long |
|---|---|
| `score += 10;` | `score = score + 10;` |
| `score -= 10;` | `score = score - 10;` |
| `score *= 2;` | `score = score * 2;` |
| `++score;` | `score = score + 1;` |
| `--score;` | `score = score - 1;` |

`/=` and `%=` exist as well.

## Math functions

`<cmath>` has the functions of a scientific calculator, and `<numbers>`
has constants such as pi:

```cpp
double radius = 2.5;
std::cout << "area: " << std::numbers::pi * std::pow(radius, 2) << "\n";
std::cout << "sqrt: " << std::sqrt(2.0) << "\n";
std::cout << "round: " << std::round(2.6) << "\n";
std::cout << "floor: " << std::floor(2.6) << "\n";
std::cout << "abs: " << std::abs(-7) << "\n";
```

    area: 19.635
    sqrt: 1.41421
    round: 3
    floor: 2
    abs: 7

C++ has no power operator. `x ^ 2` compiles for whole numbers, but it
does something unrelated with the bits of the number. Write `x * x` or
`std::pow(x, 2)`.

## Limits

```cpp
std::cout << "largest int: " << std::numeric_limits<int>::max() << "\n";

std::int64_t people = 8'000'000'000;
std::cout << "people: " << people << "\n";

double sum = 0.1 + 0.2;
std::cout << std::boolalpha << "0.1 + 0.2 == 0.3: " << (sum == 0.3) << "\n";
```

    largest int: 2147483647
    people: 8000000000
    0.1 + 0.2 == 0.3: false

**An `int` has a largest value**, about 2.1 billion on the systems this
book uses. Going past it is called **overflow**. For `int` that is
undefined behaviour, so the result cannot be trusted. For larger numbers
use `std::int64_t` from `<cstdint>`, which goes up to about 9
quintillion (a 9 followed by 18 zeros). The `'` marks in `8'000'000'000`
only help the reader.

**A `double` is not exact.** It has about 16 significant digits and
cannot store 0.1 exactly, just as you cannot write 1/3 exactly in
decimals. So `0.1 + 0.2` is not exactly `0.3`. Two habits follow:

- Do not compare `double`s with `==`.
- Store money as a whole number of the smallest unit, such as rupiah or
  cents.

::: try-this
Put `2147483647 + 1` in a `std::cout` statement and compile it. The
compiler can see this overflow and warns you. Most overflows happen with
values it cannot see.
:::

## Homework

::: homework
### Problem 1 — Minutes

Open `exercises/06/homework/01-minutes.cpp`. Turn 135 minutes into
`2 h 15 min`. It must work for any number of minutes.

### Problem 2 — Percent

Open `exercises/06/homework/02-percent.cpp`. 17 correct answers out of
20 should be 85%, but the program prints 0%. Explain why and fix it.

### Problem 3 — Last digits

Open `exercises/06/homework/03-last-digits.cpp`. Print the digits of
4827 on separate lines, starting with the last: 7, 2, 8, 4.

### Challenge — Change

Open `exercises/06/homework/04-change.cpp`. A customer gets 87500 back.
Print how many of each note and coin to give, using as few as possible.
:::

Stuck or finished? Open the
[homework solutions page](06-numbers-and-math-solutions.html).
