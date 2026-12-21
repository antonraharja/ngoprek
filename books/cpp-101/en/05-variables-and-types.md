# 05. Variables and types

A **variable** is a named place in memory that holds a value. In C++
every variable has a **type**, which says what kind of value it holds.
The type is fixed when the variable is created and never changes.

Why does the type matter so much? Memory is only a long row of bytes,
and a byte is only a small number from 0 to 255. The same four bytes
could mean a whole number, part of a decimal number or four letters.
The type tells the compiler how many bytes the variable uses, how to
read them, and which operations make sense. Because C++ knows all types
while compiling, it can refuse a program that, for example, multiplies a
name by a number, before that program ever runs.

The chapter has five ideas you need for the rest of the book: creating a
variable with a type and a starting value, assignment, `const`, `auto`,
and what happens when number types do not match. Two parts only add
detail: the section on how much memory a type uses, and calculating
with `char` and `bool`. Both are marked; skip them on a first reading
if the chapter feels like a lot. The homework does not need them.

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

Read it from left to right: "create an `int` named `lives`, and put 3
in it". From this line on, the name `lives` means that place in memory.
The variable exists until the closing `}` of the block it was created
in. A **block** is the code between a `{` and its matching `}`. Here
that is the end of `main`.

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
`std::cout`, it prints as `false` or `true`. `std::boolalpha` changes
`std::cout` itself, so every `bool` printed after it uses words, until
the end of the program. That is why the solution files in this chapter
send it once, near the top.

## How much memory a type uses

*Detail; you can skip this section on a first reading.*

`sizeof` tells how many bytes a type takes. From
`exercises/05/05-sizes.cpp`:

    Size in bytes
    int:         4
    double:      8
    bool:        1
    char:        1
    std::string: 32

These are the sizes on the systems this book uses: Linux on a 64-bit
processor, with g++. The standard only sets minimums, so other systems
may differ. Two things are worth noticing:

- A **bit** is a single 0 or 1, and a byte is 8 bits. An `int` has 4
  bytes, which is 32 bits. That limits how large it can
  get. Chapter 6 shows the largest value and what happens past it.
- A `std::string` is always 32 bytes here, whether it holds one letter
  or a whole book. The variable itself only keeps track of the text.
  When the text is long, the characters are stored in a separate piece
  of memory that the string manages for you. Chapter 22 calls that
  memory the heap.

## A char is a number

A `char` is stored as a small whole number: the character's code. In
the table that computers use for English letters, `'A'` is 65, `'B'` is
66, and so on. `std::cout` prints a `char` as a letter, but in a
calculation it becomes a number.

### Calculating with char and bool

*Detail; you can skip this section on a first reading.*

From `exercises/05/06-char-and-bool.cpp`:

```cpp
char letter = 'A';
char next = letter + 1;
std::cout << letter << " " << next << "\n";
std::cout << letter + 1 << "\n";

bool from_five = 5;
bool from_zero = 0;
std::cout << from_five << " " << from_zero << "\n";
std::cout << true + true << "\n";
```

Output:

    A B
    66
    1 0
    2

- `next` is a `char`, so it prints as the letter after `A`.
- `letter + 1` is not stored anywhere. The result of the calculation is
  an `int`, 66, and an `int` prints as digits.
- Any number other than 0 becomes `true` when stored in a `bool`. Only
  0 becomes `false`.
- `true + true` is 2, because in a calculation `true` counts as 1.

You will rarely calculate with letters on purpose. The point is to
recognise the output: if a letter turns into a number such as 66, a
`char` went through a calculation.

## Changing a variable

`lives = lives - 1;` is an **assignment**. The right side is worked out
first, then the result is stored in the variable on the left. So `=`
does not mean "is equal to". Read it as "becomes".

That is why `lives = lives - 1;` makes sense, although as a maths
equation it would be false. Step by step, for the program above:

| Step | `lives` before | Right side | `lives` after |
|---|---|---|---|
| `int lives = 3;` | (does not exist) | 3 | 3 |
| `lives = lives - 1;` | 3 | 3 - 1 = 2 | 2 |

An assignment copies a value **once**. It does not link the two
variables, the way a formula in a spreadsheet does. From
`exercises/05/07-not-a-formula.cpp`:

```cpp
int price = 2000;
int total = price * 3;
std::cout << "total " << total << "\n";

price = 5000;
std::cout << "price " << price << ", total " << total << "\n";

total = price * 3;
std::cout << "total " << total << "\n";
```

Output:

    total 6000
    price 5000, total 6000
    total 15000

When `price` changes to 5000, `total` stays 6000. It was calculated from
the value `price` had at that moment. To update it, the program has to
calculate it again, which the last assignment does.

An assignment has no type in front of it. Writing `int lives = 2;` a
second time is an error, because it tries to create the variable again.
From `exercises/05/08-redefine-error.cpp`:

    exercises/05/08-redefine-error.cpp: In function ‘int main()’:
    exercises/05/08-redefine-error.cpp:11:9: error: redeclaration of ‘int lives’
       11 |     int lives = 2;
          |         ^~~~~
    exercises/05/08-redefine-error.cpp:10:9: note: ‘int lives’ previously declared here
       10 |     int lives = 3;
          |         ^~~~~

"Redeclaration" means the name was declared before in the same block.
The fix is to remove `int`, which turns the line into an assignment.

## Always give a starting value

```cpp
int score;       // no starting value: its content is unpredictable
```

Write this instead:

```cpp
int score = 0;   // good
```

An `int`, `double`, `char` or `bool` variable created inside a
function without a starting value holds whatever was in that memory before. Reading it is
**undefined behaviour**: the standard makes no promise about the result,
and it may change from run to run. This book always initialises.

Why does C++ allow it at all? Filling memory takes a little time, and
C++ was designed not to spend time you did not ask for. In a program
that creates millions of variables and fills them right away, that
mattered. For you it is only a trap.

g++ often notices the problem. `exercises/05/09-uninitialised.cpp`
prints `score` without giving it a value:

    exercises/05/09-uninitialised.cpp: In function ‘int main()’:
    exercises/05/09-uninitialised.cpp:11:27: warning: ‘score’ is used uninitialized [-Wuninitialized]
       11 |     std::cout << score << "\n";
          |                           ^~~~
    exercises/05/09-uninitialised.cpp:10:9: note: ‘score’ was declared here
       10 |     int score;
          |         ^~~~~

This is a warning, so the program still compiles and runs, and prints
whatever happened to be in those four bytes. Do not rely on the
warning. In longer programs g++ cannot always see the problem, and then
it says nothing.

A `std::string` without a starting value is safe. It starts empty.

### Three ways to write the starting value

From `exercises/05/10-braces.cpp`:

```cpp
int a = 3;
int b{3};
int c{};
double d{};
bool e{};
std::string f{};

std::cout << a << " " << b << " " << c << " " << d << " " << e << "\n";
std::cout << "[" << f << "]\n";
```

Output:

    3 3 0 0 0
    []

| Written as | Starts as | Note |
|---|---|---|
| `int a = 3;` | 3 | the most common style |
| `int b{3};` | 3 | refuses a value that would lose information |
| `int c{};` | 0 | empty braces give zero, `false` or empty text |

Empty braces are a short way to say "start at zero" for any type. They
never leave the variable uninitialised.

## Values that do not change

From `exercises/05/02-const-and-auto.cpp`:

```cpp
constexpr int seconds_per_minute = 60;
const std::string title = "Space Run";
auto minutes = 3;
auto price = 2.5;

std::cout << title << "\n";
std::cout << minutes * seconds_per_minute << " seconds\n";
std::cout << "price " << price << "\n";
```

Output:

    Space Run
    180 seconds
    price 2.5

- `const` means the variable cannot be changed after it is created.
- `constexpr` also requires that the value is known while compiling. Use
  it for fixed numbers such as 60 or the size of a board.

Trying to change one is an error, which is the point.
`exercises/05/04-const-error.cpp` tries it:

```cpp
const int max_lives = 5;
max_lives = 6;
```

    exercises/05/04-const-error.cpp: In function ‘int main()’:
    exercises/05/04-const-error.cpp:11:15: error: assignment of read-only variable ‘max_lives’
       11 |     max_lives = 6;
          |     ~~~~~~~~~~^~~

"Read-only variable" is how g++ describes a `const`. The variable was
not changed, and the program was not built.

Use `const` whenever a value should stay the same. It tells the reader,
and the compiler enforces it. In a long program, a `const` in front of a
name is a promise you can rely on: wherever you read that name, it has
the value it was given at the start.

The difference between the two is **when** the value is known. A
`constexpr` value must be worked out by the compiler, so it can only be
built from literal values and other `constexpr` values. A `const` value
may come from anything, even from a value that is only known while the
program runs, such as something the user types. Chapter 8 reads such
values. Here a `constexpr` is calculated from an ordinary variable, from
`exercises/05/11-constexpr-error.cpp`:

    exercises/05/11-constexpr-error.cpp: In function ‘int main()’:
    exercises/05/11-constexpr-error.cpp:11:31: error: the value of ‘lives’ is not usable in a constant expression
       11 |     constexpr int max_lives = lives * 2;
          |                               ^~~~~
    exercises/05/11-constexpr-error.cpp:10:9: note: ‘int lives’ is not const
       10 |     int lives = 3;
          |         ^~~~~

`lives` is an ordinary variable. Its value could change before this
line runs, so the compiler refuses to treat it as fixed. Making `lives`
itself `constexpr` fixes the error, and so does changing `max_lives` to
`const`.

| Use | When |
|---|---|
| `constexpr` | the value is written in the program and never changes: 60 seconds, 9 squares, a tax rate |
| `const` | the value is decided once while the program runs, then must not change |
| neither | the value changes: a score, a counter, a total |

`constexpr` is for numbers, `char` and `bool`. A fixed piece of text,
such as a hero's name, is a `const std::string`. `constexpr
std::string hero = "Arif";` does not compile: g++ prints two long errors
that both say "is not a constant expression", because a `std::string`
cannot be kept from compile time into the running program. This book
writes `const std::string` for every text that does not change.

## auto

With `auto`, the compiler takes the type from the starting value. `auto
minutes = 3;` makes an `int`, and `auto price = 2.5;` makes a `double`.
The type is still fixed. `auto` only saves you from writing it.

The type comes from how the value is written. `3` is an `int`, `3.0` and
`2.5` are `double`s, `'A'` is a `char`, and `true` is a `bool`. So
`auto count = 3.0;` makes a `double`, although the value is whole.
Because `auto` needs a starting value to look at, `auto score;` on its
own is an error.

This book uses `auto` when the type is long or obvious from the right
side, and writes the type otherwise.

::: note
`auto name = "Keiko";` does not make a `std::string`. Quoted text by
itself has an older, more basic type. Write `std::string name =
"Keiko";`.
:::

What goes wrong when you forget? `exercises/05/12-auto-text-error.cpp`
uses `auto` and then asks for the length:

    exercises/05/12-auto-text-error.cpp: In function ‘int main()’:
    exercises/05/12-auto-text-error.cpp:11:23: error: request for member ‘size’ in ‘name’, which is of non-class type ‘const char*’
       11 |     std::cout << name.size() << "\n";
          |                       ^~~~

The message names the type that `auto` chose: `const char*`. That is the
basic text type from the C language. A **class** is a type that
carries its own functions, called with a dot as in `name.size()`;
Chapter 18 shows how to write one. `std::string` is a class, but
`const char*` is not, which is what "non-class type" means: it has no
`size()` to call. Chapter 7 shows what
`std::string` can do that this type cannot. Chapter 21 explains the `*`.

## When the types do not match

C++ converts between number types, sometimes with a loss.
`exercises/05/03-conversions.cpp` has `int whole = 3.99;`,
`int negative = -3.99;` and `double exact = 7;`:

    3
    -3
    7

`whole` is 3. The part after the decimal point is cut off, not rounded,
and there was no warning. Cutting off works towards zero, so `-3.99`
becomes `-3`, not `-4`. Going from `int` to `double` is safe: 7 becomes
7.0, and `std::cout` prints it without the `.0`.

| From | To | What happens |
|---|---|---|
| `int` | `double` | exact, for the numbers in this book |
| `double` | `int` | the decimals are cut off, towards zero |
| any number | `bool` | 0 becomes `false`, anything else `true` |
| `int` | `char` | the number becomes a character code |

Writing the value in braces makes the compiler refuse such a loss:

```cpp
int whole{3.99};   // error: narrowing conversion
```

A conversion that may lose information is called **narrowing**. From
`exercises/05/13-narrowing-error.cpp`:

```cpp
double price = 2.75;
int whole{3.99};
int whole_price{price};
```

    exercises/05/13-narrowing-error.cpp: In function ‘int main()’:
    exercises/05/13-narrowing-error.cpp:11:15: error: narrowing conversion of ‘3.9900000000000002e+0’ from ‘double’ to ‘int’ [-Wnarrowing]
       11 |     int whole{3.99};
          |               ^~~~
    exercises/05/13-narrowing-error.cpp:12:21: warning: narrowing conversion of ‘price’ from ‘double’ to ‘int’ [-Wnarrowing]
       12 |     int whole_price{price};
          |                     ^~~~~

Two things stand out. First, the value is shown as
`3.9900000000000002`, not `3.99`. A `double` cannot store most decimal
numbers exactly. Chapter 6 explains why. Second, the literal `3.99` is
an error, but `price` only gets a warning. g++ treats narrowing from a
value written in the code as an error, and narrowing from a variable as
a warning. The standard says both lines are wrong, so treat the warning
the same way: fix it.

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

| Name | Allowed | Good |
|---|---|---|
| `lives_left` | yes | yes |
| `2nd_place` | no, starts with a digit | |
| `second_place` | yes | yes |
| `max lives` | no, contains a space | |
| `x` | yes | only for a short calculation, such as a coordinate |
| `return` | no, belongs to the language | |

A good name answers "what is this value?" without looking at the rest
of the program. Units help too: `distance_km` and `duration_minutes`
cannot be mixed up with metres or seconds.

::: try-this
In `exercises/05/01-variables.cpp`, add a variable for the player's
score, starting at 0. Add 100 to it and print it before and after.
:::

::: try-this
This one goes with "Calculating with char and bool"; skip it if you
skipped that section. In `exercises/05/06-char-and-bool.cpp`, change `'A'` to `'a'` and run
it. Lowercase letters have their own codes. What is the code of `'a'`?
Then try `'0'`: the digit is not stored as 0.
:::

::: try-this
In `exercises/05/04-const-error.cpp`, remove the line `max_lives = 6;`.
The program now compiles. Then change `const` to `constexpr`. Does it
still compile, and why?
:::

## Homework

::: homework
### Problem 1 — Pick the type

Open `exercises/05/homework/01-pick-the-type.cpp`. Create one variable
for each of these, with a fitting type and name: a city name, a
temperature such as 31.5, the number of students in a class, whether it
is raining, and a seat letter. Print each one on its own line with a
label.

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
gold, then opens a chest. Opening the chest is one event: it doubles
the gold and also opens the door. Keep the state in variables and print it at the start and after each event:

    Arif: gold 50, potions 0, door open false
    Arif: gold 20, potions 1, door open false
    Arif: gold 40, potions 1, door open true
:::

Stuck or finished? Open the
[homework solutions page](05-variables-and-types-solutions.html).
