# 12. Numbers and math

Chapter 11 stored numbers in variables. This chapter computes with them:
the arithmetic operators, the difference between whole-number and
decimal division, converting between `int` and `double`, short ways to
update a variable, the functions in `<math.h>`, the limits of `int`, and
random numbers. Games need all of these, starting with the Number Guess
project in Part 4.

Short examples again show only the lines inside `main`.

## Arithmetic operators

| Operator | Meaning | Example | Result |
|---|---|---|---|
| `+` | addition | `7 + 2` | `9` |
| `-` | subtraction | `7 - 2` | `5` |
| `*` | multiplication | `7 * 2` | `14` |
| `/` | division | `7 / 2` | `3` |
| `/` | division | `7.0 / 2` | `3.5` |
| `%` | remainder | `7 % 2` | `1` |

They work on typed numbers, on variables, and on any mix of the two:

```c
int width = 6;
int height = 4;
int area = width * height;
printf("Area: %d\n", area);
printf("Perimeter: %d\n", 2 * (width + height));
```

Output:

    Area: 24
    Perimeter: 20

Spaces around operators are not required, `width*height` works too, but
they make expressions easier to read.

## Division with whole numbers

`/` between two `int` values gives an `int`. The part after the decimal
point is **cut off**, not rounded: `7 / 2` is `3`, `9 / 10` is `0`. With
negative numbers it cuts toward zero, so `-7 / 2` is `-3`.

`%`, the **remainder** operator (also called *modulo*), gives what is
left over after that division: `7 % 2` is `1`, because 2 fits into 7
three times with 1 left over. With a negative number on the left, the
remainder is negative too: `-7 % 2` is `-1`. `%` works only on whole
numbers. In a format string it is still written `%%`, so printing the
expression `7 % 2` with a label looks like this:

```c
printf("7 %% 2 = %d\n", 7 % 2);
```

`/` and `%` together split a quantity into larger and smaller units:

```c
int minutes = 135;
printf("%d minutes = %d h %d min\n", minutes, minutes / 60, minutes % 60);
```

Output:

    135 minutes = 2 h 15 min

Two other common uses of `%`: `n % 2` is `0` for even numbers and `1`
for positive odd ones, and `n % 10` is the last digit of a positive
number.

::: warn
Dividing an `int` by zero, with `/` or `%`, stops the program on the
spot, and the shell reports `Floating point exception` (possibly
followed by `(core dumped)`). GCC warns only when it can see the zero
in the code, such as `10 / 0`; with a variable that happens to hold `0`,
it cannot. Chapter 16 shows how to check a value before dividing.
:::

## Order of operations

C follows the order from mathematics. `*`, `/` and `%` are done before
`+` and `-`. Operators of the same level go from left to right. Brackets
override both:

```c
printf("2 + 3 * 4 = %d\n", 2 + 3 * 4);      // * before +
printf("(2 + 3) * 4 = %d\n", (2 + 3) * 4);  // brackets first
printf("10 - 4 - 3 = %d\n", 10 - 4 - 3);    // left to right
```

Output:

    2 + 3 * 4 = 14
    (2 + 3) * 4 = 20
    10 - 4 - 3 = 3

When you are not sure of the order, add brackets. They cost nothing and
tell the next reader what you meant.

::: try-this
Open `exercises/12/01-arithmetic.c`. Before you run it, write down what
you expect each line to print. Then compile, run, and compare. Add a line
that prints `-7 / 2` and `-7 % 2`.
:::

## Mixing `int` and `double`

When one side of an operator is a `double`, the other side is converted
to `double` first, and the result is a `double`. So `7.0 / 2` is `3.5`.
The trap is that C looks only at the two values of each operator, not at
where the result goes:

```c
int total = 7;
int count = 2;

double wrong = total / count;           // int / int: 3, then stored as 3.0
double right = (double)total / count;   // double / int: 3.5

printf("wrong: %.2f\n", wrong);
printf("right: %.2f\n", right);
```

Output:

    wrong: 3.00
    right: 3.50

In the first line `total / count` is `int / int`, so the result is `3`.
Only then is it stored in the `double`, as `3.0`. The `.5` was already
lost.

The fix in the second line is a **cast**: a type name in brackets in
front of a value, `(double)total`. It produces that value converted to
the named type. Now the division is `double / int`, which is a `double`
division. The cast applies to `total` alone; `total` itself stays an
`int`.

A cast to `int` goes the other way and cuts off the decimal part, exactly
as when you assign a `double` to an `int`:

```c
double price = 3.99;
int whole = (int)price;                 // the decimal part is cut off
printf("(int)%.2f = %d\n", price, whole);
```

Output:

    (int)3.99 = 3

These examples are in `exercises/12/02-division-and-casts.c`.

::: note
Writing the cast is clearer than relying on the automatic conversion,
even where both give the same result. `int whole = price;` compiles
without a warning under `-Wall -Wextra`, and a reader cannot tell whether
the lost decimals were intended. `(int)price` says they were.
:::

`%` does not accept a `double` at all. As in Chapter 11, imagine each
example with an error is inside `main` in a file, this time called
`nums.c`:

```c
double price = 7.5;
printf("%d\n", price % 2);
```

    nums.c: In function 'main':
    nums.c:5:26: error: invalid operands to binary % (have 'double' and 'int')
        5 |     printf("%d\n", price % 2);
          |                          ^

*Operands* are the values an operator works on. *Binary* here means the
operator takes two of them.

## Decimals are approximate

A `double` stores most decimal numbers only approximately, because it
stores them in binary. Normally you do not see this, because `%.2f`
rounds the output:

```c
printf("%.2f\n", 0.1 + 0.2);
printf("%.20f\n", 0.1 + 0.2);
```

Output:

    0.30
    0.30000000000000004441

The error is tiny, but it is why money in real programs is often counted
in whole cents with `int`, and why two `double` values that "should" be
equal sometimes are not. For printing, `%.2f` is enough.

## Updating a variable

Changing a variable based on its own value is so common that C has a
short form for it. These pairs do the same thing:

| Long form | Short form |
|---|---|
| `gold = gold + 50;` | `gold += 50;` |
| `gold = gold - 30;` | `gold -= 30;` |
| `gold = gold * 2;` | `gold *= 2;` |
| `gold = gold / 4;` | `gold /= 4;` |
| `gold = gold % 7;` | `gold %= 7;` |

These are **compound assignments**. There is no space inside the
operator: `+=`, not `+ =`.

Adding or subtracting exactly one is more common still, and has its own
operators, **increment** `++` and **decrement** `--`:

```c
int lives = 3;
lives++;                    // one more
printf("lives = %d\n", lives);
lives--;                    // one less
lives--;
printf("lives = %d\n", lives);
```

Output:

    lives = 4
    lives = 2

::: note
`++` and `--` can also stand in front, `++lives`, and can be used inside
a larger expression, where the two positions behave differently. Code
that does this is hard to read and easy to get wrong. This book uses
`++` and `--` only on their own, as a statement such as `lives++;`. On
its own, `lives++;` and `++lives;` do the same thing.
:::

::: try-this
Open `exercises/12/03-updating.c`. It runs `gold` through `+=`, `-=`,
`*=` and `/=`. Trace the value of `gold` by hand first, then run it to
check. Change `gold /= 4;` to `gold /= 3;` and explain the new result.
:::

## The math library: `<math.h>`

For anything beyond the five operators, the standard library has
functions declared in the header `<math.h>`. They take `double` values
and return a `double`:

| Function | Gives | Example | Result |
|---|---|---|---|
| `sqrt(x)` | square root | `sqrt(16)` | `4.0` |
| `pow(x, y)` | `x` to the power `y` | `pow(2, 10)` | `1024.0` |
| `fabs(x)` | absolute value | `fabs(-4.2)` | `4.2` |
| `round(x)` | nearest whole number, halves away from zero | `round(2.5)` | `3.0` |
| `floor(x)` | nearest whole number below | `floor(2.5)` | `2.0` |
| `ceil(x)` | nearest whole number above | `ceil(2.5)` | `3.0` |

```c
printf("sqrt(16)    = %.2f\n", sqrt(16));
printf("pow(2, 10)  = %.2f\n", pow(2, 10));
printf("fabs(-4.2)  = %.2f\n", fabs(-4.2));
printf("round(2.5)  = %.2f\n", round(2.5));
printf("floor(2.5)  = %.2f\n", floor(2.5));
printf("ceil(2.5)   = %.2f\n", ceil(2.5));
printf("round(-2.5) = %.2f\n", round(-2.5));
printf("floor(-2.5) = %.2f\n", floor(-2.5));
printf("ceil(-2.5)  = %.2f\n", ceil(-2.5));
```

Output:

    sqrt(16)    = 4.00
    pow(2, 10)  = 1024.00
    fabs(-4.2)  = 4.20
    round(2.5)  = 3.00
    floor(2.5)  = 2.00
    ceil(2.5)   = 3.00
    round(-2.5) = -3.00
    floor(-2.5) = -3.00
    ceil(-2.5)  = -2.00

This is `exercises/12/04-math-functions.c`. A few points:

- The results are `double`, even when there is nothing after the point,
  so they are printed with `%f` or `%.2f`. To get an `int`, cast the
  result: `int rounded = (int)round(x);`.
- `floor` always goes down and `ceil` always goes up, which for negative
  numbers means away from and toward zero: `floor(-2.5)` is `-3`.
- C has no power operator. `^` exists but means something unrelated: it
  combines the individual bits of two numbers, which this book does not
  use. `2 ^ 10` compiles and gives `8`, with a warning from GCC:
  `result of '2^10' is 8`. Use `pow`.
- For the absolute value of an `int`, use `abs` from `<stdlib.h>`.
  `fabs` is for `double`.

The `#include` goes at the top, next to `<stdio.h>`:

```c
#include <math.h>
#include <stdio.h>
```

### Linking with `-lm`

The compile line for a program that uses `<math.h>` ends with `-lm`:

    gcc -std=c17 -Wall -Wextra -pedantic -o mathfn exercises/12/04-math-functions.c -lm

`-lm` tells GCC to **link** the math library, the file that contains the
code of `sqrt`, `pow` and the others. The header only describes the
functions; the library holds them. On Linux the math library is a
separate file, and without `-lm` the build fails at the last step:

    undefined reference to `sqrt'

`04-math-functions.c` is an exception that can be confusing: it builds
even without `-lm`. Every call in it has fixed values, such as
`sqrt(16)`, and GCC works out those results itself while compiling, so
the program never calls the library. A call on a value known only when
the program runs, such as a variable, needs the library, and then
`-lm` is required. The `// Compile:` lines in this book always end with
`-lm` when the file uses `<math.h>`, so the command works whatever the
calls look like. It has to come **after** the `.c` file name.

## How big can an `int` get?

Chapter 11 showed that an `int` takes 4 bytes. That gives it a fixed
range, and the header `<limits.h>` names both ends: `INT_MIN` and
`INT_MAX`. For larger whole numbers there is `long long`, 8 bytes,
printed with `%lld`, with limits `LLONG_MIN` and `LLONG_MAX`:

```c
printf("int:       %d to %d\n", INT_MIN, INT_MAX);
printf("long long: %lld to %lld\n", LLONG_MIN, LLONG_MAX);
```

Output:

    int:       -2147483648 to 2147483647
    long long: -9223372036854775808 to 9223372036854775807

About plus or minus 2.1 billion for `int`, and 9.2 billion billion for
`long long`. Both types have these sizes on Linux and on Windows.

::: note
C also has a type called `long`. On 64-bit Linux, and so in WSL, it is
8 bytes, the same as `long long`. With Windows compilers it is 4 bytes,
the same as `int`. Code that relies on `long` for large numbers breaks
when it moves to Windows. This book uses `long long` when `int` is too
small, because it is 8 bytes on both.
:::

Going past the end is called **overflow**. For `int`, the C standard
says the result of an overflow is **undefined behavior**: the standard
puts no requirement at all on what the program does. GCC warns when it
can see the overflow in the code:

```c
int coins = INT_MAX + 1;
printf("%d\n", coins);
```

    nums.c: In function 'main':
    nums.c:5:25: warning: integer overflow in expression of type 'int' results in '-2147483648' [-Woverflow]
        5 |     int coins = INT_MAX + 1;
          |                         ^

When the values come from variables, there is no warning.
`exercises/12/05-limits.c` does the same addition at run time:

```c
long long big = INT_MAX;
big = big + 1;              // fits easily in a long long
printf("INT_MAX + 1 as long long: %lld\n", big);

int coins = INT_MAX;
coins = coins + 1;          // overflow: undefined behavior
printf("INT_MAX + 1 as int: %d\n", coins);
```

Output:

    INT_MAX + 1 as long long: 2147483648
    INT_MAX + 1 as int: -2147483648

On a typical PC the `int` **wraps around** to the most negative value: a
player with 2147483647 coins finds one more and is suddenly in debt.
"Typical" is the point: undefined behavior may give this result today and
a different one with other compiler options. Do not rely on it. Choose a
type large enough for the values the program will handle.

## Random numbers

Games need numbers that cannot be predicted: a die roll, a secret number
to guess. The standard library has `rand`, in `<stdlib.h>`. Each call
returns a new whole number from `0` up to `RAND_MAX`.

These numbers are not truly random. `rand` computes each one from the
previous one, starting from a value called the **seed**. The same seed
gives the same sequence every time the program runs. To get a different
sequence each run, seed the generator once, at the start of `main`, with
the current time:

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand(time(NULL));          // seed once, at the start

    printf("rand():          %d\n", rand());
    printf("RAND_MAX:        %d\n", RAND_MAX);
    printf("die (1 to 6):    %d\n", rand() % 6 + 1);
    printf("1 to 100:        %d\n", rand() % 100 + 1);
    return 0;
}
```

Output (one run):

    rand():          1305050472
    RAND_MAX:        2147483647
    die (1 to 6):    6
    1 to 100:        62

This is `exercises/12/06-random.c`. What each part does:

- `time(NULL)`, from `<time.h>`, returns the current time as a number of
  seconds. `NULL` means "nothing": `time` can also store the time
  somewhere else, and `NULL` says not to. Chapter 26 explains it; until
  then, write `time(NULL)` as it is.
- `srand(...)` sets the seed. Call it **once**, at the start. Calling it
  before every `rand()` resets the sequence each time, and within the
  same second every call then returns the same number.
- `rand() % 6` is the remainder after dividing by 6, which is always
  `0` to `5`. Adding `1` shifts it to `1` to `6`. In general,
  **`rand() % n + 1`** gives a whole number from `1` to `n`.

`RAND_MAX` is the largest number `rand` can return. With glibc, the C
library on Ubuntu, it is 2147483647, the same as `INT_MAX`. The C
standard only promises at least 32767, and some C libraries stop there.
The `rand() % n + 1` pattern works with either, as long as `n` is much
smaller than `RAND_MAX`.

::: try-this
Compile and run `exercises/12/06-random.c` several times. Then put `//`
in front of the `srand` line, compile, and run it several times again.
What changes? Run it twice within the same second with `srand` back in:
what happens then?
:::

::: note
`rand` is good enough for games and exercises. It is not suitable for
anything where an attacker must not guess the numbers, such as passwords
or security tokens.
:::

## Homework

Homework files are in `exercises/12/homework/`. Each starter compiles and
prints a placeholder line; replace it with your own code. Some starters
already print their variables, so they compile without an unused-variable
warning. Problem 4 needs two more `#include` lines, and the Challenge
needs `<math.h>` and `-lm`, as their top comments say.

::: homework
### Problem 1 — A wallet

Open `exercises/12/homework/01-wallet.c`. `gold` starts at 100. Using
`+=`, `-=` and `*=`, apply these changes in order, printing `gold` after
each: you find 40 gold, you buy a sword for 25, a spell doubles your
gold. The output must be exactly:

    Start: 100
    Found 40: 140
    Bought a sword: 115
    Doubled: 230

### Problem 2 — An average

Open `exercises/12/homework/02-average.c`. Three `int` variables hold the
scores 7, 8 and 8. Below the `Scores` line, print their average with two
digits after the point:

    Average: 7.67

Keep the scores as `int`. If you get `7.00`, reread "Mixing `int` and
`double`".

### Problem 3 — Hours, minutes, seconds

Open `exercises/12/homework/03-time-split.c`. `total_seconds` is 7384.
Using `/` and `%`, print this line below the `Total` line:

    7384 s = 2 h 3 min 4 s

Do not type 2, 3 or 4 yourself. The program must still be right when you
change `total_seconds`; try 3661 and 59.

### Problem 4 — Roll two dice

Open `exercises/12/homework/04-two-dice.c`. Roll two six-sided dice,
each into its own variable, and print the rolls and their total, for
example:

    Die 1: 4
    Die 2: 6
    Total: 10

Seed the generator with `srand(time(NULL))` so each run is different.

### Challenge — The hypotenuse

Open `exercises/12/homework/05-hypotenuse.c`. `a` and `b` are the two
short sides of a right triangle, 5 and 7. The long side `c` is the
square root of `a*a + b*b`. Print exactly:

    a = 5, b = 7
    c = 8.60
    c rounded = 9

The last value must be printed from an `int` variable: round `c`, then
cast the result.
:::

Stuck or finished? Open the
[homework solutions page](12-numbers-and-math-solutions.html).
