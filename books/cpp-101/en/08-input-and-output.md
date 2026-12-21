# 08. Input and formatted output

So far the values were typed into the code. This chapter reads them from
the keyboard, and then prints results in neat columns.

## Reading with std::cin

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name;
    int age = 0;

    std::cout << "Name: ";
    std::cin >> name;
    std::cout << "Age: ";
    std::cin >> age;

    std::cout << name << " will be " << age + 1 << " next year.\n";
    return 0;
}
```

Input:

```text
Keiko
16
```

Output:

    Name: Keiko
    Age: 16
    Keiko will be 17 next year.

`std::cin` is the standard input, normally the keyboard. `>>` reads a
value and stores it in the variable. The type of the variable decides
how the text is read: for an `int`, it expects digits.

`>>` skips spaces and newlines, then reads up to the next space. So it
reads one **word**. Typing `Keiko Tanaka` as the name would put `Keiko`
in `name` and leave `Tanaka` for the next question.

### Where the typed text waits

What you type does not go to the program letter by letter. The terminal
collects the line, so that you can still correct it with Backspace.
Only when you press **Enter** is the whole line handed to the program,
including the newline character that Enter produces. It goes into the
**input buffer**, a waiting area inside `std::cin`.

`>>` takes what it needs from the front of the buffer and leaves the
rest. If the buffer is empty, the program waits for the next line. This
explains most of the surprises with input:

- One line can answer several questions, because the second `>>` finds
  its text already waiting.
- Text left over after a `>>` stays for the next read, including the
  newline from Enter.

One `>>` after another reads several values. From
`exercises/08/05-two-values.cpp`, first with both numbers on one line,
then with Enter after each:

```cpp
std::cin >> width >> height;
```

Input:

```text
3 4
```

Output:

    Width and height: 3 4
    Area: 12

Input:

```text
3
4
```

Output:

    Width and height: 3
    4
    Area: 12

Both runs give the same result. `>>` does not care whether the values
were separated by a space or by Enter. In the second run, the program
waited for more input, because after `3` the buffer held only the
newline, and `>>` skips it.

::: note
The prompts end without `\n`, yet they appear before the program
waits. Output is usually collected and printed in larger pieces, but
`std::cin` makes sure that everything sent to `std::cout` is printed
before it waits for input. So a prompt always shows up in time.
:::

## Reading a whole line

`std::getline(std::cin, text)` reads everything up to **Enter**,
including spaces.

There is one trap when you mix it with `>>`. After `std::cin >> year`,
the newline from pressing Enter is still waiting. A `getline` right
after it finds that newline at once and returns an empty string.
`std::ws` skips the waiting white space. From
`exercises/08/02-getline.cpp`:

```cpp
int year = 0;
std::string title;

std::cout << "Year: ";
std::cin >> year;
std::cout << "Title: ";
std::getline(std::cin >> std::ws, title);

std::cout << title << " (" << year << ")\n";
```

Input:

```text
1999
The Iron Giant
```

Output:

    Year: 1999
    Title: The Iron Giant
    The Iron Giant (1999)

To see the trap, follow the buffer step by step for the same code
**without** `std::ws`, that is with `std::getline(std::cin, title)`.
`\n` stands for the newline from Enter:

| Step | Buffer before | Takes | Buffer after |
|---|---|---|---|
| you type `1999` and Enter | (empty) | | `1999\n` |
| `std::cin >> year` | `1999\n` | `1999` | `\n` |
| `std::getline(std::cin, title)` | `\n` | nothing, up to `\n` | (empty) |

Without `std::ws`, `getline` sees the newline first and stops there,
with an empty title. It does not wait, because from its point of view
the line was already complete. `std::cin >> std::ws` removes spaces and
newlines from the front of the buffer, and only then does `getline`
start. Now the buffer is empty, so it waits for you to type the title.

Why does `>>` leave the newline behind? It stops at the first character
that cannot belong to the value, and leaves that character for whoever
reads next. That is also what lets `3 4` answer two questions. `>>` on
its own never notices the leftover newline, because it skips white
space before reading. Only `getline` treats it as a line.

A simple rule: after a `>>`, write `std::getline(std::cin >> std::ws,
text)`.

| Read with | Reads | Stops at | Skips white space first |
|---|---|---|---|
| `std::cin >> word` | one word or number | the first space or newline | yes |
| `std::getline(std::cin, text)` | a whole line, spaces included | the newline, which is removed | no |
| `std::getline(std::cin >> std::ws, text)` | a whole line, spaces included | the newline, which is removed | yes |

One thing `std::ws` cannot do: read an empty line on purpose. It skips
empty lines too. In this book that is never needed.

## Formatting with std::format

Joining many pieces with `<<` gets hard to read. `std::format` builds a
string from a pattern. Each `{}` is filled with the next value. From
`exercises/08/03-format.cpp`:

```cpp
std::string item = "Noodles";
int count = 3;
double price = 12.5;

std::cout << std::format("{} x {} = {}\n", count, item, count * price);
std::cout << std::format("{:.2f}\n", count * price);
std::cout << std::format("[{:>10}]\n", item);
std::cout << std::format("[{:<10}]\n", item);
std::cout << std::format("[{:^10}]\n", item);
std::cout << std::format("[{:05}]\n", count);
```

Output:

    3 x Noodles = 37.5
    37.50
    [   Noodles]
    [Noodles   ]
    [ Noodles  ]
    [00003]

Inside the braces, after a colon, you can say how to show the value:

| Pattern | Meaning |
|---|---|
| `{:.2f}` | two digits after the decimal point |
| `{:>10}` | 10 wide, aligned right |
| `{:<10}` | 10 wide, aligned left |
| `{:^10}` | 10 wide, centred |
| `{:05}` | 5 wide, filled with zeros |
| `{:->10}` | 10 wide, filled with `-` |
| `{:>10.2f}` | width and decimals together |

The parts after the colon always come in the same order: the fill
character, the alignment, the sign (`{:+}`, shown below), a `0` to fill
with zeros, the width, then a dot and the precision, and last the type
letter such as `f`. Each part is optional. Read `{:->10.2f}`
as "fill with `-`, align right, 10 wide, 2 decimals, fixed-point".

The decimals are rounded, not cut off: `{:.2f}` shows 37.456 as
`37.46`, and 37.5 as `37.50`. The stored value does not change. Only
the text is rounded. This is usually the right place to round: keep the
full value for calculations, and round only what the reader sees.

`std::format` needs `#include <format>`. The compiler checks the pattern
against the values. That is why the pattern must be written in the code
as quoted text: a pattern stored in a `std::string` variable does not
compile. A wrong one is a compile error, although a long and
confusing one. If you get pages of errors that mention `format`, check
your braces first.

For example, `exercises/08/08-format-error.cpp` has three `{}` but only
two values (shortened):

    exercises/08/08-format-error.cpp: In function ‘int main()’:
    exercises/08/08-format-error.cpp:11:30: error: call to consteval function ‘std::basic_format_string<...
       11 |     std::cout << std::format("{} x {} = {}\n", 3, 12.5);
          |                              ^~~~~~~~~~~~~~~~
    In file included from exercises/08/08-format-error.cpp:7:
    exercises/08/08-format-error.cpp:11:30:   in ‘constexpr’ expansion of ‘std::basic_format_string<char...
    /usr/include/c++/15/format:4810:19:   in ‘constexpr’ expansion of ‘__scanner.std::__format::_Checkin...
    /usr/include/c++/15/format:4504:30:   in ‘constexpr’ expansion of ‘((std::__format::_Scanner<char>*)...
    /usr/include/c++/15/format:4537:28:   in ‘constexpr’ expansion of ‘((std::__format::_Scanner<char>*)...
    /usr/include/c++/15/format:313:56: error: call to non-‘constexpr’ function ‘void std::__format::__in...
      313 |             __format::__invalid_arg_id_in_format_string();

The long lines are cut off at `...`. Most of this is about the inside of
the library, and two lines matter. The first error names your line, 11,
and points at the pattern. In full it ends with "is not a constant
expression", which is how g++ reports that the check of the pattern
failed. Further down, the name of a function in the library says what
was wrong: `invalid_arg_id_in_format_string`, a brace that refers to a
value that does not exist. The exact text differs between g++ versions,
but the first error always points at your pattern.

::: note
C++23 adds `std::println("{}", x)`, which formats and prints in one
step. In C++20 you write `std::cout << std::format(...)`.
:::

### More from std::format

From `exercises/08/07-format-more.cpp`:

```cpp
std::string line = std::format("{} scored {}", "Arif", 42);
std::cout << line << "\n";
std::cout << "length: " << line.size() << "\n";

std::cout << std::format("{0} and {1}, {1} and {0}\n", "tea", "coffee");
std::cout << std::format("{:+} {:+}\n", 5, -5);
std::cout << std::format("{} {}\n", true, 2.50);
std::cout << std::format("{{}} shows a pair of braces\n");
```

Output:

    Arif scored 42
    length: 14
    tea and coffee, coffee and tea
    +5 -5
    true 2.5
    {} shows a pair of braces

- `std::format` returns a `std::string`. You can print it, store it, or
  measure it, like any other string.
- `{0}` and `{1}` choose a value by its position, starting at 0. A value
  can be used more than once. You cannot mix numbered and plain `{}` in
  one pattern. The compiler refuses it.
- `{:+}` always shows the sign, also for positive numbers.
- A `bool` is shown as `true` or `false`, without `std::boolalpha`.
- A `double` without a pattern is shown as short as possible, so 2.50
  becomes `2.5`.
- `{{` and `}}` stand for a single `{` and `}`.

Because the result is a string, formatting can be done in two steps:
first build a piece of text, then put that whole piece into a column.
The project at the end of this part needs exactly that.

## Tables

Use the same widths on each line and the columns line up. From
`exercises/08/04-table.cpp`:

```cpp
std::cout << std::format("{:<10}{:>5}{:>10}\n", "Item", "Qty", "Price");
std::cout << std::format("{:<10}{:>5}{:>10.2f}\n", "Noodles", 3, 12.5);
std::cout << std::format("{:<10}{:>5}{:>10.2f}\n", "Iced tea", 10, 8.0);
```

Output:

    Item        Qty     Price
    Noodles       3     12.50
    Iced tea     10      8.00

Text is usually aligned left and numbers right.

Each line has the same three widths: 10, 5 and 10 characters, 25 in
total. Aligning numbers right puts the decimal points under each other,
so `12.50` and `8.00` are easy to compare. The header uses the same
widths as the rows, with the same alignment, so each title sits over
its column.

To plan a table, write the widest value of each column and add a few
characters of space. A ruler line made with `{:-<25}` and an empty
string draws a line of exactly the table's width, as the homework
receipt does.

### When a value does not fit

A width is a minimum. A longer value is not cut off. It pushes the rest
of the line to the right. From `exercises/08/09-too-narrow.cpp`:

```cpp
std::cout << std::format("[{:<5}][{:>4}]\n", "Tea", 3);
std::cout << std::format("[{:<5}][{:>4}]\n", "Noodles", 12345);
```

Output:

    [Tea  ][   3]
    [Noodles][12345]

`Noodles` has 7 characters, in a column of 5, so the second column moves
two places to the right. Nothing is lost, but the table no longer lines
up. Choose widths for the longest value you expect.

## What if the input is wrong?

If you type `abc` when an `int` is expected, the read fails. The
variable becomes 0, and every later `>>` fails too, without waiting. The
program seems to rush through its remaining questions. Chapter 10 shows
how to detect this and ask again. Until then, type what the program
expects.

From `exercises/08/06-bad-input.cpp`, which asks for two numbers.

Input:

```text
abc
```

Output:

    First number: abc
    Second number: 0 + 0 = 0

The second question was not even waited for. After a failed read,
`std::cin` is in a **fail state**, and every `>>` does nothing until the
program clears it. The `abc` is also still in the buffer, because it
was never read.

Input that starts with a number is read partly.

Input:

```text
12abc
```

Output:

    First number: 12abc
    Second number: 12 + 0 = 12

`>>` read `12` and stopped at the `a`, as it stops at any character that
cannot be part of an `int`. `abc` was left in the buffer. The second
`>>` found it there, failed, and set `second` to 0. One typing mistake
affected two questions.

::: try-this
Run `exercises/08/01-cin.cpp` and type `sixteen` as the age. Then run it
again and type `Keiko 16` as the name. Explain both results.
:::

## Typing less while testing

Typing the same answers every time you test gets tedious. The shell can
send the input for you. `printf` prints text, `\n` is a newline, and `|`
sends the output of one program to the input of the next:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o cin exercises/08/01-cin.cpp
printf 'Keiko\n16\n' | ./cin
```

Output:

    Name: Age: Keiko will be 17 next year.

The program cannot tell the difference: its input buffer receives the
same characters as when you type. The answers do not appear on the
screen, because nobody typed them, and the terminal only shows what you
type. The output therefore runs together on one line, which is normal.

This is the same buffer as before, so the same rules apply. `printf
'Keiko 16\n' | ./cin` sends both answers on one line, and the program
gives the same result.

::: try-this
Compile `exercises/08/02-getline.cpp` and send it `printf '1999\nThe
Iron Giant\n'`. Then remove `>> std::ws` from the program, compile it
again and send the same input. What happens to the title? Use the
buffer table above to explain it.
:::

## Homework

::: homework
### Problem 1 — Rectangle

Open `exercises/08/homework/01-rectangle.cpp`. Ask for a width and a
height, and print the area and the perimeter.

Input:

```text
4.5
2
```

Output:

    Width: 4.5
    Height: 2
    Area: 9
    Perimeter: 13

### Problem 2 — Skipped question

Open `exercises/08/homework/02-skipped-question.cpp`. It asks for a city
but does not wait for the answer. Fix it, so that cities with a space in
their name work too.

### Problem 3 — Receipt

Open `exercises/08/homework/03-receipt.cpp`. Noodles cost 12.50 each and
iced tea 8.50. The starter keeps the prices in cents, as Chapter 6
recommends for money, and the counts: 2 noodles and 1 iced tea. Print
this receipt, and let the program calculate the amounts:

    Noodles x2       25.00
    Iced tea x1       8.50
    ----------------------
    Total            33.50

### Challenge — Temperature

Open `exercises/08/homework/04-temperature.cpp`. Read a temperature in
Celsius and print it in three scales, with one decimal. Fahrenheit is
Celsius times 9/5 plus 32. Kelvin is Celsius plus 273.15.

Input:

```text
31.5
```

Output:

    Celsius: 31.5
    Celsius         31.5
    Fahrenheit      88.7
    Kelvin         304.6
:::

Stuck or finished? Open the
[homework solutions page](08-input-and-output-solutions.html).
