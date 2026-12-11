# 11. Variables and types

So far every value has been typed directly into a `printf` call. That
works, but a value needed in several places has to be retyped each time,
and a program cannot remember anything from one line to the next.
**Variables** fix both. A variable is a named place in memory that holds
a value. You write the value once, use the name wherever you need it, and
change it when the program needs to.

As in Chapter 09, short examples show only the lines that go inside
`main`.

## Declaring a variable

```c
int level = 7;
printf("Level: %d\n", level);
```

Output:

    Level: 7

The first line is a **declaration**. Read it from left to right:

- `int` is the **type**: what kind of value the variable holds. `int`
  means a whole number.
- `level` is the **name**. You pick it.
- `= 7` gives the variable its first value. This is called
  **initialising** the variable.
- `;` ends the statement, as always.

After that line, `level` stands for the value `7`. The `printf` call has
no quotes around `level`: quotes are for text you type, a name without
quotes means "the value in this variable".

A declaration can also leave out the value and assign it later:

```c
int level;
level = 7;
```

This works, but the variable has no proper value between the two lines.
The section on uninitialised variables below shows why that is risky.
Give a variable its value in the declaration whenever you can.

Several variables of the same type can be declared on one line,
separated by commas: `int x = 0, y = 0;`. This book declares one
variable per line, which is easier to read and to comment.

## Changing a variable

A variable's value can change. A plain `=`, without a type in front,
puts a new value in an existing variable. This is called
**assignment**:

```c
int hit_points = 95;
printf("HP: %d\n", hit_points);
hit_points = 60;
printf("HP: %d\n", hit_points);
```

Output:

    HP: 95
    HP: 60

The old value is gone; a variable holds one value at a time. `=` in C
does **not** mean "is equal to" as in mathematics. It means "put the
value on the right into the variable on the left". So this line, which
is nonsense in mathematics, is normal C:

```c
hit_points = hit_points - 10;
```

C computes the right side first, using the current value (`60 - 10`),
then stores the result `50` in `hit_points`. Chapter 12 has a shorter way
to write this.

The type is written only once, in the declaration. Writing it again
declares a second variable with the same name, which is an error.
Imagine each example is inside `main` in a file
called `vars.c`, starting on line 4:

```c
int score = 0;
int score = 50;
printf("%d\n", score);
```

    vars.c: In function 'main':
    vars.c:5:9: error: redefinition of 'score'
        5 |     int score = 50;
          |         ^~~~~
    vars.c:4:9: note: previous definition of 'score' with type 'int'
        4 |     int score = 0;
          |         ^~~~~

The other way round, using a variable that was never declared:

```c
score = 50;
printf("%d\n", score);
```

    vars.c: In function 'main':
    vars.c:4:5: error: 'score' undeclared (first use in this function)
        4 |     score = 50;
          |     ^~~~~
    vars.c:4:5: note: each undeclared identifier is reported only once for each function it appears in

A variable must be declared before the line that first uses it. C reads
the code from top to bottom.

::: try-this
Open `exercises/11/01-variables.c`. Compile and run it. Change the
starting value of `hit_points` to `120` and run it again. The second line
of output changes, the third still prints `60`. Why?
:::

## Types

Every variable in C has a type, fixed when it is declared. The type
decides what values fit in the variable, how much memory it takes, and
which `printf` placeholder prints it. Four types cover the first part of
this book:

| Type | Holds | Example | Placeholder |
|---|---|---|---|
| `int` | a whole number | `int level = 7;` | `%d` |
| `double` | a number with a decimal point | `double speed = 1.5;` | `%f`, `%.2f` |
| `char` | one character, in single quotes | `char grade = 'A';` | `%c` |
| `bool` | `true` or `false` | `bool alive = true;` | `%d` |

```c
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int level = 7;          // a whole number
    double speed = 1.5;     // a number with a decimal point
    char grade = 'A';       // one character, in single quotes
    bool alive = true;      // true or false

    printf("Level: %d\n", level);
    printf("Speed: %.2f\n", speed);
    printf("Grade: %c\n", grade);
    printf("Alive: %d\n", alive);   // a bool prints as 1 or 0
    return 0;
}
```

Output:

    Level: 7
    Speed: 1.50
    Grade: A
    Alive: 1

This is `exercises/11/02-types.c`. A few details:

- **`double`** is the name for a number with a decimal point. C also has
  a smaller type called `float`, with fewer correct digits. This book
  uses `double`.
- **`char`** holds exactly one character, written between single quotes.
  `'A'` is a `char`; `"A"` is a string. Chapter 13 shows what a `char`
  really is and how strings are stored.
- **`bool`** is not built into C the way `int` is. It comes from the
  header `<stdbool.h>`, which also defines `true` and `false`. Without
  the `#include`, GCC stops with `unknown type name 'bool'` and suggests
  the missing line. `printf` has no placeholder for `bool`, so it is
  printed with `%d`: `true` prints as `1` and `false` as `0`.

::: note
The order of the `#include` lines does not matter. This book sorts them
alphabetically, so `<stdbool.h>` comes before `<stdio.h>`.
:::

## A variable keeps its type

The value of a variable can change, its type cannot. An `int` holds only
whole numbers, from its declaration to the end of the program. What
happens when you give it something else depends on what that something
is.

A decimal number is **converted** to an `int` by cutting off everything
after the point, without any warning:

```c
int level = 7.9;
printf("%d\n", level);
```

Output:

    7

Not `8`: the `.9` is dropped, not rounded. GCC builds this without a
word, because C allows it. Chapter 12 shows how to round properly.

A string does not fit in an `int` at all, and GCC stops:

```c
int score = "fifty";
printf("%d\n", score);
```

    vars.c: In function 'main':
    vars.c:4:17: error: initialization of 'int' from 'char *' makes integer from pointer without a cast [-Wint-conversion]
        4 |     int score = "fifty";
          |                 ^~~~~~~

`char *` is how GCC names the type of a string literal; Chapter 26
explains the `*`. The part that matters now is `initialization of 'int'
from 'char *'`: the variable is an `int`, the value is not.

The placeholder must match the type too. `%d` with a `double` variable
compiles, with a warning, and prints a wrong number:

```c
double speed = 2;
printf("%d\n", speed);
```

    vars.c: In function 'main':
    vars.c:5:14: warning: format '%d' expects argument of type 'int', but argument 2 has type 'double' [-Wformat=]
        5 |     printf("%d\n", speed);
          |             ~^     ~~~~~
          |              |     |
          |              int   double
          |             %f

GCC even shows the fix: `%f` under the `%d`.

## Uninitialised variables

A variable declared without a value is **uninitialised**. C does not set
it to zero. It holds whatever bits were left in that piece of memory by
earlier work, often called **garbage**. Reading it gives an unpredictable
number.

::: try-this
Open `exercises/11/04-uninitialized.c`. It declares `int score;` and
prints it. Compile it. GCC builds the program but warns:

    exercises/11/04-uninitialized.c: In function 'main':
    exercises/11/04-uninitialized.c:13:5: warning: 'score' is used uninitialized [-Wuninitialized]
       13 |     printf("Score: %d\n", score);
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
    exercises/11/04-uninitialized.c:11:9: note: 'score' was declared here
       11 |     int score;
          |         ^~~~~

Run it. It may print `Score: 0`, or some large unrelated number. Either
way the value is an accident, and it can differ on another computer or
after an unrelated change to the program. Fix the file by changing the
declaration to `int score = 0;`, and compile again: the warning is gone.
:::

GCC does not catch every case. In longer programs the warning sometimes
appears as `may be used uninitialized [-Wmaybe-uninitialized]`, and
sometimes not at all. The reliable habit is to give every variable a
value where you declare it.

## Unused variables

A variable that is declared but never read is probably a mistake: a
leftover, or a typo in a name used elsewhere. `-Wall` reports it:

```c
int level = 7;
puts("hi");
```

    vars.c: In function 'main':
    vars.c:4:9: warning: unused variable 'level' [-Wunused-variable]
        4 |     int level = 7;
          |         ^~~~~

A variable that is assigned but never read gets a similar warning,
`set but not used`. Either use the variable or delete the line. This is
why some homework starters below already print their variables: an
unused variable would make the starter compile with a warning.

## Constants

Some values must never change while the program runs: the highest level
in a game, a tax rate, the number of seats in a room. Put `const` in
front of the declaration:

```c
const int MAX_LEVEL = 99;
const double TAX_RATE = 0.11;
int level = 7;

printf("Level %d of %d\n", level, MAX_LEVEL);
printf("Tax rate: %.2f\n", TAX_RATE);
```

Output:

    Level 7 of 99
    Tax rate: 0.11

A `const` variable must get its value in the declaration, because no
later assignment is allowed:

```c
const int MAX_LEVEL = 99;
MAX_LEVEL = 100;
printf("%d\n", MAX_LEVEL);
```

    vars.c: In function 'main':
    vars.c:5:15: error: assignment of read-only variable 'MAX_LEVEL'
        5 |     MAX_LEVEL = 100;
          |               ^

*Read-only* is GCC's word for `const`. Constant names are written in
`ALL_CAPS` with underscores, so a reader can see from the name alone that
the value never changes. A name such as `MAX_LEVEL` also explains what
the number `99` means, which a bare `99` in the middle of the code does
not.

::: try-this
Open `exercises/11/05-constants.c`. Compile and run it. Then remove the
`//` in front of `MAX_LEVEL = 100;`, compile again, and read the error.
:::

## How big is a type: `sizeof`

Each type takes a fixed number of **bytes** of memory. `sizeof` gives
that number, for a type or for a variable. Its result is printed with
the placeholder `%zu`:

```c
int level = 7;

printf("int:    %zu bytes\n", sizeof(int));
printf("double: %zu bytes\n", sizeof(double));
printf("char:   %zu byte\n", sizeof(char));
printf("bool:   %zu byte\n", sizeof(bool));
printf("level:  %zu bytes\n", sizeof level);    // a variable works too
```

Output:

    int:    4 bytes
    double: 8 bytes
    char:   1 byte
    bool:   1 byte
    level:  4 bytes

This is `exercises/11/03-sizes.c`. The size of a type limits what it can
hold: 4 bytes give an `int` a range of about plus or minus two billion.
Chapter 12 shows the exact limits and what happens past them. The C
standard fixes only `sizeof(char)` at 1; the other sizes depend on the
compiler and the computer, which is why `sizeof` exists. The values
above are what GCC gives on 64-bit Windows and Linux.

::: note
`sizeof` looks like a function but is an operator, part of the language.
The brackets are required around a type name, `sizeof(int)`, and
optional around a variable, `sizeof level`.
:::

## Variable names

You choose the names, within these rules:

- A name uses letters, digits and the underscore `_`. No spaces, no `-`,
  no other symbols.
- It cannot **start** with a digit. `player2` is fine; `2player` is not.
- It is **case sensitive**: `score`, `Score` and `SCORE` are three
  different names.
- It cannot be a **keyword**, a word that is part of C itself. The ones
  you have met or will meet soon: `int`, `double`, `char`, `float`,
  `const`, `return`, `sizeof`, `if`, `else`, `switch`, `case`,
  `default`, `while`, `do`, `for`, `break`, `continue`, `void`,
  `struct`, `enum`, `typedef`, `unsigned`, `long`, `short`. (`bool`,
  `true` and `false` come from `<stdbool.h>`; treat them as keywords
  too.)
- Avoid names that start with an underscore. C reserves many of them
  for the compiler and the standard library.

Beyond the rules, the habits from Chapter 05:

- **Choose meaningful names.** `hit_points` says more than `hp`, and much
  more than `x`. Short names are fine for short-lived values in short
  programs.
- **snake_case** for variables: lower-case words joined by underscores,
  such as `max_score` or `enemy_count`. This book uses it everywhere.
- **ALL_CAPS** for constants: `MAX_LEVEL`, `TAX_RATE`.

## Printing variables

A summary of what you can print so far:

| To print | Placeholder | Example |
|---|---|---|
| an `int` | `%d` | `printf("%d\n", level);` |
| a `double` | `%f`, `%.2f`, `%8.2f` | `printf("%.2f\n", speed);` |
| a `char` | `%c` | `printf("%c\n", grade);` |
| a `bool` | `%d` | `printf("%d\n", alive);` |
| a `sizeof` result | `%zu` | `printf("%zu\n", sizeof(int));` |
| a string literal | `%s` | `printf("%s\n", "Keiko");` |

The field widths from Chapter 09 work with variables exactly as with
typed values: `printf("%-8s %5d\n", "Keiko", level);`.

You may have noticed that there is no string variable in this chapter.
Storing text in a variable needs a `char` array, which is the subject of
Chapter 13. Until then, names and other text are written directly into
the `printf` call as string literals.

## Homework

Homework files are in `exercises/11/homework/`. Problems 1 and 2 start
from a starter that compiles and prints a placeholder line; replace that
line with your own code. Problem 3 does not compile until you fix it,
and the Challenge starter runs but does not do its job yet.

::: homework
### Problem 1 — Before and after

Open `exercises/11/homework/01-before-and-after.c`. Declare an `int`
called `gold` with the value 100 and an `int` called `level` with the
value 1. Print them in this form:

    Gold: 100, level: 1

Then assign `gold` the value 250 and `level` the value 2, and print the
line again with the same `printf` call.

### Problem 2 — Choose the types

Open `exercises/11/homework/02-choose-types.c`. Declare one variable for
each value, choosing the type yourself:

| Name | Value |
|---|---|
| `students` | 32 |
| `height` | 1.65 |
| `row` | the letter C |
| `locked` | true |
| `SEATS` | 40, a constant |

Then print them, one per line, exactly like this:

    Students: 32
    Height: 1.65
    Row: C
    Locked: 1
    Seats: 40

### Problem 3 — Fix the errors

Open `exercises/11/homework/03-fix-the-errors.c`. It does not compile.
Fix it, one message at a time, until it compiles with no errors or
warnings and prints:

    HP: 80 of 100
    Alive: 1

The maximum HP stays 100.

### Challenge — Swap two variables

Open `exercises/11/homework/04-swap.c`. Two variables hold `left = 3`
and `right = 8`. Exchange their values so that the second line prints
`left = 8, right = 3`. Do not type the numbers 3 or 8 again: use
assignments between variables. You may declare one more variable.
:::

Stuck or finished? Open the
[homework solutions page](11-variables-and-types-solutions.html).
