# 08. Input and formatted output — Homework solutions

The solution files are in `exercises/08/homework/solutions/`.

## Problem 1 — Rectangle

**How to think about it.** Input, work, output. The sizes may have
decimals, so both are `double`.

Most programs in this part have that shape. First read every value,
then calculate, then print. Keeping the three steps apart makes each
one easy to check. The formulas are: area = width × height, perimeter =
2 × (width + height).

```cpp
double width = 0;
double height = 0;

std::cout << "Width: ";
std::cin >> width;
std::cout << "Height: ";
std::cin >> height;

std::cout << "Area: " << width * height << "\n";
std::cout << "Perimeter: " << 2 * (width + height) << "\n";
```

Both variables start at 0, as Chapter 5 recommends, even though `>>`
will overwrite them. If a read fails, the variable has a known value
instead of garbage.

**A wrong attempt.** The same program with `int` sizes, from
`exercises/08/10-rectangle-int.cpp`, with `4.5` typed as the width:

    Width: 4.5
    Height: Area: 0
    Perimeter: 8

The program did not wait for the height. `>>` for an `int` read `4` and
stopped at the dot, which cannot be part of an `int`. `.5` stayed in the
buffer. The next `>>` found `.5`, which does not start with a digit, so
the read failed and `height` became 0. The area is 4 × 0 and the
perimeter 2 × (4 + 0). The cause is in the first line, and the symptom
in the second.

**Common mistakes.**

- Using `int`. Typing `4.5` then stores 4 and leaves `.5` behind, which
  breaks the next read.
- `2 * width + height` without parentheses. For 4.5 and 2 that gives
  11 instead of 13, because `*` is done before `+`.
- Calculating before reading: `double area = width * height;` above the
  `>>` lines uses the starting values, 0 and 0. An assignment calculates
  once, at that moment, as Chapter 5 showed.

## Problem 2 — Skipped question

**How to think about it.** The newline after the age is still waiting,
and `getline` takes it as an empty line. Skip it with `std::ws`.

First run the original and watch what happens. With `16` typed as the
age:

    Age: 16
    City: 16, from

The program ended right after the age. `City: ` was printed, but the
answer was already decided: an empty line. The buffer table in the
chapter shows the same steps with `1999`. Then the fix:

```cpp
std::getline(std::cin >> std::ws, city);
```

    Age: 16
    City: Banda Aceh
    16, from Banda Aceh

`std::cin >> std::ws` removes the newline that was left behind. The
buffer is then empty, so `getline` waits, and it reads the whole line,
space included.

**Common mistakes.**

- Replacing `getline` with `std::cin >> city`. It waits, but reads only
  `Banda`.

## Problem 3 — Receipt

**How to think about it.** Two columns: 12 wide to the left, 10 wide to
the right with two decimals. The line of dashes is an empty string
filled up with `-` to 22, the total width.

Plan the widths from the longest value in each column. The longest
label is `Iced tea x1`, 11 characters, so 12 leaves at least one space.
The largest amount is the total, 33.50, which is 5 characters. 10 gives
room for larger totals. 12 + 10 = 22 is the width of the ruler line.

```cpp
double noodles = 2 * 12.5;
double tea = 8.5;

std::cout << std::format("{:<12}{:>10.2f}\n", "Noodles x2", noodles);
std::cout << std::format("{:<12}{:>10.2f}\n", "Iced tea x1", tea);
std::cout << std::format("{:-<22}\n", "");
std::cout << std::format("{:<12}{:>10.2f}\n", "Total", noodles + tea);
```

The amounts are calculated from the prices, so a change in a price
changes the total too. The ruler is `std::format("{:-<22}", "")`: an
empty value, left-aligned in 22 characters, with `-` as the fill.

**Common mistakes.**

- `{:10.2}` without the `f`. That means two *significant* digits, so 25
  is fine but 33.5 becomes 34. From `exercises/08/11-receipt-no-f.cpp`:

```
[        25]
[        34]
[     33.50]
```

  The first two look like whole numbers. Without a type letter, the
  precision counts all digits, before and after the dot. With `f`, it
  counts only the digits after the dot. This mistake hides well, because
  some values look right.

- Typing `25.00` and `33.50` as text. The receipt looks right, but the
  program does no calculation, and a price change would not show up.
- Different widths on different lines, so the total does not line up
  with the amounts above it.

## Challenge — Temperature

**How to think about it.** Work out both results first, then print three
lines with the same pattern.

Before writing the code, check the formulas with a value you know.
Water boils at 100 °C, which is 212 °F: 100 × 9 / 5 + 32 = 180 + 32 =
212. For the example in the problem, 31.5 × 9 / 5 + 32 = 88.7 and
31.5 + 273.15 = 304.65. The expected output shows 304.6, not 304.7. The
`double` that is stored is slightly below 304.65, as Chapter 6
explained, so rounding to one decimal goes down. Your hand calculation
and the program can differ in the last digit for this reason.

```cpp
double celsius = 0;
std::cout << "Celsius: ";
std::cin >> celsius;

double fahrenheit = celsius * 9 / 5 + 32;
double kelvin = celsius + 273.15;

std::cout << std::format("{:<12}{:>8.1f}\n", "Celsius", celsius);
std::cout << std::format("{:<12}{:>8.1f}\n", "Fahrenheit", fahrenheit);
std::cout << std::format("{:<12}{:>8.1f}\n", "Kelvin", kelvin);
```

The three output lines use one pattern, `{:<12}{:>8.1f}`. Only the label
and the value change, so the lines are guaranteed to line up.

**A wrong attempt.** Copying the formula as "Celsius times 9/5" with
the fraction in parentheses. From
`exercises/08/12-temperature-int-division.cpp`, which prints both
versions:

```cpp
double wrong = celsius * (9 / 5) + 32;
double right = celsius * 9 / 5 + 32;
```

    Celsius: 31.5
    wrong 63.5, right 88.7

`(9 / 5)` is worked out first, with two `int`s, which gives 1. So the
wrong formula is `celsius * 1 + 32`. Without the parentheses, the
operators go from left to right: `celsius * 9` is a `double`, and that
`double` divided by 5 keeps its decimals.

**Common mistakes.**

- `celsius * (9 / 5) + 32`. The part in parentheses is a whole-number
  division and gives 1. `celsius * 9 / 5` is safe, because `celsius * 9`
  is already a `double`.
- Reading the temperature into an `int`. Then `31.5` stops at the dot,
  as in Problem 1, and the result is for 31 degrees.
