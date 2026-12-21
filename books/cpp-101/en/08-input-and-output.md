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

A run, where `Keiko` and `16` were typed:

    Name: Keiko
    Age: 16
    Keiko will be 17 next year.

`std::cin` is the standard input, normally the keyboard. `>>` reads a
value and stores it in the variable. The type of the variable decides
how the text is read: for an `int`, it expects digits.

`>>` skips spaces and newlines, then reads up to the next space. So it
reads one **word**. Typing `Keiko Tanaka` as the name would put `Keiko`
in `name` and leave `Tanaka` for the next question.

## Reading a whole line

`std::getline(std::cin, text)` reads everything up to **Enter**,
including spaces.

There is one trap when you mix it with `>>`. After `std::cin >> year`,
the newline from pressing Enter is still waiting. A `getline` right
after it finds that newline at once and returns an empty string.
`std::ws` skips the waiting white space:

```cpp
int year = 0;
std::string title;

std::cout << "Year: ";
std::cin >> year;
std::cout << "Title: ";
std::getline(std::cin >> std::ws, title);

std::cout << title << " (" << year << ")\n";
```

    Year: 1999
    Title: The Iron Giant
    The Iron Giant (1999)

A simple rule: after a `>>`, write `std::getline(std::cin >> std::ws,
text)`.

## Formatting with std::format

Joining many pieces with `<<` gets hard to read. `std::format` builds a
string from a pattern. Each `{}` is filled with the next value:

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

`std::format` needs `#include <format>`. The compiler checks the pattern
against the values. A wrong one is a compile error, although a long and
confusing one. If you get pages of errors that mention `format`, check
your braces first.

::: note
C++23 adds `std::println("{}", x)`, which formats and prints in one
step. In C++20 you write `std::cout << std::format(...)`.
:::

## Tables

Use the same widths on each line and the columns line up:

```cpp
std::cout << std::format("{:<10}{:>5}{:>10}\n", "Item", "Qty", "Price");
std::cout << std::format("{:<10}{:>5}{:>10.2f}\n", "Noodles", 3, 12.5);
std::cout << std::format("{:<10}{:>5}{:>10.2f}\n", "Iced tea", 10, 8.0);
```

    Item        Qty     Price
    Noodles       3     12.50
    Iced tea     10      8.00

Text is usually aligned left and numbers right.

## What if the input is wrong?

If you type `abc` when an `int` is expected, the read fails. The
variable becomes 0, and every later `>>` fails too, without waiting. The
program seems to rush through its remaining questions. Chapter 10 shows
how to detect this and ask again. Until then, type what the program
expects.

::: try-this
Run `exercises/08/01-cin.cpp` and type `sixteen` as the age. Then run it
again and type `Keiko 16` as the name. Explain both results.
:::

## Homework

::: homework
### Problem 1 — Rectangle

Open `exercises/08/homework/01-rectangle.cpp`. Ask for a width and a
height, and print the area and the perimeter:

    Width: 4.5
    Height: 2
    Area: 9
    Perimeter: 13

### Problem 2 — Skipped question

Open `exercises/08/homework/02-skipped-question.cpp`. It asks for a city
but does not wait for the answer. Fix it, so that cities with a space in
their name work too.

### Problem 3 — Receipt

Open `exercises/08/homework/03-receipt.cpp`. Print this receipt. Let the
program calculate the amounts:

    Noodles x2       25.00
    Iced tea x1       8.50
    ----------------------
    Total            33.50

### Challenge — Temperature

Open `exercises/08/homework/04-temperature.cpp`. Read a temperature in
Celsius and print it in three scales, with one decimal. Fahrenheit is
Celsius times 9/5 plus 32. Kelvin is Celsius plus 273.15.

    Celsius: 31.5
    Celsius         31.5
    Fahrenheit      88.7
    Kelvin         304.6
:::

Stuck or finished? Open the
[homework solutions page](08-input-and-output-solutions.html).
