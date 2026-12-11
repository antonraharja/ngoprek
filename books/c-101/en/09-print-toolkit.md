# 09. The print toolkit

Since Chapter 07, `printf` and `puts` have been your window into a running
program. So far you have given them plain text. `printf` can do much more:
it fills in values, lines up columns, and prints characters you cannot type
directly into a string. This chapter collects the tricks you use from here
on.

Short examples show only the lines that go inside `main`. A complete
program still needs `#include <stdio.h>`, `int main(void)`, the braces and
`return 0;` around them.

## `puts` and `printf` again

Two differences between them matter.

- `puts` prints its text and then **always** adds a new line.
- `printf` prints exactly what you give it, nothing more. A new line
  appears only if you write `\n`.

So a line can be built from several `printf` calls:

```c
printf("Loading");
printf("... done\n");
```

Output:

    Loading... done

Both calls land on the same line because the first did not end with `\n`.

## Placeholders: `%s` and `%d`

The `f` in `printf` stands for "formatted". The first argument is the
**format string**. It can contain **placeholders**, also called
*conversion specifiers*: a `%` followed by a letter. After the format
string come the values, separated by commas, and `printf` puts them in
place of the placeholders, in order.

- `%s` marks a place for a string.
- `%d` marks a place for a whole number.

```c
printf("%s has %d HP at level %d\n", "Keiko", 95, 7);
```

Output:

    Keiko has 95 HP at level 7

The first placeholder gets the first value, the second the second, and so
on. `"Keiko"` goes into `%s`, `95` into the first `%d`, `7` into the
second. Numbers are written without quotes: `95` is a number, `"95"` is a
string.

`printf` adds no spaces of its own. Every space, comma and word between the
placeholders is part of the format string, so you decide exactly what the
line looks like.

## Decimals: `%f` and `%.2f`

A number with a decimal point, such as `1.5`, uses `%f`. By default `%f`
prints six digits after the point. To choose the number of digits, put a
dot and a number between `%` and `f`:

```c
printf("%f\n", 1.5);
printf("%.2f\n", 1.5);
printf("%.1f\n", 3.14159);
printf("%.2f\n", 2.999);
```

Output:

    1.500000
    1.50
    3.1
    3.00

The value is **rounded** to the digits you ask for, so `2.999` with two
digits becomes `3.00`. `%.2f` is the one you use for prices.

## One character: `%c`

A single character is written between **single** quotes, `'A'`, and
printed with `%c`. Double quotes make a string, even if it holds only one
character.

```c
printf("Grade: %c%c\n", 'A', '+');
```

Output:

    Grade: A+

## A percent sign: `%%`

Because `%` starts a placeholder, a percent sign in the format string is
written as `%%`:

```c
printf("Progress: %d%%\n", 75);
```

Output:

    Progress: 75%

A single `%` in a format string is a mistake even when it looks harmless.
`printf("100% done\n")` reads `% d` as a placeholder (a space is allowed
between `%` and `d`), finds no value for it, and prints something like
`100 191075880one`. The number is whatever happened to be in memory. GCC
warns about it, as Chapter 10 shows. `puts("100% done")` has no problem,
because `puts` does not look for placeholders.

::: try-this
Open `exercises/09/01-placeholders.c`. It prints one line per placeholder
type. Compile and run it. Then change `%.2f` to `%.3f`, and `75` to
`100`, and run it again.
:::

## Escape sequences

Some characters cannot be typed directly into a string. A new line would
end the line of code, and a `"` would end the string. C writes them as a
**backslash** followed by a letter or symbol, called an **escape
sequence**:

| Write | You get |
|---|---|
| `\n` | a new line |
| `\t` | a tab |
| `\"` | a double quote |
| `\\` | one backslash |

```c
puts("She said \"hi\"");
puts("C:\\Users\\Keiko\\Documents");
```

Output:

    She said "hi"
    C:\Users\Keiko\Documents

Escape sequences belong to the string itself, not to `printf`, so they
work the same in `puts`. Windows paths are the common trap: Linux paths
use `/`, but every `\` in a Windows path has to be written `\\`.

A tab moves to the next **tab stop**, which in most terminals is every 8
columns. That lines things up only while every piece of text is shorter
than 8 characters:

```c
printf("Name\tLevel\n");
printf("Keiko\t7\n");
printf("Christopher\t12\n");
```

Output:

    Name    Level
    Keiko   7
    Christopher     12

`Christopher` is 11 characters, past the first tab stop, so its tab jumps
to the second one and the column breaks. Field widths, next, do not have
this problem.

## Field width and alignment

A number between `%` and the letter sets a **field width**: the least
number of characters the value takes up. A shorter value is padded with
spaces on the left, which **right-aligns** it. A `-` before the number
pads on the right instead, which **left-aligns** it. The square brackets
below are ordinary text, there only to show where the padding goes:

```c
printf("[%5d]\n", 42);
printf("[%-5d]\n", 42);
printf("[%8s]\n", "Keiko");
printf("[%-8s]\n", "Keiko");
printf("[%8.2f]\n", 3.5);
printf("[%3s]\n", "Amara");
```

Output:

    [   42]
    [42   ]
    [   Keiko]
    [Keiko   ]
    [    3.50]
    [Amara]

`%8.2f` combines both: 8 characters wide, two digits after the point. The
last line shows that the width is a minimum. A value longer than the
width is printed whole, never cut, and pushes the rest of the line to the
right.

## Building an aligned table

With widths, every row of a table can use the same format string. Text
columns are usually left-aligned and number columns right-aligned, so the
ones digits line up:

```c
printf("%-8s %5s %5s\n", "Name", "Level", "HP");
printf("%-8s %5d %5d\n", "Keiko", 7, 95);
printf("%-8s %5d %5d\n", "Bo", 12, 140);
printf("%-8s %5d %5d\n", "Amara", 3, 8);
```

Output:

    Name     Level    HP
    Keiko        7    95
    Bo          12   140
    Amara        3     8

The header row uses `%5s` where the data rows use `%5d`, so the header
words sit at the right edge of the same columns as the numbers. Pick each
width to fit the longest value in that column, header included.

::: try-this
Open `exercises/09/02-aligned-table.c`. Compile and run it. Then add a row
for a character named `Christopher` and watch the first column break.
Widen `%-8s` to `%-12s` in every row to fix it.
:::

## `puts` or `printf`: which to use?

Both are fine. A rough guide:

- **`puts`**: a fixed line of text that ends with a new line. Nothing to
  fill in, no `%` to worry about.
- **`printf`**: when the line has values to fill in, needs widths, or must
  not end with a new line.

```c
puts("Game over");               // Game over
printf("%s wins\n", "Keiko");    // Keiko wins
```

## A number is not its text

These two print the same thing, but they are not the same:

```c
printf("%d\n", 7);     // the number seven
printf("%s\n", "7");   // a string containing the character 7
```

Both display `7`, but one is a number and the other is text: different
*types*. The placeholder must match the type of the value. `%d` with a
string, or `%s` with a number, is a mistake. GCC warns about it when it
compiles, but it still builds the program, and the program prints a
wrong value or stops. Chapter 10 shows those warnings. You meet types
properly in Part 3.

## Homework

Homework files are in `exercises/09/homework/`. Each starter compiles and
runs as it is and prints a placeholder line. Replace that line with your
own code.

::: homework
### Problem 1 — A polished line

Open `exercises/09/homework/01-polished-line.c`. Print this exact line:

    Keiko has 95 HP at level 7

with **one** `printf` call, using `%s` and `%d` for `"Keiko"`, `95` and
`7`. The spacing must match exactly.

### Problem 2 — A price tag

Open `exercises/09/homework/02-price-tag.c`. Print this exact line:

    Coffee: 3.50 (10% off)

with one `printf` call, using placeholders for `"Coffee"`, `3.5` and `10`.

### Problem 3 — Quotes and backslashes

Open `exercises/09/homework/03-escapes.c`. Print these two lines exactly,
with one `puts` call per line:

    Keiko said "Windows reaches Ubuntu at \\wsl.localhost\Ubuntu"
    Done.

### Problem 4 — A stat table

Open `exercises/09/homework/04-stat-table.c`. Print a table with a header
row `Name`, `Attack`, `Defense` and these three rows:

| Name | Attack | Defense |
|---|---|---|
| Keiko | 12 | 8 |
| Bo | 7 | 15 |
| Amara | 20 | 3 |

Left-align the names in 8 characters and right-align the numbers in 7
characters, with one space between columns. One `printf` call per row.

### Challenge — Receipt

Open `exercises/09/homework/05-receipt.c`. Three items have prices: apple
costs 3.50, bread costs 2.25, milk costs 4.00. Print a receipt: one line
per item with the name left-aligned and the price right-aligned with two
digits after the point, a line of dashes, then a `Total` line in the same
format. Have C compute the total by writing `3.50 + 2.25 + 4.00` as the
argument; do not type the answer as a number.
:::

Stuck or finished? Open the
[homework solutions page](09-print-toolkit-solutions.html).
