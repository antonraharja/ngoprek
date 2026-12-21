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
will overwrite them. A failed `>>` stores 0 by itself, so the starting
value only matters when `std::cin` has already failed before this read.
Then `>>` does nothing at all, and the variable keeps its starting value
instead of garbage.

**A wrong attempt.** The same program with `int` sizes, from
`exercises/08/10-rectangle-int.cpp`, with `4.5` typed as the width.

Input:

```text
4.5
```

Output:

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
  `>>` lines uses the starting values, 0 and 0. The starting value of
  `area` is calculated once, at that moment, and does not follow later
  changes to `width` and `height`, as Chapter 5 showed.

## Problem 2 — Skipped question

**How to think about it.** The newline after the age is still waiting,
and `getline` takes it as an empty line. Skip it with `std::ws`.

First run the original and watch what happens, with `16` typed as the
age.

Input:

```text
16
```

Output:

    Age: 16
    City: 16, from

The program ended right after the age. `City: ` was printed, but the
answer was already decided: an empty line. The buffer table in the
chapter shows the same steps with `1999`. Then the fix:

```cpp
std::getline(std::cin >> std::ws, city);
```

Input:

```text
16
Banda Aceh
```

Output:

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

**How to think about it.** Calculate in cents, then turn each amount
into text with two digits after the dot, and put that text in a column.
Two columns: 12 wide to the left, 10 wide to the right. The line of
dashes is an empty string filled up with `-` to 22, the total width.

2 noodles at 1250 cents are 2500 cents. `2500 / 100` is 25, the whole
part, and `2500 % 100` is 0, the cents, as in Chapter 6. Printed with
`{}.{:02}`, the cents always get two digits, so 0 becomes `00` and the
text is `25.00`. Chapter 6 left exactly this gap open: without the
`:02`, 5 cents would print as `.5`.

Plan the widths from the longest value in each column. The longest
label is `Iced tea x1`, 11 characters, so 12 leaves at least one space.
The largest amount is the total, 33.50, which is 5 characters. 10 gives
room for larger totals. 12 + 10 = 22 is the width of the ruler line.

```cpp
int noodle_price = 1250;
int tea_price = 850;
int noodle_count = 2;
int tea_count = 1;

int noodles = noodle_count * noodle_price;
int tea = tea_count * tea_price;
int total = noodles + tea;

std::string noodles_label = std::format("Noodles x{}", noodle_count);
std::string tea_label = std::format("Iced tea x{}", tea_count);

std::string noodles_amount = std::format("{}.{:02}", noodles / 100, noodles % 100);
std::string tea_amount = std::format("{}.{:02}", tea / 100, tea % 100);
std::string total_amount = std::format("{}.{:02}", total / 100, total % 100);

std::cout << std::format("{:<12}{:>10}\n", noodles_label, noodles_amount);
std::cout << std::format("{:<12}{:>10}\n", tea_label, tea_amount);
std::cout << std::format("{:-<22}\n", "");
std::cout << std::format("{:<12}{:>10}\n", "Total", total_amount);
```

This is the two-step formatting from the chapter: first build a piece
of text, then put the whole piece into a column. The amounts are
calculated from the prices and the counts, so a change in either
changes the total too. The labels use the counts as well, so the `2`
is written only once. The ruler is `std::format("{:-<22}", "")`: an
empty value, left-aligned in 22 characters, with `-` as the fill.

**A wrong attempt.** The cents without `:02`, from
`exercises/08/13-receipt-no-zero.cpp`:

```cpp
std::string noodles_amount = std::format("{}.{}", noodles / 100, noodles % 100);
```

Output:

    [      25.0]
    [      8.50]
    [     33.50]

2500 % 100 is 0, and `{}` prints it as one digit, so 25.00 becomes
`25.0`. The other two amounts happen to have two-digit cents and look
right. That is why the test values should include a whole amount.

**Common mistakes.**

- Storing the prices as `double`s, such as `12.5`. For these prices the
  result looks the same, but the habit from Chapter 6 is that money
  that must add up exactly is kept in whole cents.
- Typing `25.00` and `33.50` as text. The receipt looks right, but the
  program does no calculation, and a price change would not show up.
- Different widths on different lines, so the total does not line up
  with the amounts above it.
- Writing `2` in the label and again in the calculation. When the
  count changes, one of them is easily forgotten.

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

Input:

```text
31.5
```

Output:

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
  as in Problem 1, and `celsius` is 31. `celsius * 9 / 5` is now a
  division of two `int`s: 279 / 5 gives 55, so Fahrenheit is 87.0, not
  the 87.8 that 31 degrees should give. (The Celsius line also needs a
  new pattern, because `.1f` does not compile for an `int`.)
- `{:>8.1}` without the `f`. That means one *significant* digit, so
  31.5 is shown as `3e+01`. With two digits the mistake hides better.
  From `exercises/08/11-receipt-no-f.cpp`, which prints 25.0, 33.5 and
  33.5 again with `{:10.2}`, `{:10.2}` and `{:10.2f}`:

      [        25]
      [        34]
      [     33.50]

  The first two look like whole numbers. Without a type letter, the
  precision counts all digits, before and after the dot. With `f`, it
  counts only the digits after the dot.
