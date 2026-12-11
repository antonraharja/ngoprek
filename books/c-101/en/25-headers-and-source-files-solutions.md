# 25. Header files and several source files — Homework solutions

The solution folders are in `exercises/25/homework/solutions/`. Each has
all the files of its program, finished, and its `main.c` has the compile
command. Only the files that changed are shown here.

## Problem 1 — Temperature module

**Problem.** Write the two conversion functions in `convert.c`. The
header and `main.c` are given.

**How to think about it.** The header already fixes the names, the
parameters and the return types, so only the bodies are left, one
formula each. `main.c` compiles against the header and does not care how
the functions work. That is the point of the split: one file can change
without touching the other.

Watch the arithmetic. In `5 / 9` both numbers are `int`, so the result
is `0` (Chapter 12). Writing `5.0 / 9.0` keeps every step in `double`.

**Worked solution.** `convert.c`:

```c
// Homework 25, problem 1 -- solution.
//
// Each function is one formula. The numbers are written as 9.0, 5.0 and
// 32.0, so every step is done in double; with 9 / 5 in int the result
// would be 1.

#include "convert.h"

double celsius_to_fahrenheit(double celsius) {
    return celsius * 9.0 / 5.0 + 32.0;
}

double fahrenheit_to_celsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}
```

Compile from your `c-work` folder with both `.c` files:

    gcc -std=c17 -Wall -Wextra -pedantic -o convert exercises/25/homework/01-temperature/main.c exercises/25/homework/01-temperature/convert.c
    ./convert

Output:

    100.0 C = 212.0 F
    -40.0 C = -40.0 F
    98.6 F = 37.0 C

**Common mistakes.**

- Writing `(fahrenheit - 32) * (5 / 9)`. The brackets make `5 / 9` an
  `int` division that gives `0`, and the last line prints `98.6 F = 0.0
  C`. GCC does not warn.
- Compiling only `main.c`. The linker reports
  ``undefined reference to `celsius_to_fahrenheit'``.
- Leaving out `#include "convert.h"` in `convert.c`. It still compiles,
  but GCC can no longer check the definitions against the prototypes.

## Problem 2 — Write the header

**Problem.** `textstats.h` is empty apart from its guard. Write it so
that `main.c` and `textstats.c` compile.

**How to think about it.** Start with the first error of `main.c`:

    exercises/25/homework/02-write-the-header/main.c:13:28: error: implicit declaration of function 'count_vowels' [-Wimplicit-function-declaration]

`main.c` calls a function it has no prototype for, the same error as a
missing `#include <stdio.h>` in Chapter 10. A prototype is the first
line of the definition with `;` instead of the body, so copy the three
first lines from `textstats.c`.

That leaves `bool`. Both files report `unknown type name 'bool'`, and
`textstats.c` also `'false' undeclared`. `bool`, `true` and `false` come
from `<stdbool.h>`. The prototype of `is_palindrome` uses `bool`, so the
header must include `<stdbool.h>` itself, before that prototype. A
header that needs another header includes it: then every file can
include `textstats.h` without knowing what it depends on.

**Worked solution.** `textstats.h`:

```c
// Homework 25, problem 2 -- solution.
//
// One prototype per function that textstats.c defines, copied from its
// first line with a ; at the end. bool is not built into C17: it comes
// from <stdbool.h>, so the header includes it itself. Every file that
// includes textstats.h then has bool, without knowing where it came from.

#ifndef TEXTSTATS_H
#define TEXTSTATS_H

#include <stdbool.h>

int count_vowels(const char text[]);
int count_words(const char text[]);
bool is_palindrome(const char text[]);

#endif
```

Output:

    vowels: 6
    words: 6
    palindrome: 1

**Common mistakes.**

- Forgetting the `;` after a prototype. The next line is then read as
  the rest of a function definition, and GCC reports confusing errors in
  the file that included the header, such as
  `expected '=', ',', ';', 'asm' or '__attribute__' before '{' token` at
  the start of `main`. When an error points at a correct line right
  after an `#include`, look at the end of the header.
- Adding `#include <stdbool.h>` to `main.c` only. `main.c` then
  compiles, but `textstats.c` does not, and the next file to use the
  header runs into the same error.
- Writing the function bodies into the header. That compiles here, but
  the program no longer links: the bodies are in `textstats.c` too.

## Problem 3 — Fix the link

**Problem.** The header defines a variable and a function, so both
object files have them, and the linker reports:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccCWrcUR.o:(.bss+0x0): multiple definition of `greetings_made'; /tmp/ccV5jXey.o:(.bss+0x0): first defined here
    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccCWrcUR.o: in function `print_greeting':
    greet.c:(.text+0x0): multiple definition of `print_greeting'; /tmp/ccV5jXey.o:main.c:(.text+0x0): first defined here
    collect2: error: ld returned 1 exit status

**How to think about it.** Ask of each thing in the header: does another
file need it?

- `greet` is called by `main.c`: its prototype stays in the header.
- `print_greeting` is only called by `greet`. It moves to `greet.c`,
  becomes `static`, and leaves the header completely.
- `greetings_made` moves to `greet.c` and becomes `static`. `main.c`
  gets the number through a new function, `greeting_count`, whose
  prototype goes into the header.

Then no definition is left in the header, and each definition exists
once. `#include <stdio.h>` moves to `greet.c` as well, the only file
that prints with it; `main.c` already includes it itself.

**Worked solution.** `greet.h`:

```c
// Homework 25, problem 3 -- solution.
//
// The header now only declares. The definition of print_greeting and
// the counter moved to greet.c, so each exists once in the whole
// program. print_greeting is only used inside greet.c, so it is static
// there and not in the header at all. The counter is reached through
// greeting_count().

#ifndef GREET_H
#define GREET_H

void greet(const char name[]);
int greeting_count(void);

#endif
```

`greet.c`:

```c
// Homework 25, problem 3 -- solution: the greet module.
//
// greetings_made and print_greeting are static: private to this file.

#include <stdio.h>

#include "greet.h"

static int greetings_made = 0;

static void print_greeting(const char name[]) {
    printf("Hello, %s!\n", name);
}

void greet(const char name[]) {
    greetings_made++;
    print_greeting(name);
}

int greeting_count(void) {
    return greetings_made;
}
```

`main.c`:

```c
// Homework 25, problem 3 -- solution: main.c calls greeting_count()
// instead of reading the counter.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o greet exercises/25/homework/solutions/03-fix-the-link/main.c exercises/25/homework/solutions/03-fix-the-link/greet.c
// Run:     ./greet

#include <stdio.h>

#include "greet.h"

int main(void) {
    greet("Keiko");
    greet("Budi");
    printf("Greetings so far: %d\n", greeting_count());
    return 0;
}
```

Output:

    Hello, Keiko!
    Hello, Budi!
    Greetings so far: 2

**Common mistakes.**

- Making only the copy in `greet.c` `static` and leaving
  `int greetings_made;` in the header. GCC stops with
  `error: static declaration of 'greetings_made' follows non-static declaration`:
  the header said "shared", the `.c` file says "private".
- Putting `static void print_greeting(const char name[]);` in the
  header. A static function cannot be used by another file, so the
  prototype is useless there, and GCC warns in `main.c`:
  `'print_greeting' declared 'static' but never defined [-Wunused-function]`.
- Solving it with `extern int greetings_made;` in the header. It links,
  but breaks the rule of the problem: `main.c` could still change the
  counter.

## Problem 4 — Counter module

**Problem.** A module that keeps a running total and a count between
calls.

**How to think about it.** The values must survive from one call to the
next, so they cannot be local variables: a local starts again on every
call (Chapter 24). They are declared outside the functions. They should
be visible to the four functions and nothing else, so they are `static`.
Then each function is one or two lines.

**Worked solution.** `counter.c`:

```c
// Homework 25, problem 4 -- solution.
//
// The total and the count are declared outside the functions, so they
// keep their values between calls (Chapter 24), and static, so only
// this file can see them. Other files change them only through the four
// functions.

#include "counter.h"

static int total = 0;
static int count = 0;

void counter_add(int amount) {
    total += amount;
    count++;
}

int counter_total(void) {
    return total;
}

int counter_count(void) {
    return count;
}

void counter_reset(void) {
    total = 0;
    count = 0;
}
```

Output:

    total 15, count 3
    total 0, count 0
    total 10, count 1

**Common mistakes.**

- Declaring `total` inside `counter_add`. It starts at `0` on every
  call, and `counter_total` cannot see it at all.
- Leaving out `static`. The program still works, but any other file
  could declare `extern int total;` and change it, and a second file
  with its own `total` would give `multiple definition of 'total'`.
- Forgetting to reset `count` in `counter_reset`. The second line then
  prints `total 0, count 3`.

## Challenge — Split a program

**Problem.** Split `scores.c` into `stats.h`, `stats.c` and `main.c`.

**How to think about it.** Sort the functions by who calls them. `main`
calls `print_values`, `lowest`, `highest` and `average`: those four are
the public part and get prototypes in the header. `sum` is only called
by `average`, so it stays in `stats.c` as a `static` helper. It is
defined above `average`, so it needs no prototype.

The prototypes use `size_t`. It comes from `<stddef.h>` (and is also
defined by `<stdio.h>` and `<string.h>`, which is why it worked so far).
The header includes `<stddef.h>` itself. Without it, the header works
only in files that happen to include `<stdio.h>` first; in a file that
includes `stats.h` first, GCC reports `unknown type name 'size_t'`.

**Worked solution.** `stats.h`:

```c
// Homework 25, challenge -- solution: the header of the stats module.
//
// main uses four functions, so they are the public part. sum is only
// used by average, so it is not here.

#ifndef STATS_H
#define STATS_H

#include <stddef.h>

int lowest(const int values[], size_t count);
int highest(const int values[], size_t count);
double average(const int values[], size_t count);
void print_values(const char label[], const int values[], size_t count);

#endif
```

`stats.c`:

```c
// Homework 25, challenge -- solution: the stats module.
//
// sum is a static helper. It comes first in the file, so average can
// call it without a prototype.

#include <stdio.h>

#include "stats.h"

static int sum(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int lowest(const int values[], size_t count) {
    int result = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < result) {
            result = values[i];
        }
    }
    return result;
}

int highest(const int values[], size_t count) {
    int result = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] > result) {
            result = values[i];
        }
    }
    return result;
}

double average(const int values[], size_t count) {
    return (double) sum(values, count) / count;
}

void print_values(const char label[], const int values[], size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    printf("\n");
}
```

`main.c`:

```c
// Homework 25, challenge -- solution: main.c holds only main.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o scores exercises/25/homework/solutions/05-split/main.c exercises/25/homework/solutions/05-split/stats.c
// Run:     ./scores

#include <stdio.h>

#include "stats.h"

int main(void) {
    const int SCORES[] = {72, 95, 64, 88, 81};
    size_t count = sizeof(SCORES) / sizeof(SCORES[0]);

    print_values("Scores", SCORES, count);
    printf("Lowest %d, highest %d\n", lowest(SCORES, count), highest(SCORES, count));
    printf("Average %.1f\n", average(SCORES, count));
    return 0;
}
```

Output, the same as from `scores.c`:

    Scores: 72 95 64 88 81
    Lowest 64, highest 95
    Average 80.0

**Common mistakes.**

- Putting `sum` in the header "just in case". Every name in a header is
  a promise to other files. Keep the header to what they need; a helper
  can be made public later.
- Copying the `SCORES` array into `stats.c` too. The data belongs to
  `main`; the module only receives it as a parameter.
- Leaving `scores.c` in the compile command. It has its own `main` and
  its own copies of the functions, and the linker reports
  `multiple definition` of `main` and of the four public functions.
  (Not of `sum`: the copy in `stats.c` is `static`.)

## Done?

That ends the chapters of Part 5. Your programs can now be split into
functions, keep data in arrays, control which names each part can see,
and spread over several files with headers. The Part 5 mini-project, a
[Text Adventure](project-04-text-adventure.html), uses all of it in one
game.
