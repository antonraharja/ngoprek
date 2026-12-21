# 06. Numbers and math

C++ calculates with the usual operators, but division and the size of
numbers have rules you need to know.

Most of these rules come from the hardware. A processor has separate
instructions for whole numbers and for decimal numbers, and it stores
each in a fixed number of bytes. C++ gives you direct access to those
instructions, which makes it fast. The price is that you have to know
what they do at the edges: when a division has a remainder, when a
number gets too large, and when a decimal cannot be stored exactly.

The ideas you need for the rest of the book are: the operators and
their order, whole-number division and `static_cast`, what `%` is good
for, the short forms such as `+=`, the functions of `<cmath>`, and the
limits of `int` and `double`. A few paragraphs only explain where a
rule comes from: the bits (the 0s and 1s a number is stored as) behind
`^`, behind the largest `int` and
behind the error in a `double`, and what the optimiser does with an
overflow. They are marked; skip them on a first reading if the chapter
feels like a lot. The homework does not need them.

## Operators

From `exercises/06/01-arithmetic.cpp`:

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

### Order and signs

Operators on the same level are worked out from left to right. From
`exercises/06/05-order-and-signs.cpp`:

```cpp
std::cout << 10 - 4 - 3 << "\n";
std::cout << 100 / 10 / 2 << "\n";
std::cout << 2 * 3 % 4 << "\n";
std::cout << -7 / 2 << "\n";
std::cout << -7 % 2 << "\n";
std::cout << 7 % -2 << "\n";
```

Output:

    3
    5
    2
    -3
    -1
    1

| Expression | Worked out as | Result |
|---|---|---|
| `10 - 4 - 3` | `(10 - 4) - 3` | 3 |
| `100 / 10 / 2` | `(100 / 10) / 2` | 5 |
| `2 * 3 % 4` | `(2 * 3) % 4` | 2 |
| `-7 / 2` | -3.5, cut off towards zero | -3 |
| `-7 % 2` | -7 - (-3 * 2) | -1 |
| `7 % -2` | 7 - (-3 * -2) | 1 |

The last three rows matter. Whole-number division cuts towards zero, as
the conversion from `double` to `int` did in Chapter 5. The remainder
then has the same sign as the number on the left. So for a negative odd
number, `n % 2` is -1, not 1. A check such as "`n % 2` is 1" misses
the negative odd numbers. "`n % 2` is not 0" works for all of them.

## Integer division

The fourth line printed `3`, not `3.5`. When both sides are whole
numbers, the result is a whole number and the rest is thrown away. If
either side is a `double`, the result is a `double`.

The compiler decides this by looking only at the types of the two
values next to the `/`. It does not look at where the result goes. Each
operator is worked out on its own, one step at a time.

This is the most common number bug in C++. From
`exercises/06/02-average.cpp`:

```cpp
int total = 250;
int count = 3;

double wrong = total / count;
double right = static_cast<double>(total) / count;

std::cout << "wrong: " << wrong << "\n";
std::cout << "right: " << right << "\n";
```

Output:

    wrong: 83
    right: 83.3333

`wrong` is a `double`, but that does not help. `total / count` is worked
out first, with two `int`s, and the damage is done before the result is
stored.

| Step | Types | Value |
|---|---|---|
| `total / count` | `int / int` | 83, the .333 is thrown away |
| store in `double wrong` | `int` to `double` | 83.0, printed as 83 |

`static_cast<double>(total)` makes a `double` with the value of `total`.
The division then keeps its decimals. `static_cast<int>(x)` goes the
other way and cuts off the decimals.

### Where the cast goes

The cast has to change a value **before** the division. From
`exercises/06/06-cast-placement.cpp`:

```cpp
std::cout << static_cast<double>(total / count) << "\n";
std::cout << static_cast<double>(total) / count << "\n";
std::cout << total / 3.0 << "\n";
std::cout << static_cast<int>(83.9) << "\n";
```

Output:

    83
    83.3333
    83.3333
    83

- The first line converts the result of `total / count`. By then it is
  already 83, and converting 83 to a `double` gives 83.
- The second line converts `total` first. A `double` divided by an `int`
  is a `double` division.
- The third line uses `3.0`. A number written with a decimal point is a
  `double`, so this is also a `double` division. It only works when the
  number is written in the code. For a variable, use the cast.
- The last line cuts 83.9 to 83. It does not round.

::: note
In older code you will see `(double)total`. That is the cast from the C
language. It does the same here, but it can also do conversions that
`static_cast` refuses, and it is hard to search for. This book uses
`static_cast`.
:::

### Dividing by zero

From `exercises/06/15-divide-by-zero.cpp`:

```cpp
double cost = 120.0;
double nobody = 0.0;
std::cout << "120.0 / 0.0 = " << cost / nobody << "\n";

int total = 120;
int people = 0;
int share = total / people;
std::cout << "120 / 0 = " << share << "\n";
```

Output:

    120.0 / 0.0 = inf
    Floating point exception (core dumped)

- A `double` divided by zero gives `inf`, for infinity, and the program
  goes on. A negative number gives `-inf`, and `0.0 / 0.0` gives `nan`,
  "not a number", which g++ on Linux prints as `-nan`. Every later
  calculation with such a value gives `inf` or `nan` again, so the
  wrong value reaches the output.
- A whole-number division by zero is undefined behaviour, like the
  overflow later in this chapter. On Linux the program usually stops,
  as here, and the last line never prints. The message comes from the
  shell. Despite its name, it is what Linux reports for a whole-number
  division error. `%` by zero is the same.

When the zero is written in the code, as in `7 / 0`, g++ warns with
`division by zero [-Wdiv-by-zero]`. Most of the time the zero comes from
input, and then nothing warns you. Chapter 9 shows how to check a value
before dividing by it.

## What % is good for

- `n % 2` is 0 for even numbers.
- `n % 10` is the last digit, and `n / 10` removes the last digit.
- `seconds / 60` and `seconds % 60` split seconds into minutes and the
  seconds left over.
- `(hour + 5) % 24` wraps around, like a clock.

From `exercises/06/07-remainder-uses.cpp`:

```cpp
int number = 17;
std::cout << "17 % 2 = " << number % 2 << " (odd)\n";

int year = 2024;
std::cout << "last digit of 2024: " << year % 10 << "\n";
std::cout << "without it: " << year / 10 << "\n";

int seconds = 200;
std::cout << seconds / 60 << " min " << seconds % 60 << " s\n";

int hour = 22;
int later = (hour + 5) % 24;
std::cout << "5 hours after 22:00 is " << later << ":00\n";
```

Output:

    17 % 2 = 1 (odd)
    last digit of 2024: 4
    without it: 202
    3 min 20 s
    5 hours after 22:00 is 3:00

The idea behind all of them is the same. `/` answers "how many whole
groups fit?", and `%` answers "what is left over?". 200 seconds are 3
groups of 60, with 20 left over. 27 hours are 1 whole day, with 3 hours
left over, which is why 22:00 plus 5 hours is 3:00.

`%` only works with whole numbers. `7.5 % 2` is a compile error.
`<cmath>` has `std::fmod` for the remainder of `double`s.

## Short forms

| Short | Long |
|---|---|
| `score += 10;` | `score = score + 10;` |
| `score -= 10;` | `score = score - 10;` |
| `score *= 2;` | `score = score * 2;` |
| `++score;` | `score = score + 1;` |
| `--score;` | `score = score - 1;` |

`/=` and `%=` exist as well.

The short forms do not make the program faster. They make it shorter,
and they name the variable only once, so you cannot accidentally write
`score = scroe + 10` with a different variable on the right.

`++` and `--` can be written before or after the name. On a line of
their own, `++score;` and `score++;` do the same. The difference shows
when the result is used. From `exercises/06/08-increment.cpp`:

```cpp
int a = 5;
int b = a++;
std::cout << "a " << a << ", b " << b << "\n";

int c = 5;
int d = ++c;
std::cout << "c " << c << ", d " << d << "\n";

int score = 10;
score += 5;
score *= 2;
score -= 1;
score /= 2;
std::cout << "score " << score << "\n";
```

Output:

    a 6, b 5
    c 6, d 6
    score 14

`a++` gives the old value, 5, and then increases `a`. `++c` increases
`c` first and gives the new value. Mixing `++` into a longer expression
makes code hard to read, so this book only writes `++x` as a statement
of its own.

The last lines apply four short forms in a row. Follow the
value of `score`: 10, then 15, then 30, then 29, and `29 / 2` is 14 in
whole numbers.

## Math functions

`<cmath>` has the functions of a scientific calculator, and `<numbers>`
has constants such as pi. From `exercises/06/03-cmath.cpp`:

```cpp
double radius = 2.5;
std::cout << "area: " << std::numbers::pi * std::pow(radius, 2) << "\n";
std::cout << "sqrt: " << std::sqrt(2.0) << "\n";
std::cout << "round: " << std::round(2.6) << "\n";
std::cout << "floor: " << std::floor(2.6) << "\n";
std::cout << "abs: " << std::abs(-7) << "\n";
```

Output:

    area: 19.635
    sqrt: 1.41421
    round: 3
    floor: 2
    abs: 7

| Function | Gives | Example |
|---|---|---|
| `std::sqrt(x)` | square root | `std::sqrt(9.0)` is 3 |
| `std::pow(x, y)` | x to the power y | `std::pow(2, 10)` is 1024 |
| `std::abs(x)` | the value without its sign | `std::abs(-7)` is 7 |
| `std::round(x)` | nearest whole number | `std::round(2.5)` is 3 |
| `std::floor(x)` | whole number below | `std::floor(2.6)` is 2 |
| `std::ceil(x)` | whole number above | `std::ceil(2.1)` is 3 |
| `std::trunc(x)` | decimals cut off | `std::trunc(-2.6)` is -2 |
| `std::numbers::pi` | pi, 3.14159... | |

These functions take and give `double`s. `std::abs` is the exception:
it keeps the type it is given, so `std::abs(-7)` is the `int` 7.
`std::round(2.6)` is the
`double` 3.0, not the `int` 3. To store it in an `int`, cast it:
`static_cast<int>(std::round(x))`.

### Rounding in four directions

The four rounding functions agree on positive numbers that are not
halfway, and differ on the rest. From `exercises/06/09-rounding.cpp`:

    value  round  floor  ceil  trunc
     2.4   2      2      3     2
     2.5   3      2      3     2
    -2.5  -3     -3     -2    -2
    two decimals: 12.35

- `std::round` goes to the nearest whole number. Halfway values go away
  from zero, so 2.5 becomes 3 and -2.5 becomes -3.
- `std::floor` always goes down. For -2.5, down is -3.
- `std::ceil` always goes up. Use it when you need "enough": 10 people
  in cars of 4 need `std::ceil(10 / 4.0)`, which is 3 cars.
- `std::trunc` cuts off the decimals, like `static_cast<int>`.

To round to two decimals, multiply by 100, round, and divide again. The
last line of the file does that with 12.3456. Chapter 8 shows how to
round only when printing, which is usually what you want.

### There is no power operator

C++ has no power operator. `x ^ 2` compiles for whole numbers, but it
does something unrelated with the bits of the number (a bit is a single
0 or 1; Chapter 5 counts them). Write `x * x` or
`std::pow(x, 2)`. From `exercises/06/10-caret.cpp`:

    x ^ 2:          7
    x * x:          25
    std::pow(x, 2): 25

*Detail; you can skip this paragraph on a first reading.* `^` is the
"exclusive or" of the bits. Binary writes a number with only the digits
0 and 1, and each place is worth twice the place to its right: 101 is
4 + 0 + 1 = 5, and 010 is 2. `^` compares the two numbers place by
place and gives 1 where exactly one of them has a 1. So 101 ^ 010 is
111, which is 4 + 2 + 1 = 7. The compiler gives no warning,
because the expression is valid. It just means something else.

## Limits

From `exercises/06/04-limits.cpp`:

```cpp
std::cout << "largest int: " << std::numeric_limits<int>::max() << "\n";

std::int64_t people = 8'000'000'000;
std::cout << "people: " << people << "\n";

double sum = 0.1 + 0.2;
std::cout << std::boolalpha << "0.1 + 0.2 == 0.3: " << (sum == 0.3) << "\n";
```

Output:

    largest int: 2147483647
    people: 8000000000
    0.1 + 0.2 == 0.3: false

`==` asks whether two values are equal. It is two equals signs: a
single `=` is the assignment from Chapter 5. The answer is a `bool`, so
with `std::boolalpha` it prints as `true` or `false`. Chapter 7 compares
strings with it, and Chapter 9 shows all the comparisons.

**An `int` has a largest value**, about 2.1 billion on the systems this
book uses. Going past it is called **overflow**. For `int` that is
undefined behaviour, so the result cannot be trusted. For larger numbers
use `std::int64_t` from `<cstdint>`, which goes up to about 9
quintillion (a 9 followed by 18 zeros). The `'` marks in `8'000'000'000`
only help the reader.

*Detail; you can skip this paragraph on a first reading.* Where does
2.1 billion come from? An `int` has 32 bits. One of them is
used for the sign, which leaves 31 for the value, and 2 to the power 31
is 2,147,483,648. Since 0 needs one of those values too, the largest
`int` is 2,147,483,647. `std::int64_t` has 64 bits, so its limit is 2 to
the power 63, minus 1.

| Type | Bytes | Range, roughly | Use for |
|---|---|---|---|
| `int` | 4 | -2.1 billion to 2.1 billion | counts, scores, most whole numbers |
| `std::int64_t` | 8 | -9.2 quintillion to 9.2 quintillion | populations, money in small units, milliseconds |
| `double` | 8 | up to about 10 to the power 308, with 15 to 16 significant digits | measurements, averages, anything with decimals |

When the compiler can see an overflow, it warns.
`exercises/06/11-overflow-warning.cpp` prints `2147483647 + 1`:

    exercises/06/11-overflow-warning.cpp: In function ‘int main()’:
    exercises/06/11-overflow-warning.cpp:10:29: warning: integer overflow in expression of type ‘int’ results in ‘-2147483648’ [-Woverflow]
       10 |     std::cout << 2147483647 + 1 << "\n";
          |                  ~~~~~~~~~~~^~~

The value it mentions, -2147483648, is what the processor would give:
the number wraps around to the most negative `int`. But the standard
does not promise that. Most overflows happen with values the compiler
cannot see, such as input, and then there is no warning. The only real
protection is to choose a type that is large enough.

*Detail; you can skip this paragraph on a first reading.* Because
overflow is undefined, the compiler may assume it never happens and
optimise the program on that basis. So with optimisation on, a
calculation that overflows can give results that make no sense at all.

**A `double` is not exact.** It has about 16 significant digits and
cannot store 0.1 exactly, just as you cannot write 1/3 exactly in
decimals. So `0.1 + 0.2` is not exactly `0.3`. Two habits follow:

- Do not compare `double`s with `==`.
- Store money that must add up exactly, such as the prices and the
  total on a receipt, as a whole number of the smallest unit: rupiah,
  or cents. A `double` is fine for an estimate that is only rounded
  when printed, such as the fuel cost per person in the project at the
  end of this part.

### Seeing the error in a double

`std::cout` normally prints 6 significant digits, which hides the
error. `std::setprecision(17)` from `<iomanip>` shows more. From
`exercises/06/12-precision.cpp`:

```cpp
std::cout << 0.1 << "\n";
std::cout << std::setprecision(17) << 0.1 << "\n";
std::cout << 0.1 + 0.2 << "\n";

double big = 10'000'000'000'000'000.0;
std::cout << std::boolalpha << "big + 1 == big: " << (big + 1 == big) << "\n";

int price_cents = 1999;
int count = 3;
int total_cents = price_cents * count;
std::cout << "total: " << total_cents / 100 << "." << total_cents % 100 << "\n";
```

Output:

    0.1
    0.10000000000000001
    0.30000000000000004
    big + 1 == big: true
    total: 59.97

The fourth line shows the limit of about 16 significant digits. 10
quadrillion has 17 digits. Adding 1 would change the 17th digit, which
a `double` does not keep, so `big + 1` is the same number as `big`.

*Detail; you can skip this paragraph on a first reading.* A `double`
stores numbers in binary. In binary, 1/10 has a part that repeats
forever, like 1/3 = 0.333... in decimal. The `double` keeps the first
53 binary digits and drops the rest, so the stored value is very close
to 0.1, but not equal. The tiny errors in 0.1 and 0.2 add up, and the
sum lands next to 0.3 instead of on it.

For money, the last lines keep cents in an `int`. 1999 cents
times 3 is exactly 5997 cents. `/ 100` gives the 59 and `% 100` the 97.
One gap remains: 5 cents would print as `.5` instead of `.05`.
Chapter 8 shows how to print a number with a fixed number of digits.

::: try-this
In `exercises/06/11-overflow-warning.cpp`, store 2147483647 in an `int`
variable first, and print the variable plus 1. Compile it. Does g++
still warn? This is what "values it cannot see" means: the overflow is
still there, but nobody tells you.
:::

::: try-this
In `exercises/06/12-precision.cpp`, change `big` to
`1'000'000'000'000'000.0`, one digit shorter. Is `big + 1 == big` still
true? What does that tell you about the number of digits a `double`
keeps?
:::

::: try-this
Work out `-17 / 5` and `-17 % 5` on paper, using "cut off towards zero".
Then check your answers by adding them to
`exercises/06/05-order-and-signs.cpp`.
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

Open `exercises/06/homework/04-change.cpp`. A customer gets 87500 rupiah
back. The notes and coins are 50000, 20000, 10000, 5000, 2000, 1000 and
500. Print how many of each to give, using as few as possible.
:::

Stuck or finished? Open the
[homework solutions page](06-numbers-and-math-solutions.html).
