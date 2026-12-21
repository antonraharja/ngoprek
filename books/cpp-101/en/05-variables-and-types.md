# 05. Variables and types

A **variable** is a named place in memory that holds a value. In C++
every variable has a **type**, which says what kind of value it holds.
The type is fixed when the variable is created and never changes.

## Creating variables

```cpp
#include <iostream>
#include <string>

int main() {
    std::string player = "Keiko";
    int lives = 3;
    double speed = 4.5;
    bool has_key = false;
    char grade = 'A';

    std::cout << player << " has " << lives << " lives\n";
    std::cout << "speed " << speed << ", grade " << grade << "\n";
    std::cout << "has key: " << has_key << "\n";

    lives = lives - 1;
    has_key = true;
    std::cout << player << " has " << lives << " lives\n";
    std::cout << "has key: " << std::boolalpha << has_key << "\n";
    return 0;
}
```

Output:

    Keiko has 3 lives
    speed 4.5, grade A
    has key: 0
    Keiko has 2 lives
    has key: true

A definition has a type, a name, and a starting value:

```cpp
int lives = 3;
```

These five types cover most of the book:

| Type | Holds | Example |
|---|---|---|
| `int` | whole numbers | `3`, `-40` |
| `double` | numbers with a decimal point | `4.5` |
| `bool` | true or false | `true` |
| `char` | one character, in single quotes | `'A'` |
| `std::string` | text, in double quotes | `"Keiko"` |

`std::string` needs `#include <string>`. The others are built into the
language.

A `bool` prints as `0` or `1`. After `std::boolalpha` is sent to
`std::cout`, it prints as `false` or `true`.

## Changing a variable

`lives = lives - 1;` is an **assignment**. The right side is worked out
first, then the result is stored in the variable on the left. So `=`
does not mean "is equal to". Read it as "becomes".

An assignment has no type in front of it. Writing `int lives = 2;` a
second time is an error, because it tries to create the variable again.

## Always give a starting value

```cpp
int score;       // no starting value: its content is unpredictable
int score = 0;   // good
```

An `int`, `double` or `bool` inside a function that has no starting
value holds whatever was in that memory before. Reading it is
**undefined behaviour**: the standard makes no promise about the result,
and it may change from run to run. This book always initialises.

A `std::string` without a starting value is safe. It starts empty.

## Values that do not change

```cpp
// Chapter 05 example: const, constexpr and auto.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o const-and-auto exercises/05/02-const-and-auto.cpp
// Run:     ./const-and-auto

#include <iostream>
#include <string>

int main() {
    constexpr int seconds_per_minute = 60;
    const std::string title = "Space Run";
    auto minutes = 3;
    auto price = 2.5;

    std::cout << title << "\n";
    std::cout << minutes * seconds_per_minute << " seconds\n";
    std::cout << "price " << price << "\n";
```

- `const` means the variable cannot be changed after it is created.
- `constexpr` also requires that the value is known while compiling. Use
  it for fixed numbers such as 60 or the size of a board.

Trying to change one is an error, which is the point. From
`exercises/05/04-const-error.cpp`:

    exercises/05/04-const-error.cpp: In function ‘int main()’:
    exercises/05/04-const-error.cpp:11:15: error: assignment of read-only variable ‘max_lives’
       11 |     max_lives = 6;
          |     ~~~~~~~~~~^~~

Use `const` whenever a value should stay the same. It tells the reader,
and the compiler enforces it.

## auto

With `auto`, the compiler takes the type from the starting value. `auto
minutes = 3;` makes an `int`, and `auto price = 2.5;` makes a `double`.
The type is still fixed. `auto` only saves you from writing it.

This book uses `auto` when the type is long or obvious from the right
side, and writes the type otherwise.

::: note
`auto name = "Keiko";` does not make a `std::string`. Quoted text by
itself has an older, more basic type. Write `std::string name =
"Keiko";`.
:::

## When the types do not match

C++ converts between number types, sometimes with a loss.
`exercises/05/03-conversions.cpp` has `int whole = 3.99;` and
`double exact = 7;`:

    3
    7

`whole` is 3. The part after the decimal point is cut off, not rounded,
and there was no warning. Writing the value in braces makes the compiler
refuse such a loss:

```cpp
int whole{3.99};   // error: narrowing conversion
```

Both styles, `int x = 3;` and `int x{3};`, are common. You will see both
in other people's code.

## Names

- Letters, digits and underscores, not starting with a digit.
- Uppercase and lowercase are different: `score` and `Score` are two
  names.
- No words that belong to the language, such as `int` or `return`.

This book writes names in `snake_case`: lowercase words joined by
underscores. Choose names that say what the value means. `max_lives`
needs no comment, `m` does.

::: try-this
In `exercises/05/01-variables.cpp`, add a variable for the player's
score, starting at 0. Add 100 to it and print it before and after.
:::

## Homework

::: homework
### Problem 1 — Pick the type

Open `exercises/05/homework/01-pick-the-type.cpp`. Create one variable
for each item in the list, with a fitting type and name, and print
them.

### Problem 2 — Swap

Open `exercises/05/homework/02-swap.cpp`. Exchange the values of `left`
and `right` without typing either text again.

### Problem 3 — Name things

Open `exercises/05/homework/03-name-things.cpp`. It works out the price
of some tickets, then takes off a discount. Give everything a clear
name, and make the values that never change constant.

### Challenge — Game state

Open `exercises/05/homework/04-game-state.cpp`. Arif starts with 50 gold
and no potions, in front of a closed door. Arif buys a potion for 30
gold, then finds a chest that doubles the gold and opens the door. Keep
the state in variables and print it at the start and after each event:

    Arif: gold 50, potions 0, door open false
    Arif: gold 20, potions 1, door open false
    Arif: gold 40, potions 1, door open true
:::

Stuck or finished? Open the
[homework solutions page](05-variables-and-types-solutions.html).
