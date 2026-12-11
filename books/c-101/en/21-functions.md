# 21. Functions

You have called functions since Chapter 07: `printf`, `puts`, `strlen`,
`atoi`, `fgets`, `isdigit`. Each one does one job behind a name, and you
use it without reading its code. Now you write your own. A function is
the named step from Chapter 05 turned into code: a few lines with a name,
which you run by writing that name.

Functions give you three things:

- **Reuse.** Write the lines once, call them as often as you need.
- **Names.** `if (is_prime(n))` says what it checks; the loop that does
  the checking can live somewhere else.
- **One place to fix.** A bug in a function is fixed once, for every
  call.

Every example is a complete program in `exercises/21/`.

## Defining and calling

This is `exercises/21/01-first-function.c`:

```c
// Chapter 21 example: define a function and call it three times.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o first-function exercises/21/01-first-function.c
// Run:     ./first-function

#include <stdio.h>

void print_rule(void) {
    puts("--------------------");
}

int main(void) {
    print_rule();
    puts("Keiko Tanaka");
    puts("Level 12 ranger");
    print_rule();
    puts("Gold: 40");
    print_rule();
    return 0;
}
```

Output:

    --------------------
    Keiko Tanaka
    Level 12 ranger
    --------------------
    Gold: 40
    --------------------

The **definition** has two parts. The first line is the *head*:

    void print_rule(void)

- **`void`** before the name is the **return type**: what the function
  hands back when it is done. `void` means nothing.
- **`print_rule`** is the name. The same rules as for variables apply
  (Chapter 11), and this book uses snake_case for both.
- **`(void)`** is the list of **parameters**, the values the function
  takes. `void` here means it takes none.

The *body* between `{` and `}` holds the statements, just like the body
of `main`.

A **call** is the name followed by parentheses and a semicolon:
`print_rule();`. The program jumps into the function, runs its body from
top to bottom, and comes back to the line after the call. Here that
happens three times, so the rule is printed three times, and the line of
dashes is written in one place only. To make the rule longer, you change
one string.

Now you can see what the frame from Chapter 07 is. `int main(void) {
... }` is an ordinary function definition: it takes nothing and returns
an `int`. `main` is the one function that the system calls for you when
the program starts. Every other function runs only when something calls
it.

::: note
Write `(void)` for a function without parameters, not empty parentheses.
In C17, `void print_rule()` means "the parameters are not stated", and
GCC then does not check the calls: `print_rule(5);` compiles without a
single warning. With `(void)`, the same call is an error.
:::

### Where functions go

A function is defined **outside** every other function, at the top level
of the file. In this chapter each one sits above `main`. Defining one
inside `main` is not standard C. GCC accepts it as an extension of its
own, and `-pedantic` warns:

    nested.c: In function 'main':
    nested.c:4:5: warning: ISO C forbids nested functions [-Wpedantic]
        4 |     void greet(void) {
          |     ^~~~

Move the definition out of `main`, and the warning goes away.

## Parameters

A function that always does exactly the same thing is of limited use.
**Parameters** let the caller pass values in. This is
`exercises/21/02-parameters.c`:

```c
// Chapter 21 example: a function with two parameters.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parameters exercises/21/02-parameters.c
// Run:     ./parameters

#include <stdio.h>

void print_row(char symbol, int width) {
    for (int i = 0; i < width; i++) {
        putchar(symbol);
    }
    putchar('\n');
}

int main(void) {
    print_row('*', 3);
    print_row('*', 6);
    print_row('=', 12);

    int stars = 4;
    print_row('#', stars * 2);
    return 0;
}
```

Output:

    ***
    ******
    ============
    ########

`print_row` takes two parameters, a `char` named `symbol` and an `int`
named `width`. Each parameter has its own type, separated by commas.
`char symbol, width` does not work: GCC stops with
`unknown type name 'width'`. `putchar`
from `<stdio.h>` prints a single character.

Two words for two things:

- A **parameter** is the variable in the definition: `symbol`, `width`.
- An **argument** is the value in the call: `'*'` and `3`.

When the call runs, each parameter starts with the value of its
argument. The arguments are matched **by position**: the first argument
goes to the first parameter, the second to the second. An argument can
be any expression of the right type: a literal, a variable, or a
calculation like `stars * 2`, which is worked out first and passed as
`8`.

The number of arguments must match. Change the first call to
`print_row(3);` and GCC stops:

    exercises/21/02-parameters.c: In function 'main':
    exercises/21/02-parameters.c:15:5: error: too few arguments to function 'print_row'; expected 2, have 1
       15 |     print_row(3);
          |     ^~~~~~~~~
    exercises/21/02-parameters.c:7:6: note: declared here
        7 | void print_row(char symbol, int width) {
          |      ^~~~~~~~~

The `note` points to the definition, so you can see which parameters the
function expects. A call with three arguments gives `too many arguments`
in the same way.

::: try-this
In `exercises/21/02-parameters.c`, swap the two arguments of one call:
`print_row(3, '*');`. It compiles without a warning. Run it and explain
why the first line looks empty. (Hint: `3` becomes a `char`, character
code 3, which does not show on screen, and `'*'` is the number 42,
Chapter 13.)
:::

## `return`: handing a value back

`printf` only prints. `strlen` hands back a number that the caller can
store, compare or print. To hand a value back, give the function a
return type other than `void`, and end it with **`return`** and the
value. This is `exercises/21/03-return-values.c`:

```c
// Chapter 21 example: functions that return a value.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o return-values exercises/21/03-return-values.c
// Run:     ./return-values

#include <stdio.h>

int square(int n) {
    return n * n;
}

int larger(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

double to_fahrenheit(double celsius) {
    return celsius * 9.0 / 5.0 + 32.0;
}

int main(void) {
    int area = square(7);
    printf("A 7 by 7 square has area %d\n", area);

    printf("Larger of 12 and 30: %d\n", larger(12, 30));
    printf("Larger of -5 and -9: %d\n", larger(-5, -9));

    printf("25.0 C is %.1f F\n", to_fahrenheit(25.0));
    printf("Sum of two squares: %d\n", square(3) + square(4));
    return 0;
}
```

Output:

    A 7 by 7 square has area 49
    Larger of 12 and 30: 30
    Larger of -5 and -9: -5
    25.0 C is 77.0 F
    Sum of two squares: 25

`int square(int n)` reads: *takes an `int` named `n`, returns an `int`*.
A call to a function that returns a value **is** that value, so it can
go anywhere a value can go: on the right side of `=`, as an argument to
`printf`, or in a calculation like `square(3) + square(4)`.

`return` does two things: it sets the value, and it **ends the function
at once**. In `larger`, when `a > b` is true, `return a;` leaves the
function, and `return b;` never runs. So the `if` needs no `else`.

The value is converted to the return type, as in an assignment
(Chapter 12). A function declared to return `int` that does
`return 2.9;` hands back `2`.

A `void` function can also use `return`, without a value: `return;`
ends it early. You will see that below.

If the caller ignores the returned value, as in a line with only
`square(7);`, the value is thrown away. GCC does not warn: `printf` also
returns a value (the number of characters it wrote), and nobody uses it.

## Two warnings that come with functions

`exercises/21/04-two-warnings.c` has two mistakes on purpose:

```c
int sign(int n) {
    if (n > 0) {
        return 1;
    } else if (n < 0) {
        return -1;
    }
}

void greet(int times) {
    puts("Hello!");
}
```

GCC compiles it, with two warnings:

    exercises/21/04-two-warnings.c: In function 'greet':
    exercises/21/04-two-warnings.c:18:16: warning: unused parameter 'times' [-Wunused-parameter]
       18 | void greet(int times) {
          |            ~~~~^~~~~
    exercises/21/04-two-warnings.c: In function 'sign':
    exercises/21/04-two-warnings.c:16:1: warning: control reaches end of non-void function [-Wreturn-type]
       16 | }
          | ^

**`unused parameter 'times'`** comes from `-Wextra`. `greet` takes a
number and never uses it, so `greet(3)` prints `Hello!` once, not three
times. Either the body is missing a loop, or the parameter should not be
there. Both are bugs, and the warning cannot tell which; you decide.

**`control reaches end of non-void function`** is the more dangerous
one. "Control" is the point where the program is running. For `n == 0`,
neither test is true, the program runs past both `return`s and reaches
the closing `}` of a function that promised an `int`. There is no value
to hand back, and the caller gets whatever happens to be lying around.
The program prints:

    sign(8) = 1
    sign(-3) = -1
    sign(0) = 14
    Hello!

`14` is not a sign. On another machine, or with other compiler options,
it is a different number. Every path through a non-`void` function must
end in a `return`. Here, `return 0;` after the `if` chain fixes it.

::: try-this
Fix both functions in `exercises/21/04-two-warnings.c`: add the missing
`return 0;` to `sign`, and give `greet` a loop that prints `Hello!`
`times` times. Compile until there are no warnings, and run it.
:::

## Declare before use: prototypes

C reads a file from top to bottom. When it meets a call, it must already
know the function: its name, its parameters and its return type. That is
why the functions so far sit above `main`. This is
`exercises/21/05-prototype.c`:

```c
// Chapter 21 example: a prototype lets main come first.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o prototype exercises/21/05-prototype.c
// Run:     ./prototype

#include <stdio.h>

int cube(int n);

int main(void) {
    printf("3 cubed is %d\n", cube(3));
    printf("10 cubed is %d\n", cube(10));
    return 0;
}

int cube(int n) {
    return n * n * n;
}
```

Output:

    3 cubed is 27
    10 cubed is 1000

`int cube(int n);` is a **prototype**, also called a **declaration**:
the head of the function followed by a semicolon instead of a body. It
tells the compiler *a function `cube` exists, it takes an `int` and
returns an `int`; its body comes later*. With that, `main` can call
`cube` before the definition. The prototype and the definition must
agree on the types.

Delete the prototype line, compile, and GCC stops:

    exercises/21/05-prototype.c: In function 'main':
    exercises/21/05-prototype.c:9:31: error: implicit declaration of function 'cube' [-Wimplicit-function-declaration]
        9 |     printf("3 cubed is %d\n", cube(3));
          |                               ^~~~

The same message as a misspelled `printf` in Chapter 10. There it meant
"no such function"; here the function exists, but further down. GCC has
not read that far yet. Two fixes: move the definition above the call, or
add a prototype.

Prototypes let you put `main` first, so the file reads from the big
picture to the details. They are also needed when two functions call
each other, since one of them has to come first. Chapter 25 moves
prototypes into a header file, which is what `#include <stdio.h>`
brings in: the prototypes of `printf`, `puts` and the rest.

In this book, small programs define their functions above `main` and
use no prototypes. When a program has a prototype, it is because the
order needs it.

## Pass by value: the function gets a copy

What happens when a function changes a parameter? This is
`exercises/21/06-pass-by-value.c`:

```c
// Chapter 21 example: a function gets a copy of each argument.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o pass-by-value exercises/21/06-pass-by-value.c
// Run:     ./pass-by-value

#include <stdio.h>

void add_bonus(int score) {
    score += 10;
    printf("Inside add_bonus: %d\n", score);
}

int with_bonus(int score) {
    return score + 10;
}

int main(void) {
    int score = 70;

    add_bonus(score);
    printf("After add_bonus: %d\n", score);

    score = with_bonus(score);
    printf("After with_bonus: %d\n", score);
    return 0;
}
```

Output:

    Inside add_bonus: 80
    After add_bonus: 70
    After with_bonus: 80

`add_bonus` changed its `score` to 80, and `main`'s `score` stayed at
70. The two variables have the same name, but they are two separate
variables. When `add_bonus(score)` runs, C takes the **value** of
`main`'s `score`, 70, and puts a copy of it into the parameter. The
function works on the copy, and the copy is gone when the function
returns. This is called **pass by value**, and in C every argument is
passed this way.

So a function cannot change a variable of its caller by changing its
parameter. When you want a new value, **return** it and let the caller
store it, as `score = with_bonus(score);` does. That line also shows the
whole flow on one line: the old value goes in, the new value comes out,
and the caller decides where it goes.

Chapter 26 introduces pointers, which let a function change a variable
of its caller on purpose. Until then, values go in through parameters
and come out through `return`.

## Functions that answer yes or no

A function that returns a `bool` (from `<stdbool.h>`, Chapter 11) turns
a test into a name. Name such functions as a question: `is_prime`,
`is_vowel`, `has_key`. Then the call reads well inside an `if`. This is
`exercises/21/07-is-prime.c`:

```c
// Chapter 21 example: a function that returns a bool, with early returns.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o is-prime exercises/21/07-is-prime.c
// Run:     ./is-prime

#include <stdbool.h>
#include <stdio.h>

bool is_prime(int n) {
    if (n < 2) {
        return false;
    }
    for (int d = 2; d * d <= n; d++) {
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}

int main(void) {
    printf("Primes up to 50:");
    for (int n = 1; n <= 50; n++) {
        if (is_prime(n)) {
            printf(" %d", n);
        }
    }
    printf("\n");
    return 0;
}
```

Output:

    Primes up to 50: 2 3 5 7 11 13 17 19 23 29 31 37 41 43 47

A prime is a whole number above 1 that only 1 and itself divide. The
function is built from **early returns**:

- **The guard first.** `n < 2` is the easy case: not a prime, return
  `false` at once. The rest of the function can assume `n` is at least
  2. A check like this at the top of a function is called a **guard**.
- **Return as soon as the answer is known.** The first divisor found
  proves that `n` is not a prime. `return false;` ends the loop and the
  function in one step; no found flag, no `break`.
- **The last line is the "nothing found" case.** The program only gets
  past the loop when no divisor was found, so `return true;`.

`d * d <= n` stops the loop early: if `n` has a divisor larger than its
square root, it also has one smaller than it, which the loop has already
tried.

Compare this with the search pattern in Chapter 20, which needed a flag,
a `break` and an `if` after the loop. Inside a function, `return` does
all three. In `main`, the call `is_prime(n)` stands alone in the `if`,
as a `bool` does (Chapter 17).

## `return` leaves every loop at once

Chapter 19 found the first pair of digits whose product is 12. The
inner `break` only left the inner loop, so the outer loop needed a
`found` flag in its condition. Inside a function, `return` leaves the
function, and every loop in it, in one step. This is
`exercises/21/08-return-from-loops.c`:

```c
// Chapter 21 example: return leaves every loop in the function at once.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o return-loops exercises/21/08-return-from-loops.c
// Run:     ./return-loops

#include <stdio.h>

void print_first_pair(int product) {
    for (int a = 1; a <= 9; a++) {
        for (int b = 1; b <= 9; b++) {
            if (a * b == product) {
                printf("%d = %d x %d\n", product, a, b);
                return;
            }
        }
    }
    printf("%d is not a product of two digits\n", product);
}

int main(void) {
    print_first_pair(12);
    print_first_pair(81);
    print_first_pair(13);
    return 0;
}
```

Output:

    12 = 2 x 6
    81 = 9 x 9
    13 is not a product of two digits

`return;` without a value works in a `void` function. On a match, the
function prints the pair and ends: both loops stop, and the "not a
product" line after them is skipped. That line only runs when both
loops finished without a match. The same shape, "return from inside the
loops on success, handle failure after them", works for any search.

## Reading input in a function

The read-validate-repeat loop from Chapter 20 is several lines long, and
a program that asks for three numbers would repeat it three times. Move
it into a function, and each question is one call. This is
`exercises/21/09-read-in-range.c`:

```c
// Chapter 21 example: the read-validate-repeat loop moved into a function.
// read_in_range returns a number from low to high, or low - 1 when the
// input has run out.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-range exercises/21/09-read-in-range.c
// Run:     ./read-range

#include <stdbool.h>
#include <stdio.h>

int read_in_range(int low, int high) {
    char line[50] = "";
    int number = 0;

    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return low - 1;
        }
        if (sscanf(line, "%d", &number) == 1 && number >= low && number <= high) {
            return number;
        }
        printf("Enter a number from %d to %d: ", low, high);
    }
}

int main(void) {
    printf("Level (1 to 99): ");
    int level = read_in_range(1, 99);
    if (level < 1) {
        puts("No level given.");
        return 1;
    }

    printf("Lives (1 to 5): ");
    int lives = read_in_range(1, 5);
    if (lives < 1) {
        puts("No lives given.");
        return 1;
    }

    printf("Starting at level %d with %d lives\n", level, lives);
    return 0;
}
```

A session:

    Level (1 to 99): abc
    Enter a number from 1 to 99: 150
    Enter a number from 1 to 99: 12
    Lives (1 to 5): 9
    Enter a number from 1 to 5: 3
    Starting at level 12 with 3 lives

And one where the input ends (Ctrl+D) at the second question:

    Level (1 to 99): 12
    Lives (1 to 5): 
    No lives given.

Points to notice:

- **Two ways out, both `return`.** A valid number returns it, the end of
  input returns `low - 1`. The `while (true)` loop has no `break`, and
  GCC does not warn about a missing `return` at the end: it can see that
  the loop never ends by itself.
- **A value that means "no answer".** The function can only return one
  `int`. Every valid answer is from `low` to `high`, so `low - 1` cannot
  be mistaken for one. The caller checks for it, prints a message and
  ends the program with `return 1;`. A `return` in `main` ends the whole
  program; a `return` in `read_in_range` only ends the function.
- **The caller prints the question.** The function cannot know whether
  it is asking for a level or for lives. Passing the text of the question
  as a parameter needs arrays and pointers (Chapters 22 and 27), so for
  now the first prompt is printed by `main`, and the function prints the
  repeat prompt, which only needs the numbers.
- **The function has its own variables.** `line` and `number` exist
  inside `read_in_range` only. `main` cannot see them, and each call
  starts with fresh ones. Chapter 24 covers where a variable can be
  used, and how long it lives.

## Naming functions and giving each one job

Function names follow the same snake_case as variables. A few habits
make them easier to read:

- **Name a function with a verb** for what it does: `print_row`,
  `read_in_range`, `add_bonus`. A function that returns a computed
  value can also be named after the value: `square`, `larger`, `cube`.
- **Name a `bool` function as a question**: `is_prime`, `is_leap_year`.
- **One job per function.** If you need "and" to describe it, it is
  probably two functions. `read_in_range` reads a number; it does not
  also decide what the program does without one.
- **Return rather than print**, when the caller may want to do
  something else with the result. `square` returns the area, and the
  caller chooses how to show it. A function that prints can only print.
- **Keep it short.** When a function no longer fits on the screen, look
  for a step inside it that deserves its own name.

## A function that calls itself

A function can call any function, including itself. That is called
**recursion**. This is `exercises/21/10-factorial.c`:

```c
// Chapter 21 example: a recursive function, one that calls itself.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o factorial exercises/21/10-factorial.c
// Run:     ./factorial

#include <stdio.h>

long long factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main(void) {
    printf("4! = %lld\n", factorial(4));
    printf("10! = %lld\n", factorial(10));
    printf("20! = %lld\n", factorial(20));
    return 0;
}
```

Output:

    4! = 24
    10! = 3628800
    20! = 2432902008176640000

The factorial of `n` is `n` times the factorial of `n - 1`, and the
factorial of 1 is 1. The function says exactly that. Trace
`factorial(4)` by hand (Chapter 04):

    factorial(4) = 4 * factorial(3)
                       factorial(3) = 3 * factorial(2)
                                          factorial(2) = 2 * factorial(1)
                                                             factorial(1) = 1
                                          factorial(2) = 2 * 1 = 2
                       factorial(3) = 3 * 2 = 6
    factorial(4) = 4 * 6 = 24

Each call waits for the one it made, and each has its own `n`. Two parts
are required:

- **A base case** that returns without calling itself: `n <= 1`.
  Without it, the calls never stop.
- **A step towards the base case**: each call passes `n - 1`, so `n`
  gets smaller until it reaches 1.

::: warn
Every call that has not finished yet takes some memory, and that memory
is limited. A recursive function that goes a million calls deep, or one
with no base case, makes the program stop with
`Segmentation fault (core dumped)`. A function that adds the numbers
from 1 to `n` by calling itself works for `n` = 100000 on Ubuntu, and
crashes for `n` = 10000000. The loop from Chapter 20 does the same job
with no such limit. Use recursion only when you know the depth stays
small.
:::

## Homework

Homework starters are in `exercises/21/homework/`. Each one compiles and
runs as it is and prints a placeholder line, except Problem 4, which is
the "fix the error" kind. Write your functions above `main`.

::: homework
### Problem 1 — Box

Open `exercises/21/homework/01-box.c`. Write
`void print_row(char edge, char middle, int width)`, which prints
`edge`, then `width - 2` copies of `middle`, then `edge` again and a
newline. Call it four times from `main` to print a 10 by 4 box:

    +--------+
    |        |
    |        |
    +--------+

### Problem 2 — Leap year

Open `exercises/21/homework/02-leap-year.c`. Write
`bool is_leap_year(int year)`, which **returns** (not prints) whether
`year` is a leap year: divisible by 4, except years divisible by 100,
which are leap years only when they are also divisible by 400. Call it
for four years and print each result with `%d`:

    1900: 0
    2000: 1
    2024: 1
    2026: 0

### Problem 3 — Clamp

Open `exercises/21/homework/03-clamp.c`. Write
`int clamp(int x, int low, int high)`, which returns `low` when `x` is
below `low`, `high` when `x` is above `high`, and `x` otherwise. Test it
with three calls, one for each case:

    clamp(-5, 0, 100) = 0
    clamp(150, 0, 100) = 100
    clamp(42, 0, 100) = 42

### Problem 4 — Fix the functions

Open `exercises/21/homework/04-fix-the-functions.c`. It does not
compile: GCC reports errors for the two calls in `main`, and two
warnings for the functions below it. Fix every message without moving
`main`, so that the program compiles with no warnings and prints:

    Damage 12 -> health 88
    Damage 150 -> health 0
    Alive: 0

### Challenge — Clock

Open `exercises/21/homework/05-clock.c`. Read an hour from 0 to 23 and a
minute from 0 to 59, and print the time on a 12-hour clock:

    Hour (0 to 23): 15
    Minute (0 to 59): 7
    Time: 3:07 PM

Hour 0 is 12 AM, and hour 12 is 12 PM. Write two functions:
`read_in_range`, as in `exercises/21/09-read-in-range.c`, and
`void print_12_hour(int hour, int minute)`, which prints the `Time:`
line with a two-digit minute (`%02d`, Chapter 14). When the input runs
out, print `No time given.` and end with `return 1;`.
:::

Stuck or finished? Open the
[homework solutions page](21-functions-solutions.html).
