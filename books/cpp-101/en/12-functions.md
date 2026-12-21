# 12. Functions

A **function** is a block of code with a name. You have called many:
`std::sqrt`, `text.find`, `std::format`. Now you write your own.

## Defining and calling

```cpp
#include <format>
#include <iostream>
#include <string>

double area(double width, double height) {
    return width * height;
}

std::string greeting(const std::string& name) {
    return "Hello, " + name;
}

void print_line(int length) {
    for (int i = 0; i < length; ++i) {
        std::cout << "-";
    }
    std::cout << "\n";
}

int main() {
    std::cout << greeting("Keiko") << "\n";
    print_line(12);
    double room = area(4.5, 3);
    std::cout << std::format("The room is {} square metres\n", room);
    return 0;
}
```

    Hello, Keiko
    ------------
    The room is 13.5 square metres

A definition has four parts:

```cpp
double area(double width, double height) {
    return width * height;
}
```

1. The **return type**: what comes back. `void` means nothing.
2. The name.
3. The **parameters**: variables that receive the values of the caller.
4. The body. `return` ends the function and hands back a value.

The call `area(4.5, 3)` puts 4.5 in `width` and 3 in `height`, runs the
body, and then stands for the result, 13.5.

`greeting` takes a `const std::string&`. Read it for now as "a string
that is only looked at". The next chapter explains the `const` and the
`&`.

## Why use them

- **No repetition.** Write the code once and call it many times. A bug
  is then fixed in one place.
- **Names.** `print_line(12)` says what happens. The loop inside it does
  not need to be read.
- **Small pieces.** A function of ten lines can be understood and tested
  on its own.

A good function does one thing, and its name says which. If you need
"and" to describe it, it is probably two functions.

## Returning and printing are different

`area` does not print anything. It returns a number, and the caller
decides whether to print it, store it or calculate with it. Keep the
calculation and the printing apart. A function that only returns can be
used everywhere, and Chapter 29 will test such functions automatically.

A function may have several `return`s. The first one that is reached
ends it. If a function that should return a value can reach its end
without a `return`, the compiler warns you. Do not ignore that warning.

## Order in the file

The compiler reads from top to bottom, so a function must be known
before it is used. Either define it above `main`, as here, or
**declare** it there and define it later:

```cpp
double area(double width, double height);  // declaration, ends with ;

int main() { /* may call area */ }

double area(double width, double height) { return width * height; }
```

Declarations become important when a program has several files, in
Chapter 20.

## Scope

A variable exists from its definition to the closing brace of its
block. This is its **scope**. Parameters and variables of one function
cannot be seen by another, so two functions can both use a variable
named `i`. Pass values in as parameters and get them out with `return`.

Variables can also be defined outside all functions. Such **global
variables** can be changed from anywhere, which makes bugs hard to
find. Use global *constants* only.

## A useful one

The input check from Chapter 10 fits well in a function:

```cpp
int read_number(const std::string& prompt, int lowest, int highest) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value && value >= lowest && value <= highest) {
            return value;
        }
        if (std::cin.eof()) {
            std::cout << "\nNo more input.\n";
            std::exit(1);
        }
        std::cout << "Please type a number from " << lowest << " to " << highest << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
```

```cpp
int day = read_number("Day: ", 1, 31);
int month = read_number("Month: ", 1, 12);
```

    Day: 45
    Please type a number from 1 to 31.
    Day: 17
    Month: 8
    17/8

`return value;` leaves the loop and the function at once. `std::exit(1)`
from `<cstdlib>` ends the whole program, not only the function.

## Overloads and default arguments

```cpp
int larger(int a, int b) {
    return a > b ? a : b;
}

std::string larger(const std::string& a, const std::string& b) {
    return a.size() > b.size() ? a : b;
}

void cheer(const std::string& name, int times = 2) {
```

Several functions may have the same name if their parameters differ.
These are **overloads**, and the compiler picks the one that fits the
values. In `void cheer(const std::string& name, int times = 2)`, the
last parameter has a **default argument**, so `cheer("Arif")` cheers
twice.

    9
    banana
    Go Arif! Go Arif!
    Go Keiko! Go Keiko! Go Keiko!

## Functions that call themselves

A function may call itself. This is **recursion**. It needs a case that
stops:

```cpp
int factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}
```

`factorial(4)` is `4 * factorial(3)`, which is `4 * 3 * factorial(2)`,
and so on down to 1. A loop is often simpler. Recursion suits problems
that contain smaller copies of themselves, such as folders inside
folders.

::: try-this
Add a function `perimeter(width, height)` to
`exercises/12/01-functions.cpp` and print the result for the same room.
:::

## Homework

::: homework
### Problem 1 — Small functions

Open `exercises/12/homework/01-is-even.cpp`. Write `is_even`, which
returns a `bool`, and `celsius_to_fahrenheit`. Call each with two
values.

### Problem 2 — Remove the repetition

Open `exercises/12/homework/02-repeat.cpp`. It prints three buttons with
nine statements. Write a function `print_button(label)` and call it
three times. The output should stay nearly the same, with each label
centred.

### Problem 3 — Palindrome

Open `exercises/12/homework/03-palindrome.cpp`. Write `is_palindrome`,
which returns `true` when a text reads the same in both directions.

### Challenge — Towers of Hanoi

Open `exercises/12/homework/04-hanoi.cpp`. Three disks lie on peg A, the
largest at the bottom. Move them to peg C. You may move one disk at a
time, and never put a larger one on a smaller one. Print the moves, such
as `A -> C`. Use recursion: to move a tower of 3, first move the 2 upper
disks out of the way.
:::

Stuck or finished? Open the
[homework solutions page](12-functions-solutions.html).
