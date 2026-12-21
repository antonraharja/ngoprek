# 25. Header files and several source files

Every program so far has lived in one `.c` file. With functions, that
file grows quickly, and some functions are useful in more than one
program. C lets you split a program over several **source files** (`.c`)
and share what each one offers through **header files** (`.h`).

This chapter shows what `#include` does, how to split a program into a
header and two source files, how GCC compiles and links them, and how to
read the linker errors that come with it. It also explains the
`#include <stdio.h>` line that Chapter 07 asked you to copy.

## What `#include` really does

Before GCC compiles a file, a first step called the **preprocessor**
reads it. The preprocessor handles the lines that start with `#`. For
`#include`, it does something simple: it replaces the line with the
whole contents of the named file. It is copy and paste, done for you.

You can see the result. `gcc -E` runs only the preprocessor and prints
what the compiler would get; `-P` leaves out GCC's line markers. From
your `c-work` folder, count the lines that `exercises/07/01-hello.c`
becomes:

```bash
gcc -E -P exercises/07/01-hello.c | wc -l
```

Output:

    311

The file has 10 lines. The other 300 or so come from `stdio.h`. `tail`
shows the end, where your own code is:

```bash
gcc -E -P exercises/07/01-hello.c | tail -n 6
```

Output:

    extern int __overflow (FILE *, int);

    int main(void) {
        printf("Hello, world!\n");
        return 0;
    }

The comments are gone too: the preprocessor removes them. Most of those
300 lines are **declarations**, lines that tell the compiler the name,
the parameters and the return type of a function, without its body. This
is the one for `printf`:

```bash
gcc -E -P exercises/07/01-hello.c | grep "int printf ("
```

Output:

    extern int printf (const char *__restrict __format, ...);

It is a prototype, the same kind you wrote in Chapter 21, only harder to
read. `const char *` is another way of writing a text parameter (Chapter
28 explains the `*`), `...` means "any number of further arguments", and
`extern` is explained below. The body of `printf` is not in `stdio.h`. It
was compiled long ago into the C library, which the linker adds to every
program (Chapter 10).

So `#include <stdio.h>` gives your file the prototypes of the
input/output functions, so that the compiler can check every call. That
is the job of a header: **it says what exists; the code is somewhere
else**.

## One program, three files

This is `exercises/25/01-dice-one-file.c`, a small program in the style
of Chapter 21: prototypes at the top, `main`, then the definitions.

```c
// Chapter 25 example: a small dice program in one file, before the split.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o dice-one exercises/25/01-dice-one-file.c
// Run:     ./dice-one

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int roll_die(int sides);
int roll_dice(int count, int sides);

int main(void) {
    srand(time(NULL));

    printf("One six-sided die: %d\n", roll_die(6));
    printf("Two six-sided dice: %d\n", roll_dice(2, 6));
    printf("One twenty-sided die: %d\n", roll_die(20));
    return 0;
}

int roll_die(int sides) {
    return rand() % sides + 1;
}

int roll_dice(int count, int sides) {
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += roll_die(sides);
    }
    return total;
}
```

    One six-sided die: 3
    Two six-sided dice: 8
    One twenty-sided die: 6

The numbers are random, so yours differ. The two dice functions could
serve any game. To use them in another program, you would copy them,
and then fix every bug twice. Instead, they move to their own files.
The folder `exercises/25/02-dice/` holds the split version, in three
files.

`dice.h`, the header, holds the prototypes:

```c
// Chapter 25 example: the header of the dice module. Prototypes only.

#ifndef DICE_H
#define DICE_H

int roll_die(int sides);
int roll_dice(int count, int sides);
int dice_rolls_made(void);

#endif
```

`dice.c` holds the definitions:

```c
// Chapter 25 example: the dice module. The definitions of the functions
// declared in dice.h, plus a counter and a helper that are private to
// this file.

#include <stdlib.h>

#include "dice.h"

static int rolls_made = 0;

static int at_least_two(int sides) {
    if (sides < 2) {
        return 2;
    }
    return sides;
}

int roll_die(int sides) {
    rolls_made++;
    return rand() % at_least_two(sides) + 1;
}

int roll_dice(int count, int sides) {
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += roll_die(sides);
    }
    return total;
}

int dice_rolls_made(void) {
    return rolls_made;
}
```

`main.c` includes the header and uses the functions:

```c
// Chapter 25 example: the dice program split into main.c, dice.c and dice.h.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o dice exercises/25/02-dice/main.c exercises/25/02-dice/dice.c
// Run:     ./dice

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "dice.h"

int main(void) {
    srand(time(NULL));

    printf("One six-sided die: %d\n", roll_die(6));
    printf("Two six-sided dice: %d\n", roll_dice(2, 6));
    printf("One twenty-sided die: %d\n", roll_die(20));
    printf("Dice rolled: %d\n", dice_rolls_made());
    return 0;
}
```

The dice module also counts its rolls, and has a helper that turns a die
with fewer than two sides into a two-sided one. Both are marked
`static`; the section on `static` below explains why.

To build the program, give GCC **both** `.c` files. The header is not in
the command: the `#include` lines bring it in.

    gcc -std=c17 -Wall -Wextra -pedantic -o dice exercises/25/02-dice/main.c exercises/25/02-dice/dice.c
    ./dice

Output:

    One six-sided die: 3
    Two six-sided dice: 8
    One twenty-sided die: 6
    Dice rolled: 4

Four rolls: one, two for `roll_dice(2, 6)`, and one more.

The split follows one rule:

| File | Holds | Read by |
|---|---|---|
| `dice.h` | prototypes: *what* the module offers | every file that uses the module, and `dice.c` itself |
| `dice.c` | definitions: *how* it does it, and private helpers | the compiler, once |
| `main.c` | the program, using the module | the compiler, once |

A header plus its `.c` file is often called a **module**. Its functions
start with the module name (`dice_rolls_made`), so that a reader of
`main.c` can tell where a function comes from. Short, well-known names
like `roll_die` are fine too.

::: note
The shell can fill in the file names for you: `exercises/25/02-dice/*.c`
stands for every `.c` file in that folder. The `// Compile:` lines in
this book list the files one by one, so that you can see exactly what
is compiled.
:::

The preprocessor pastes `dice.h` into `main.c` just as it pastes
`stdio.h`. The last lines of `gcc -E -P exercises/25/02-dice/main.c`:

    int roll_die(int sides);
    int roll_dice(int count, int sides);
    int dice_rolls_made(void);
    int main(void) {
        srand(time(((void *)0)));
        printf("One six-sided die: %d\n", roll_die(6));
        printf("Two six-sided dice: %d\n", roll_dice(2, 6));
        printf("One twenty-sided die: %d\n", roll_die(20));
        printf("Dice rolled: %d\n", dice_rolls_made());
        return 0;
    }

The three prototypes stand right above `main`, where Chapter 21 put
them by hand. The include guard lines are gone; the next sections cover
them. And `NULL` has become `((void *)0)`: it is defined in a header
too. Chapter 26 explains what it means.

## Why `dice.c` includes its own header

`dice.c` does not call anything from `dice.h`, but it includes it. That
lets the compiler compare each prototype with its definition. If they
ever disagree, the error shows up at once. Here `roll_die` got a second
parameter in `dice.c`, but the header still says one:

    exercises/25/02-dice/dice.c:18:5: error: conflicting types for 'roll_die'; have 'int(int,  int)'
       18 | int roll_die(int sides, int bonus) {
          |     ^~~~~~~~
    In file included from exercises/25/02-dice/dice.c:7:
    exercises/25/02-dice/dice.h:6:5: note: previous declaration of 'roll_die' with type 'int(int)'
        6 | int roll_die(int sides);
          |     ^~~~~~~~

The note says where the other version is: line 6 of `dice.h`, *included
from* line 7 of `dice.c`. Without the `#include`, `dice.c` would compile,
`main.c` would compile against the old prototype, and the program would
call `roll_die` with the wrong number of arguments. Nothing would warn
you. So a module's `.c` file always includes its own header.

## `"dice.h"` or `<stdio.h>`

The two spellings tell the preprocessor where to look:

- **`#include "dice.h"`** looks first in the folder of the file that
  contains the `#include` line, then in the system folders. Use quotes
  for your own headers.
- **`#include <stdio.h>`** looks only in the system folders, where the
  standard headers are. Use angle brackets for the standard library.

The folder you run GCC from does not matter: `main.c` and `dice.h` are
in the same folder, so `"dice.h"` is found. With angle brackets it is
not:

    exercises/25/02-dice/main.c:9:10: fatal error: dice.h: No such file or directory
        9 | #include <dice.h>
          |          ^~~~~~~~
    compilation terminated.

`fatal error` means GCC stopped right there; it did not even look at the
rest of the file.

In this book, the standard headers come first in alphabetical order,
then a blank line, then your own headers.

::: warn
Include only headers, never a `.c` file. `#include "dice.c"` pastes the
definitions into `main.c`. It seems to work until a second file includes
it too, and then the program fails to link with the `multiple
definition` error shown below.
:::

## Include guards

A header is pasted wherever it is included. In a bigger program, one
header often includes another, and the same header can end up pasted
into one `.c` file twice. Repeating a prototype is allowed, but some
things that headers hold later in the book, such as struct types
(Chapter 31), may appear only once per file. Every header therefore gets
an **include guard**, three lines that make a second paste empty:

```c
#ifndef DICE_H
#define DICE_H

// ... the contents of the header ...

#endif
```

The preprocessor reads them like this:

1. `#ifndef DICE_H`: "if the name `DICE_H` is **not defined** yet", keep
   the lines up to `#endif`. Otherwise skip them.
2. `#define DICE_H` defines the name. It has no value; it only exists
   from now on.
3. `#endif` ends the part that `#ifndef` controls.

The first time, `DICE_H` is not defined, so the contents are kept and
`DICE_H` gets defined. The second time, the `#ifndef` is false and the
whole header is skipped. The name is the file name in capitals, with
`_H` for `.h`, so every header has a different one. Two headers with the
same guard name would hide each other.

::: note
Many compilers, GCC included, also accept a single line at the top of a
header instead: `#pragma once`. It does the same job, but it is not part
of the C standard, so this book uses the three-line guard.
:::

## Compiling and linking

Chapter 10 said that building a program has two steps: **compiling**
turns C into machine code, and **linking** joins the pieces into one
program file. With one `.c` file, you hardly notice. With several, the
steps become visible:

- Each `.c` file is compiled **on its own**, together with the headers
  it includes. While compiling `main.c`, GCC knows nothing of `dice.c`;
  it only has the prototypes from `dice.h`. That is enough to check
  every call.
- The linker then joins the compiled files and the C library, and
  connects every call of `roll_die` in `main.c` to the code of
  `roll_die` in `dice.c`.

`gcc` with several `.c` files does both steps at once. You can also do
them separately. `-c` means "compile only, do not link". It writes an
**object file** with the same name and `.o` at the end, in the folder
you are in:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -c exercises/25/02-dice/dice.c
gcc -std=c17 -Wall -Wextra -pedantic -c exercises/25/02-dice/main.c
ls *.o
```

Output:

    dice.o  main.o

```bash
gcc -o dice main.o dice.o
./dice
```

Output:

    One six-sided die: 6
    Two six-sided dice: 12
    One twenty-sided die: 15
    Dice rolled: 4

The last `gcc` only links: it gets `.o` files, not C, so it needs no
`-std` or warning options. Why bother? When you change only `main.c`,
only `main.c` has to be compiled again; `dice.o` is still up to date:

    gcc -std=c17 -Wall -Wextra -pedantic -c exercises/25/02-dice/main.c
    gcc -o dice main.o dice.o

In a program of fifty files, that saves real time. Keeping track of
which files changed is a job for a tool called `make`, which Chapter 40
introduces. Until then, compiling all files with one command is fine.
Delete the `.o` files when you are done (`rm main.o dice.o`).

## Linker errors

Errors from the linker look different from compiler errors (Chapter 10):
no line numbers, and object file names where you expect your files.
There are two you will meet often.

### undefined reference: a file is missing

Leave `dice.c` out of the command:

    gcc -std=c17 -Wall -Wextra -pedantic -o dice exercises/25/02-dice/main.c

`main.c` compiles fine: the header promised that the functions exist.
Then the linker cannot find them:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccMIRpTz.o: in function `main':
    main.c:(.text+0x1f): undefined reference to `roll_die'
    /usr/bin/x86_64-linux-gnu-ld.bfd: main.c:(.text+0x46): undefined reference to `roll_dice'
    /usr/bin/x86_64-linux-gnu-ld.bfd: main.c:(.text+0x68): undefined reference to `roll_die'
    /usr/bin/x86_64-linux-gnu-ld.bfd: main.c:(.text+0x85): undefined reference to `dice_rolls_made'
    collect2: error: ld returned 1 exit status

`/tmp/ccMIRpTz.o` is the object file that GCC made from `main.c` and
deleted afterwards; the name changes on every run. Read it as: in
function `main` of `main.c`, there is a call to `roll_die`, and no file
defines it. The `.text+0x1f` part is a position in the machine code and
can be ignored. There is one line for each call, not each function.

The causes: a `.c` file left out of the command, a function that is
declared in the header but never defined, or a name spelled differently
in the header and in the `.c` file.

### multiple definition: a definition in a header

The folder `exercises/25/03-multiple-definition/` does not link, on
purpose. Its header holds a variable and a whole function:

```c
// Chapter 25 example: a header that defines things instead of declaring
// them. Both .c files include it, so both get a copy, and the program
// does not link. Fixing it is part of the chapter.

#ifndef SCORE_H
#define SCORE_H

#include <stdio.h>

int high_score = 0;

void add_score(int score);

void print_score(int score) {
    printf("Score: %d (high score %d)\n", score, high_score);
}

#endif
```

`main.c` and `score.c` both include it. Compiled with the command from
`main.c`, every file compiles, and the linker stops:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccquAWnI.o:(.bss+0x0): multiple definition of `high_score'; /tmp/ccwIya1o.o:(.bss+0x0): first defined here
    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccquAWnI.o: in function `print_score':
    score.c:(.text+0x0): multiple definition of `print_score'; /tmp/ccwIya1o.o:main.c:(.text+0x0): first defined here
    collect2: error: ld returned 1 exit status

The include guard does not help. It stops a header from being pasted
twice into **one** file, but here it is pasted once into **each** of two
files. Each object file then has its own `high_score` and its own
`print_score`, and the linker does not know which one to use.

The fix is the rule from above: the header only declares, and each
definition is in exactly one `.c` file. Move the body of `print_score`
and the variable into `score.c`, and keep only the prototypes in the
header. Homework problem 3 is the same repair on another program.

## Keeping things private with `static`

Chapter 24 showed that `static` in front of a function makes it private
to its file. `dice.c` uses that for its helper:

```c
static int at_least_two(int sides) {
```

The helper is not in the header, so `main.c` cannot call it by accident.
Even with its own prototype it cannot: the linker does not see static
names outside their file.

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/cc2MZoRQ.o: in function `main':
    main.c:(.text+0xe): undefined reference to `at_least_two'
    collect2: error: ld returned 1 exit status

`static` works the same on a variable outside all functions. In `dice.c`:

```c
static int rolls_made = 0;
```

`rolls_made` lives as long as the program, like the globals of Chapter
24, but only `dice.c` can see it. Other files read it through
`dice_rolls_made()`, and they cannot change it at all. That is the
difference from a global: the module decides what others may do with its
data.

Private names have one more benefit. Two files can each have a `static`
helper called `clamp`, and they do not collide. Without `static`, the
linker would report `multiple definition of 'clamp'`. So make every
function and file-level variable `static` unless another file needs it.

## Sharing a variable with `extern`

C can also share a variable between files. The header **declares** it
with `extern`, which means "this exists, in some other file":

```c
// dice.h
extern int rolls_made;
```

and exactly one `.c` file defines it, without `static`:

```c
// dice.c
int rolls_made = 0;
```

Now `main.c` can read and change `rolls_made` directly. That is the
`extern` in the `printf` prototype above too: a function prototype is
`extern` already, so most code leaves the word out.

This book does not use `extern` variables. A variable that every file
can change is a global, with all the problems Chapter 24 described, now
spread over several files. A `static` variable with a function to read
it, as in `dice.c`, does the same job and keeps control in one place.

## `#define` constants

The include guard used `#define` to define a name without a value.
`#define` can also give a name a value. The preprocessor then replaces
the name with that value everywhere after the line, before the compiler
sees the code. This is `exercises/25/04-define.c`:

```c
// Chapter 25 example: #define constants next to a const variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o define exercises/25/04-define.c
// Run:     ./define

#include <stdio.h>

#define PLAYERS 3
#define SIDES 6

int main(void) {
    const int ROUNDS = 5;
    int totals[PLAYERS] = {0};

    printf("%d players, %d rounds, %d-sided die\n", PLAYERS, ROUNDS, SIDES);
    printf("totals has %zu elements\n", sizeof(totals) / sizeof(totals[0]));
    return 0;
}
```

    3 players, 5 rounds, 6-sided die
    totals has 3 elements

`gcc -E -P exercises/25/04-define.c` shows what the compiler gets:

    int main(void) {
        const int ROUNDS = 5;
        int totals[3] = {0};
        printf("%d players, %d rounds, %d-sided die\n", 3, ROUNDS, 6);
        printf("totals has %zu elements\n", sizeof(totals) / sizeof(totals[0]));
        return 0;
    }

`PLAYERS` and `SIDES` are gone, replaced by `3` and `6`. `ROUNDS` is
still there: it is a real variable. A `#define` line has no `=` and no
`;`. A `;` would be pasted along with the value. Imagine a file
`sides.c` with `#define SIDES 6;` at the top and the line
`printf("%d\n", SIDES);` in `main`. That line becomes
`printf("%d\n", 6;);`, and GCC reports:

    sides.c: In function 'main':
    sides.c:3:16: error: expected ')' before ';' token
        3 | #define SIDES 6;
          |                ^
    sides.c:6:20: note: in expansion of macro 'SIDES'
        6 |     printf("%d\n", SIDES);
          |                    ^~~~~

A name made with `#define` is called a **macro**; the note "in expansion
of macro" points at the place where it was used.

So when to use which? A `const` variable has a type and follows the
scope rules of Chapter 24, and GCC can check it. This book keeps using
`const` inside functions. A `#define` is needed in two places:

- **An array size outside a function**, or an array size with an
  initializer. A `const int` is not a constant in the sense C needs for
  that. A file-level array sized with `const int ROOM_COUNT = 4;` stops
  with `error: variably modified 'ROOM_NAMES' at file scope`, and inside
  a function `int scores[SIZE] = {0};` with a `const int SIZE` stops with
  `error: variable-sized object may not be initialized except with an
  empty initializer`. With `#define ROOM_COUNT 4`, both are fine.
- **A constant in a header.** A `const int` defined in a header is a
  definition, so two `.c` files including it give `multiple definition`.
  A `#define` is only text, and every file can have it.

The Text Adventure at the end of this part uses both.

::: try-this
Compile and run `exercises/25/02-dice/` with the command from its
`main.c`. Then:

1. Leave `dice.c` out of the command and read the `undefined reference`
   lines.
2. Compile `exercises/25/03-multiple-definition/` and find the two names
   in the `multiple definition` lines.
3. In `dice.h`, delete the line `#define DICE_H`, and run
   `gcc -E -P exercises/25/02-dice/main.c | tail -n 12`. The output is
   the same: the guard only matters on a second paste. Put the line back.
:::

## Checklist for a module

- `name.h`: an include guard, the prototypes of the public functions,
  `#define` constants that other files need, and the `#include` lines
  the prototypes themselves need (such as `<stdbool.h>` for `bool`).
- `name.c`: includes its own header, defines every function the header
  declares, and makes everything else `static`.
- No function bodies and no variable definitions in headers.
- Every `.c` file is in the compile command; no `.h` file is.

## Homework

Homework folders are in `exercises/25/homework/`. Each problem is a
folder with several files; the file to change says so in its first
lines, and the `// Compile:` line lists every `.c` file to give GCC.
Problems 2 and 3 do not build until you fix them; the others compile and
run as they are and print placeholder results.

::: homework
### Problem 1 — Temperature module

Folder: `exercises/25/homework/01-temperature/`. `main.c` and
`convert.h` are finished. Write the two functions in `convert.c`:
`celsius_to_fahrenheit` (F = C × 9 / 5 + 32) and
`fahrenheit_to_celsius` (C = (F − 32) × 5 / 9). The program then prints:

    100.0 C = 212.0 F
    -40.0 C = -40.0 F
    98.6 F = 37.0 C

### Problem 2 — Write the header

Folder: `exercises/25/homework/02-write-the-header/`. `main.c` and
`textstats.c` are finished, but `textstats.h` has only its include
guard, so neither file compiles. Write the header: the prototypes of the
three functions in `textstats.c`, and whatever else they need. Read the
first error of each file carefully. The finished program prints:

    vowels: 6
    words: 6
    palindrome: 1

### Problem 3 — Fix the link

Folder: `exercises/25/homework/03-fix-the-link/`. Every file compiles,
but the linker reports two `multiple definition` errors. Fix the files
so that the program links and prints:

    Hello, Keiko!
    Hello, Budi!
    Greetings so far: 2

`main.c` may not read the counter variable directly. Make the counter
private to `greet.c`, and add a function `greeting_count()` that returns
it.

### Problem 4 — Counter module

Folder: `exercises/25/homework/04-counter/`. Write the four functions in
`counter.c`: `counter_add`, `counter_total`, `counter_count` and
`counter_reset`. The running total and the count live in two variables
outside the functions, which only `counter.c` may see. The program then
prints:

    total 15, count 3
    total 0, count 0
    total 10, count 1

### Challenge — Split a program

Folder: `exercises/25/homework/05-split/`. `scores.c` is a working
program with five functions in one file. Split it into `stats.h`,
`stats.c` and `main.c` in the same folder. Only the functions that
`main` calls go in the header; a helper that only `stats.c` uses becomes
`static`. Compile the new files with:

    gcc -std=c17 -Wall -Wextra -pedantic -o scores exercises/25/homework/05-split/main.c exercises/25/homework/05-split/stats.c

The output must stay the same as before the split:

    Scores: 72 95 64 88 81
    Lowest 64, highest 95
    Average 80.0
:::

Stuck or finished? Open the
[homework solutions page](25-headers-and-source-files-solutions.html).
