# 12. Functions

A **function** is a block of code with a name. You have called many:
`std::sqrt`, `text.find`, `std::format`. Now you write your own.

Until now, every program was one long `main`. That works for twenty
lines. At two hundred lines it does not: the same steps appear three
times, a change has to be made in three places, and nobody can see what
the program does without reading all of it. Functions solve this. You
give a piece of work a name, write it once, and use the name wherever
the work is needed.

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

The values in the call are the **arguments**. The variables in the
definition are the **parameters**. In `area(4.5, 3)`, the arguments are
`4.5` and `3`, and the parameters are `width` and `height`. They are
matched by position, not by name: the first argument goes into the
first parameter. The `3` is an `int`, and it is converted to a `double`
on the way in, because `height` is a `double`.

`greeting` takes a `const std::string&`. Read it for now as "a string
that is only looked at". The next chapter explains the `const` and the
`&`.

`print_line` returns `void`. It does a job, printing a line, and has no
result to give back. A `void` function may use `return;` with no value
to stop early, or simply run to its closing brace.

## What happens during a call

When the program reaches a call, it stops where it is, jumps into the
function, runs the body, and comes back to the exact spot it left. This
program prints a line at every step:

```cpp
int doubled(int number) {
    std::cout << "  doubled starts with " << number << "\n";
    int result = number * 2;
    std::cout << "  doubled returns " << result << "\n";
    return result;
}

int main() {
    std::cout << "main starts\n";
    int a = doubled(5);
    std::cout << "main got " << a << "\n";
    int b = doubled(a) + 1;
    std::cout << "main got " << b << "\n";
    std::cout << "main ends\n";
```

    main starts
      doubled starts with 5
      doubled returns 10
    main got 10
      doubled starts with 10
      doubled returns 20
    main got 21
    main ends

Follow the second call, `doubled(a) + 1`. The value of `a`, 10, is
copied into `number`. The body runs and returns 20. Back in `main`, the
call is replaced by 20, and `20 + 1` gives 21.

Each call gets fresh variables. `number` and `result` are created when
`doubled` starts and destroyed when it returns. The second call does not
see what the first call left behind. The computer keeps the variables
of every running call in an area of memory called the **stack**. A call
adds a block for its variables on top. A return removes it. That is why
a function can be called from many places: it always knows where to go
back to, and it always starts clean.

::: try-this
In `exercises/12/04-call-order.cpp`, change the second call to
`doubled(doubled(a))`. Predict the order of the lines before you run
it. The inner call must finish before the outer one can start, because
the outer one needs its result.
:::

## Why use them

- **No repetition.** Write the code once and call it many times. A bug
  is then fixed in one place.
- **Names.** `print_line(12)` says what happens. The loop inside it does
  not need to be read.
- **Small pieces.** A function of ten lines can be understood and tested
  on its own.

A good function does one thing, and its name says which. If you need
"and" to describe it, it is probably two functions.

Names of functions are usually verbs or questions: `print_line`,
`read_number`, `is_even`, `count_vowels`. A function that returns a
`bool` reads well when its name starts with `is_` or `has_`, because the
call then reads like a sentence: `if (is_even(n))`.

## Returning and printing are different

`area` does not print anything. It returns a number, and the caller
decides whether to print it, store it or calculate with it. Keep the
calculation and the printing apart. A function that only returns can be
used everywhere, and Chapter 29 will test such functions automatically.

Here is what happens when a function prints its answer instead of
returning it, and the caller tries to calculate with it:

```cpp
#include <iostream>

void print_area(double width, double height) {
    std::cout << width * height << "\n";
}

int main() {
    double total = print_area(4.5, 3) + print_area(2, 2);
    std::cout << total << "\n";
    return 0;
}
```

    exercises/12/05-print-or-return.cpp: In function ‘int main()’:
    exercises/12/05-print-or-return.cpp:14:39: error: invalid operands of types ‘void’ and ‘void’ to binary ‘operator+’
       14 |     double total = print_area(4.5, 3) + print_area(2, 2);
          |                    ~~~~~~~~~~~~~~~~~~ ^ ~~~~~~~~~~~~~~~~
          |                              |                    |
          |                              void                 void

`print_area` returns `void`, so a call to it has no value. There is
nothing to add. The compiler draws a line under each call and writes
`void` below it: both sides of the `+` are "nothing". The fix is to make
the function return a `double` and to print in `main`.

A function may have several `return`s. The first one that is reached
ends it:

```cpp
char letter_grade(int score) {
    if (score >= 90) {
        return 'A';
    }
    if (score >= 80) {
        return 'B';
    }
    if (score >= 70) {
        return 'C';
    }
    return 'D';
}

int main() {
    for (int score : {95, 80, 79, 12}) {
        std::cout << score << " -> " << letter_grade(score) << "\n";
    }
    return 0;
}
```

    95 -> A
    80 -> B
    79 -> C
    12 -> D

`for (int score : {95, 80, 79, 12})` runs the loop once for each value
in the braces, as a range-based `for` does for the letters of a string.

For 80, the first test fails and the second succeeds, so the function
returns `'B'` and the remaining lines never run. No `else` is needed:
after a `return`, there is no "otherwise" left to protect. The last line
covers every score that passed none of the tests.

If a function that should return a value can reach its end without a
`return`, the compiler warns you. Do not ignore that warning. Here zero
is forgotten. From `exercises/12/06-missing-return.cpp`:

```cpp
int sign(int number) {
    if (number > 0) {
        return 1;
    }
    if (number < 0) {
        return -1;
    }
}

int main() {
    std::cout << sign(5) << " " << sign(-3) << " " << sign(0) << "\n";
    return 0;
}
```

    exercises/12/06-missing-return.cpp: In function ‘int sign(int)’:
    exercises/12/06-missing-return.cpp:16:1: warning: control reaches end of non-void function [-Wreturn-type]
       16 | }
          | ^

"Control reaches end of non-void function" means: the program can walk
off the closing brace of a function that promised an `int`. What
happens then is undefined behaviour. With g++ 15 the program stops at
that point:

```bash
./missing-return
```

Output:

    Illegal instruction (core dumped)

Not even `1 -1` appears, although `sign(5)` and `sign(-3)` worked. The
output was still waiting in a buffer when the program died. Another
compiler, or the same one with other options, may instead print a
random number. Neither is something you want, so treat this warning as
an error. g++ can do that for you: with `-Werror`, every warning becomes
an error, and no program is built.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -Werror -o missing-return exercises/12/06-missing-return.cpp
```

Output:

    exercises/12/06-missing-return.cpp: In function ‘int sign(int)’:
    exercises/12/06-missing-return.cpp:16:1: error: control reaches end of non-void function [-Werror=return-type]
       16 | }
          | ^
    cc1plus: all warnings being treated as errors

## Order in the file

The compiler reads from top to bottom, so a function must be known
before it is used. Here `main` calls `cube`, which is defined below it:

    exercises/12/07-not-declared.cpp: In function ‘int main()’:
    exercises/12/07-not-declared.cpp:10:18: error: ‘cube’ was not declared in this scope
       10 |     std::cout << cube(3) << "\n";
          |                  ^~~~

When the compiler reaches the call in `main`, it has not seen `cube`
yet. It does not look ahead. Either define the function above `main`,
as in the other examples, or **declare** it there and define it later:

```cpp
double area(double width, double height);  // declaration, ends with ;

int main() { /* may call area */ }

double area(double width, double height) { return width * height; }
```

A declaration is the first line of the function with a `;` in place of
the body. It tells the compiler the name, the parameter types and the
return type, which is all it needs to check a call. The body can come
anywhere later. Declarations become important when a program has
several files, in Chapter 20.

Because the compiler knows the parameter types before the call, it
checks every call. Calling `area` with one argument instead of two is
caught at once:

    exercises/12/08-wrong-arguments.cpp: In function ‘int main()’:
    exercises/12/08-wrong-arguments.cpp:14:22: error: too few arguments to function ‘double area(double, double)’
       14 |     std::cout << area(4.5) << "\n";
          |                  ~~~~^~~~~
    exercises/12/08-wrong-arguments.cpp:9:8: note: declared here
        9 | double area(double width, double height) {
          |        ^~~~

The `note: declared here` line points to the definition, so you can
see what the function expects: `double area(double, double)`.

## Scope

A variable exists from its definition to the closing brace of its
block. This is its **scope**. Parameters and variables of one function
cannot be seen by another, so two functions can both use a variable
named `i`. Pass values in as parameters and get them out with `return`.

```cpp
constexpr int max_health = 100;

int heal(int health) {
    int amount = 30;
    health += amount;
    if (health > max_health) {
        health = max_health;
    }
    return health;
}

int main() {
    int health = 80;
    int amount = 5;
    int healed = heal(health);
    std::cout << "health " << health << ", healed " << healed << ", amount " << amount << "\n";
    for (int i = 0; i < 2; ++i) {
        int step = i * 10;
        std::cout << "step " << step << "\n";
    }
    // step and i do not exist here any more.
```

    health 80, healed 100, amount 5
    step 0
    step 10

There are two variables called `health` and two called `amount`. Those
in `heal` and those in `main` share only the name. `heal` changes its
own `health`, and the one in `main` still holds 80 afterwards. The only
way the 100 gets back to `main` is through `return`. `amount` in `main`
stays 5, because `heal` set its own `amount` to 30.

The same rule holds for smaller blocks. `step` is created anew in each
round of the `for` loop and disappears at the loop's closing brace. The
`i` of the loop exists only inside the loop. Using either after the loop
is a compile error, `was not declared in this scope`, the same message
as for `cube` above.

Variables can also be defined outside all functions. Such **global
variables** can be changed from anywhere, which makes bugs hard to
find. When a global variable has a wrong value, any function in the
program could be the one that wrote it. Use global *constants* only,
such as `max_health` here. A constant cannot be written, so there is
nothing to search for.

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
std::cout << day << "/" << month << "\n";
```

Input:

```text
45
17
8
```

Output:

    Day: 45
    Please type a number from 1 to 31.
    Day: 17
    Month: 8
    17/8

`return value;` leaves the loop and the function at once. `std::exit(1)`
from `<cstdlib>` ends the whole program, not only the function.

Compare `main` with what it would be without the function: two copies
of a fifteen-line loop, one with 31 and one with 12. With the function,
each question is one line, and the limits are visible in the call. If
you later want a better error message, you change it in one place, and
both questions get it.

The parameters make the function general. `prompt`, `lowest` and
`highest` are the parts that differ between the two questions. Finding
those parts is most of the work of writing a function: look at two
pieces of similar code, and turn every difference into a parameter.

## Overloads and default arguments

```cpp
int larger(int a, int b) {
    return a > b ? a : b;
}

std::string larger(const std::string& a, const std::string& b) {
    return a.size() > b.size() ? a : b;
}

void cheer(const std::string& name, int times = 2) {
    for (int i = 0; i < times; ++i) {
        std::cout << "Go " << name << "! ";
    }
    std::cout << "\n";
}

int main() {
    std::cout << larger(4, 9) << "\n";
    std::cout << larger("pear", "banana") << "\n";
    cheer("Arif");
    cheer("Keiko", 3);
    return 0;
}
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

The compiler decides which `larger` to call by looking at the types of
the arguments: two `int`s go to the first, two pieces of text to the
second. The return type plays no part in this choice. Two functions
that differ only in the return type are an error.

Overloads only help when the functions do the same kind of job. Here
both return the "larger" of two things, in the sense that fits the
type. A function with the same name that does something different would
only confuse the reader.

Arguments fill the parameters from left to right: the first argument
goes into the first parameter, the second into the second. When the
call has fewer arguments than the function has parameters, the
parameters at the end that got nothing take their defaults. In
`cheer("Arif")`, `"Arif"` fills `name`, and `times` takes 2.

Default arguments must come last. `cheer(int times = 2, const
std::string& name)` is not allowed, because in the call `cheer("Arif")`
the compiler could not know which parameter the text is for. Once one
parameter has a default, all parameters after it need one too.

The compiler converts arguments when it can, and it does so without
asking. This can surprise you:

```cpp
int main() {
    std::cout << larger(4, 9) << "\n";
    std::cout << larger(4, 9.7) << "\n";
    return 0;
}
```

    9
    9

`9.7` is a `double`, and there is no `larger` for `double`s. The
compiler turns it into the `int` 9, and the decimals are lost. The
usual warning options say nothing. `-Wconversion` does:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -Wconversion -o overload-surprise exercises/12/11-overload-surprise.cpp
```

Output:

    exercises/12/11-overload-surprise.cpp: In function ‘int main()’:
    exercises/12/11-overload-surprise.cpp:15:28: warning: conversion from ‘double’ to ‘int’ changes value from ‘9.6999999999999993e+0’ to ‘9’ [-Wfloat-conversion]
       15 |     std::cout << larger(4, 9.7) << "\n";
          |                            ^~~

The fix is to pass values of the right type, or to add an overload for
`double`.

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

The version below prints a line when a call starts and when it returns.
A second parameter, `depth`, is only there to indent each level:

```cpp
int factorial(int n, int depth) {
    std::string indent(depth * 2, ' ');
    std::cout << indent << "factorial(" << n << ")\n";
    if (n <= 1) {
        std::cout << indent << "returns 1\n";
        return 1;
    }
    int result = n * factorial(n - 1, depth + 1);
    std::cout << indent << "returns " << result << "\n";
    return result;
}

int main() {
    int result = factorial(4, 0);
    std::cout << "4! = " << result << "\n";
    return 0;
}
```

    factorial(4)
      factorial(3)
        factorial(2)
          factorial(1)
          returns 1
        returns 2
      returns 6
    returns 24
    4! = 24

Each call waits for the one below it. Four calls of `factorial` are
running at the same time, each with its own `n` on the stack. Only when
`factorial(1)` returns can the others finish, from the bottom up:

| Call | Waits for | Then calculates | Returns |
|---|---|---|---|
| `factorial(4)` | `factorial(3)` | `4 * 6` | 24 |
| `factorial(3)` | `factorial(2)` | `3 * 2` | 6 |
| `factorial(2)` | `factorial(1)` | `2 * 1` | 2 |
| `factorial(1)` | nothing | stopping case | 1 |

Read the table from the bottom row up to see the order of the returns.

To write a recursive function, answer two questions. What is the
smallest case, which you can answer directly? And how does a big case
become a slightly smaller one? For the sum of the digits of a number,
the smallest case is a number below 10, which is its own sum. A bigger
number is its last digit plus the sum of the digits of the rest:

```cpp
int sum_digits_loop(int number) {
    int sum = 0;
    while (number > 0) {
        sum += number % 10;
        number /= 10;
    }
    return sum;
}

int sum_digits(int number) {
    if (number < 10) {
        return number;
    }
    return number % 10 + sum_digits(number / 10);
}

int main() {
    std::cout << sum_digits_loop(4096) << " " << sum_digits(4096) << "\n";
    return 0;
}
```

    19 19

Both versions give 19 for 4096. The loop version is the one you would
normally write. The recursive version shows the idea more directly:
`4096` is `6 + sum_digits(409)`.

::: warn
Without a stopping case, or with one that is never reached, a recursive
function calls itself until the stack is full. The program then crashes,
usually with `Segmentation fault`. Every call must bring the argument
closer to the stopping case: `n - 1` does, `n + 1` does not.
:::

::: try-this
Add a function `perimeter(width, height)` to
`exercises/12/01-functions.cpp` and print the result for the same room.
:::

::: try-this
In `exercises/12/12-factorial.cpp`, call `factorial(6, 0)`, and change
the label `"4! = "` to `"6! = "` so that the last line matches. How many
lines does the trace have? Then change the stopping test to `n == 0`
and run `factorial(4, 0)` again. Which calls are added, and does the
result change?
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
three times. The output must stay the same, with each label centred.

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
