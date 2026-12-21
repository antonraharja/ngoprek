# 26. Pointers

Several things in the earlier chapters were left with "later": the `&`
in `scanf("%d", &age)`, the `NULL` that `fgets` gives back at the end of
the input, the `int *` in GCC's messages, and the rule that a function
gets copies of its arguments and cannot change the caller's variables.
All of them come down to one idea: a value can say **where** another
value is kept. Such a value is a **pointer**.

This chapter covers what an address is, how to store one in a pointer
variable, and how a function uses pointers to change its caller's
variables and to hand back more than one result. The examples are in
`exercises/26/`.

## Memory and addresses

While a program runs, its variables live in the computer's memory.
Think of memory as a very long row of numbered boxes, each holding one
byte. The number of a box is its **address**.

A variable takes as many boxes as its type needs: an `int` takes 4
(Chapter 11 measured that with `sizeof`), a `double` takes 8. The
address of a variable is the number of its first box. The program
decides where each variable goes; you never choose the number yourself,
but you can ask for it.

## Getting an address with `&`

The operator `&` in front of a variable gives its address. `printf`
prints an address with `%p`. This is `exercises/26/01-addresses.c`:

```c
// Chapter 26 example: every variable has an address. & gives it, and
// printf prints it with %p.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o addresses exercises/26/01-addresses.c
// Run:     ./addresses

#include <stdio.h>

int main(void) {
    int score = 90;
    int lives = 3;
    double price = 2.50;

    printf("score = %d, stored at %p\n", score, (void *) &score);
    printf("lives = %d, stored at %p\n", lives, (void *) &lives);
    printf("price = %.2f, stored at %p\n", price, (void *) &price);

    printf("sizeof(score):  %zu\n", sizeof(score));
    printf("sizeof(&score): %zu\n", sizeof(&score));
    printf("sizeof(&price): %zu\n", sizeof(&price));
    return 0;
}
```

A run:

    score = 90, stored at 0x7ffed1c1f188
    lives = 3, stored at 0x7ffed1c1f18c
    price = 2.50, stored at 0x7ffed1c1f190
    sizeof(score):  4
    sizeof(&score): 8
    sizeof(&price): 8

- **The addresses** are printed in hexadecimal, with the prefix `0x`.
  They change from run to run: the system places the program's memory
  somewhere else each time, as a protection against attacks. Your
  numbers will differ from these.
- **`lives` comes 4 boxes after `score`**: `...188` and `...18c` differ
  by 4 (`c` is 12 in hexadecimal), the size of an `int`. The compiler
  chose to put them side by side here; it does not have to.
- **An address takes 8 bytes** on 64-bit Ubuntu, whatever type it
  belongs to.
- **`(void *)`** is a cast, like the `(double)` of Chapter 12. `%p`
  expects an address of type `void *`, a general "address of anything"
  that Chapter 27 comes back to. Without the cast, `-pedantic` makes GCC
  warn:

      exercises/26/01-addresses.c:13:36: warning: format '%p' expects argument of type 'void *', but argument 3 has type 'int *' [-Wformat=]

  Write the cast every time you print an address.

`int *` in that warning is the type of `&score`: "address of an `int`".
Chapter 15 showed the same type in the warning for a `scanf` call
without `&`.

## Pointer variables

An address can be stored in a variable. A variable that holds the
address of an `int` is declared with a `*` between the type and the
name:

```c
int *p = &score;
```

Read it from the name outward: `p` is a pointer (`*`) to an `int`. Its
type is `int *`. One says "`p` points to `score`".

With a pointer you can reach the variable it points to. `*p`, with the
`*` in front of a pointer, means "the variable at the address in `p`".
This is called **dereferencing** the pointer. `*p` works like the
variable itself: you can read it, assign to it and use it in arithmetic.
This is `exercises/26/02-first-pointer.c`:

```c
// Chapter 26 example: a pointer variable holds an address. * reads and
// changes the variable it points to.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o first-pointer exercises/26/02-first-pointer.c
// Run:     ./first-pointer

#include <stdio.h>

int main(void) {
    int score = 90;
    int *p = &score;            // p holds the address of score

    printf("score:    %d\n", score);
    printf("&score:   %p\n", (void *) &score);
    printf("p:        %p\n", (void *) p);
    printf("*p:       %d\n", *p);

    *p = 75;                    // changes score, through p
    printf("score is now %d\n", score);

    *p += 10;
    printf("score is now %d\n", score);

    int bonus = 5;
    p = &bonus;                 // p now points to another variable
    *p = 20;
    printf("score %d, bonus %d\n", score, bonus);
    return 0;
}
```

A run:

    score:    90
    &score:   0x7ffe292ec048
    p:        0x7ffe292ec048
    *p:       90
    score is now 75
    score is now 85
    score 85, bonus 20

- **`p` holds the same number as `&score`.** That is all a pointer is:
  a variable whose value is an address.
- **`*p = 75;`** stores 75 in the box that `p` points to, which is
  `score`. The line never names `score`, and still `score` changes.
- **`p = &bonus;`** (without `*`) changes the pointer itself: from then
  on it points to `bonus`, and `*p = 20` changes `bonus`.

The `*` has two jobs, and the place it stands tells them apart:

| Where | Meaning | Example |
|---|---|---|
| In a declaration | "this variable is a pointer" | `int *p = &score;` |
| In front of a pointer, elsewhere | "the variable it points to" | `*p = 75;` |

`&` and `*` undo each other: `*&score` is `score`, and `&*p` is `p`.

Chapter 11 showed the message `initialization of 'int' from 'char *'`
for `int score = "fifty";`. Now the type can be read: `char *` is a
pointer to a `char`. A string literal hands over the address of its
first character. Chapter 28 covers strings and pointers.

::: try-this
Add a second pointer, `int *q = &score;`, to
`exercises/26/02-first-pointer.c`. Change `score` through `q` and print
`*p` before `p` moves to `bonus`. Two pointers to the same variable see
the same value.
:::

## A pointer must point somewhere

A pointer declared without a value holds garbage, like any
uninitialised variable (Chapter 11). Dereferencing it reads or writes
some random place in memory. With `int *p;` in place of
`int *p = &score;` in `exercises/26/02-first-pointer.c`, GCC warns:

    exercises/26/02-first-pointer.c: In function 'main':
    exercises/26/02-first-pointer.c:14:5: warning: 'p' is used uninitialized [-Wuninitialized]
       14 |     printf("p:        %p\n", (void *) p);
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    exercises/26/02-first-pointer.c:10:10: note: 'p' was declared here
       10 |     int *p;
          |          ^

Run anyway, it printed:

    score:    90
    &score:   0x7ffc72cf9188
    p:        (nil)
    Segmentation fault (core dumped)

`p` happened to be 0 here, which glibc prints as `(nil)`. `*p` then
asked for box number 0, which no program may use, and the system
stopped the program. **Segmentation fault** is the system's name for "this
program touched memory that is not its own". Another time the garbage
can be an address that *is* in use, and the program overwrites one of
its own variables without any message. So: **give every pointer a value
when you declare it.** If there is nothing to point to yet, use `NULL`,
described below.

## The type must match

An `int *` points to an `int`, a `double *` to a `double`. The type says
how many bytes `*p` covers and how to read them, so GCC does not let you
mix them. With `double *p = &score;` in
`exercises/26/02-first-pointer.c`, the first message is:

    exercises/26/02-first-pointer.c: In function 'main':
    exercises/26/02-first-pointer.c:10:17: error: initialization of 'double *' from incompatible pointer type 'int *' [-Wincompatible-pointer-types]
       10 |     double *p = &score;
          |                 ^

Older GCC versions only warned here. Since GCC 14 it is an error, and
the program is not built. Through a `double *`, `*p` would read 8 bytes
as a `double` where only a 4-byte `int` is stored.

## Changing the caller's variables

Chapter 21 showed that a function gets a copy of each argument. A
function that should swap two of its caller's variables cannot do it
with copies. It can with their addresses: an address leads to the
caller's variable itself. This is `exercises/26/03-swap.c`:

```c
// Chapter 26 example: swap two of the caller's variables. The first
// version gets copies and changes nothing; the second gets addresses.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o swap exercises/26/03-swap.c
// Run:     ./swap

#include <stdio.h>

void swap_copies(int a, int b) {
    int temp = a;
    a = b;
    b = temp;
    printf("Inside swap_copies: a = %d, b = %d\n", a, b);
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main(void) {
    int x = 1;
    int y = 2;

    swap_copies(x, y);
    printf("After swap_copies: x = %d, y = %d\n", x, y);

    swap(&x, &y);
    printf("After swap:        x = %d, y = %d\n", x, y);
    return 0;
}
```

Output:

    Inside swap_copies: a = 2, b = 1
    After swap_copies: x = 1, y = 2
    After swap:        x = 2, y = 1

`swap_copies` swapped its own copies, and `x` and `y` were untouched.
`swap` works differently:

1. The call `swap(&x, &y)` passes the addresses of `x` and `y`.
2. The parameters `int *a` and `int *b` receive those addresses. They
   are still copies, but copies of addresses: `a` points to `x`, `b`
   to `y`.
3. `*a` and `*b` are `x` and `y` themselves, so the three assignments
   swap the caller's variables.

The swap is the same three steps as the swap in the selection sort of
Chapter 23, with `*a` and `*b` in place of two array elements.

Leaving out the `&` in the call, `swap(x, y)`, passes two `int` values
where addresses are expected. GCC stops with an error for each
argument; the first one is:

    exercises/26/03-swap.c: In function 'main':
    exercises/26/03-swap.c:28:10: error: passing argument 1 of 'swap' makes pointer from integer without a cast [-Wint-conversion]
       28 |     swap(x, y);
          |          ^
          |          |
          |          int
    exercises/26/03-swap.c:28:10: note: possible fix: take the address with '&'
       28 |     swap(x, y);
          |          ^
          |          &
    exercises/26/03-swap.c:15:16: note: expected 'int *' but argument is of type 'int'
       15 | void swap(int *a, int *b) {
          |           ~~~~~^

"Makes pointer from integer" means an `int` was given where an `int *`
belongs, and the note even suggests the `&`.

Chapter 24 rewrote a shop without a global variable: the functions only
computed, and `main` changed `gold`. A function such as
`void earn(int *gold, int amount)` could now change `main`'s `gold`
directly. Both styles work. Returning a value keeps every change visible
in the caller (`gold = earn(gold, 30);`); a pointer parameter is the
tool when there is more than one thing to change, as in `swap`.

::: try-this
In `exercises/26/03-swap.c`, add a function `void make_positive(int *n)`
that turns a negative number into a positive one, and call it on a
variable that holds `-5`. Then remove the `&` from your call and read
the error.
:::

## The `&` in `scanf` and `sscanf`

Now the `&` of Chapter 15 can be explained. `scanf("%d", &age)` has to
store a number in `age`. Like any function, `scanf` receives copies of
its arguments, so the value of `age` would be no use to it. It needs the
address of `age`, and stores the number through that pointer, the way
`swap` stores through `a` and `b`. The warning in Chapter 15,
`format '%d' expects argument of type 'int *'`, said exactly that.

`sscanf(line, "%d %d", &total, &people)` from Chapter 16 does the same
with two pointers: it has two results to hand back, and a return value
that says how many it found. A function of your own can follow that
pattern: **the return value says whether it worked, and the result goes
out through a pointer.**

Chapter 21's `read_in_range` returned `low - 1` to say "the input
ended", because its single return value had to carry the number and the
end-of-input signal. With a pointer parameter, the two are separate.
This is `exercises/26/04-read-int.c`:

```c
// Chapter 26 example: read_in_range from Chapter 21 with a pointer
// parameter. The return value says whether a number was read; the
// number itself goes to the caller's variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-int exercises/26/04-read-int.c
// Run:     ./read-int

#include <stdbool.h>
#include <stdio.h>

bool read_in_range(const char prompt[], int low, int high, int *result) {
    char line[50] = "";
    int number = 0;

    printf("%s", prompt);
    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return false;
        }
        if (sscanf(line, "%d", &number) == 1 && number >= low && number <= high) {
            *result = number;
            return true;
        }
        printf("Enter a number from %d to %d: ", low, high);
    }
}

int main(void) {
    int level = 0;
    int lives = 0;

    if (!read_in_range("Level (1 to 99): ", 1, 99, &level)) {
        puts("No level given.");
        return 1;
    }
    if (!read_in_range("Lives (1 to 5): ", 1, 5, &lives)) {
        puts("No lives given.");
        return 1;
    }

    printf("Starting at level %d with %d lives\n", level, lives);
    return 0;
}
```

A run:

    Level (1 to 99): 0
    Enter a number from 1 to 99: 150
    Enter a number from 1 to 99: 12
    Lives (1 to 5): three
    Enter a number from 1 to 5: 4
    Starting at level 12 with 4 lives

And a run that ends the input with Ctrl+D at the second question:

    Level (1 to 99): 7
    Lives (1 to 5): 
    No lives given.

- **`int *result`** is where the number goes. The function writes
  `*result` only when it has a valid number; at the end of the input it
  leaves the caller's variable alone and returns `false`.
- **The call** reads well in an `if`: "if no level could be read, stop".
- **No value is reserved as a signal.** The old version could not
  allow `low - 1` as an answer; this one could accept any range.

## `NULL`: a pointer to nothing

Sometimes a pointer has nothing to point to. C has a special pointer
value for that: **`NULL`**, defined in `<stdio.h>`, `<stdlib.h>`,
`<string.h>` and a few other headers. It is the address 0, which no
variable ever has. In Chapter 25 the preprocessor output showed `NULL`
as `((void *)0)`: the number 0 cast to a pointer.

`NULL` is used in two directions:

- **A function returns `NULL` to say "no result".** `fgets` returns a
  pointer to the array it filled when it read a line, and `NULL` when
  there was nothing left to read. That is why `fgets(...) == NULL`
  means "end of input" since Chapter 18.
- **A caller passes `NULL` to say "I do not need this".** `time` from
  Chapter 12 can store the current time through a pointer parameter as
  well as return it. `time(NULL)` says "do not store it anywhere, just
  return it".

A function that accepts `NULL` must check for it before using `*`. This
is `exercises/26/05-null.c`:

```c
// Chapter 26 example: NULL is a pointer that points to nothing. A
// function can accept NULL for a result the caller does not want, and
// must check for it before using the pointer.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o null exercises/26/05-null.c
// Run:     ./null

#include <stdio.h>

// Returns the number of words. When longest is not NULL, the length of
// the longest word is stored there.
size_t count_words(const char text[], size_t *longest) {
    size_t words = 0;
    size_t length = 0;
    size_t max_length = 0;

    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            length = 0;
        } else {
            if (length == 0) {
                words++;
            }
            length++;
            if (length > max_length) {
                max_length = length;
            }
        }
    }

    if (longest != NULL) {
        *longest = max_length;
    }
    return words;
}

int main(void) {
    const char text[] = "the quick brown fox jumped";
    size_t longest = 0;
    int *nowhere = NULL;

    printf("Words: %zu\n", count_words(text, NULL));

    size_t words = count_words(text, &longest);
    printf("Words: %zu, longest: %zu letters\n", words, longest);

    if (nowhere == NULL) {
        puts("nowhere points to nothing.");
    }
    return 0;
}
```

Output:

    Words: 5
    Words: 5, longest: 6 letters
    nowhere points to nothing.

- **The first call** only wants the count, so it passes `NULL`.
  `count_words` sees that `longest` is `NULL` and skips the store.
- **The second call** passes `&longest` and gets both results.
- **`int *nowhere = NULL;`** is the way to declare a pointer that has
  nothing to point to yet. Unlike an uninitialised pointer, its value
  is known, and `nowhere == NULL` can test it.

Dereferencing `NULL` is the same mistake as dereferencing garbage.
`*nowhere = 5;` added before `return 0;` compiles without a warning,
and the program prints its three lines and then stops with:

    Segmentation fault (core dumped)

Check before you use: `if (p != NULL)`, as `count_words` does. A
function that can return `NULL`, such as `fgets`, is always checked
before its result is used.

::: try-this
Call `count_words` in `exercises/26/05-null.c` with an empty text, `""`.
What are the two results? Then take the `if (longest != NULL)` out of
`count_words` and run the program again.
:::

## `const` and pointers

A pointer parameter lets a function change the caller's variable. When
the function should only read it, say so with `const`, as for array
parameters in Chapter 22. With pointers, `const` can stand in two
places, and they mean different things. This is
`exercises/26/06-const.c`:

```c
// Chapter 26 example: const with pointers. A pointer to const int can
// read but not change the variable; a const pointer cannot be moved.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o const exercises/26/06-const.c
// Run:     ./const

#include <stdio.h>

void show(const int *value) {
    printf("Value: %d\n", *value);
}

int main(void) {
    int health = 100;
    int mana = 40;

    const int *reader = &health;    // may not change health through reader
    printf("reader sees %d\n", *reader);
    reader = &mana;                 // may point somewhere else
    printf("reader sees %d\n", *reader);

    int *const fixed = &health;     // always points to health
    *fixed = 80;                    // may change health
    printf("health is %d\n", health);

    show(&health);
    show(&mana);
    return 0;
}
```

Output:

    reader sees 100
    reader sees 40
    health is 80
    Value: 80
    Value: 40

| Declaration | `*p = ...` | `p = ...` |
|---|---|---|
| `const int *p` | not allowed | allowed |
| `int *const p` | allowed | not allowed |

Read the declaration from the name to the left: `reader` is a pointer
(`*`) to an `int` that is `const`; `fixed` is a `const` pointer (`*`)
to an `int`. Trying the forbidden one gives an error. `*reader = 0;`:

    exercises/26/06-const.c: In function 'main':
    exercises/26/06-const.c:18:13: error: assignment of read-only location '*reader'
       18 |     *reader = 0;
          |             ^

and `fixed = &mana;`:

    exercises/26/06-const.c: In function 'main':
    exercises/26/06-const.c:22:11: error: assignment of read-only variable 'fixed'
       22 |     fixed = &mana;
          |           ^

The first form is the one you will use: **`const int *` on a parameter
promises that the function only reads through it**, like `show` above.
It is the type GCC named in Chapter 22's `sizeof` warning,
`'const int *'`: an array parameter `const int values[]` is really this
pointer, as the next chapter explains. `int *const` is rare; it is
shown here so you can read it.

## Several results through pointer parameters

A function returns one value. To hand back two, the caller passes two
addresses. This is `exercises/26/07-min-max.c`:

```c
// Chapter 26 example: a function with two results. The lowest and the
// highest value go to the caller's variables through two pointers.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o min-max exercises/26/07-min-max.c
// Run:     ./min-max

#include <stdio.h>

// count must be at least 1.
void min_max(const int values[], size_t count, int *min, int *max) {
    *min = values[0];
    *max = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < *min) {
            *min = values[i];
        }
        if (values[i] > *max) {
            *max = values[i];
        }
    }
}

int main(void) {
    int temps[7] = {21, 25, 19, 28, 22, 17, 24};
    size_t count = sizeof(temps) / sizeof(temps[0]);
    int lowest = 0;
    int highest = 0;

    min_max(temps, count, &lowest, &highest);
    printf("Lowest %d, highest %d, range %d\n", lowest, highest, highest - lowest);
    return 0;
}
```

Output:

    Lowest 17, highest 28, range 11

This is the min-max loop of Chapter 20, but the running lowest and
highest are kept in the caller's variables, through `*min` and `*max`.
Parameters that exist to receive results are called **output
parameters**. Give them names that say what comes out, and write the
inputs first and the outputs last, as here.

::: try-this
Add a third output parameter, `double *average`, to `min_max` in
`exercises/26/07-min-max.c`, and print the average with one decimal.
:::

## A pointer to the count

Chapter 23's `insert_at` and `remove_at` returned the new count, and
the caller had to write `count = insert_at(...)`. Forgetting `count =`
compiled without a warning and left `count` wrong. With a pointer to
the count, the functions update it themselves, and the return value is
free to say whether anything happened. This is
`exercises/26/08-count-pointer.c`:

```c
// Chapter 26 example: insert_at and remove_at from Chapter 23, with a
// pointer to the count. The functions update the caller's count
// themselves and return whether they did anything.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-pointer exercises/26/08-count-pointer.c
// Run:     ./count-pointer

#include <stdbool.h>
#include <stdio.h>

void print_list(const int values[], size_t count) {
    printf("[");
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("] (%zu used)\n", count);
}

bool insert_at(int values[], size_t *count, size_t capacity, size_t pos, int value) {
    if (*count == capacity || pos > *count) {
        return false;
    }
    for (size_t i = *count; i > pos; i--) {
        values[i] = values[i - 1];
    }
    values[pos] = value;
    (*count)++;
    return true;
}

bool remove_at(int values[], size_t *count, size_t pos) {
    if (pos >= *count) {
        return false;
    }
    for (size_t i = pos; i + 1 < *count; i++) {
        values[i] = values[i + 1];
    }
    (*count)--;
    return true;
}

int main(void) {
    int list[5] = {0};
    const size_t CAPACITY = sizeof(list) / sizeof(list[0]);
    size_t count = 0;

    insert_at(list, &count, CAPACITY, count, 30);
    insert_at(list, &count, CAPACITY, count, 50);
    insert_at(list, &count, CAPACITY, 0, 10);
    print_list(list, count);

    remove_at(list, &count, 1);
    print_list(list, count);

    for (int value = 60; value <= 100; value += 10) {
        if (!insert_at(list, &count, CAPACITY, count, value)) {
            printf("No room for %d\n", value);
        }
    }
    print_list(list, count);

    if (!remove_at(list, &count, 7)) {
        puts("Nothing at position 7");
    }
    return 0;
}
```

Output:

    [10, 30, 50] (3 used)
    [10, 50] (2 used)
    No room for 90
    No room for 100
    [10, 50, 60, 70, 80] (5 used)
    Nothing at position 7

- **`size_t *count`** points to the caller's count. Inside, `*count` is
  that count: `*count == capacity`, `values[*count]`, `i + 1 < *count`.
- **The call** passes `&count`. A call without `&` does not compile, so
  the count can no longer be forgotten.
- **The return value** is `true` or `false`. A caller that does not care
  ignores it, as the first calls do; the loop uses it to report a full
  list.

Note the brackets in **`(*count)++;`**. Without them, `*count++` means
`*(count++)`: `++` belongs to `count`, so it moves the *pointer* one
step on and reads the value it pointed to, without changing it. GCC
warns:

    exercises/26/08-count-pointer.c: In function 'insert_at':
    exercises/26/08-count-pointer.c:29:5: warning: value computed is not used [-Wunused-value]
       29 |     *count++;
          |     ^~~~~~~~

and the program prints `[] (0 used)` three times: every insert put its
value at index 0 and left the caller's count at 0. The same holds for
`--`, and for `+=`, where `*count += 1` works without brackets because
`*` binds before `+=`. When in doubt, write the brackets.

::: warn
`++` and `--` bind tighter than the `*` in front of them. To add 1 to
the variable a pointer points to, write `(*p)++`, never `*p++`.
:::

## Never return the address of a local variable

Chapter 24 explained that a local variable ends when its function
returns. Its address still exists as a number, but the memory behind
it no longer belongs to the variable. A function that returns such an
address hands its caller a pointer to nothing valid. Suppose this
function were added to `exercises/26/07-min-max.c`:

```c
int *lowest_of(const int values[], size_t count) {
    int lowest = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < lowest) {
            lowest = values[i];
        }
    }
    return &lowest;
}
```

with `int *p = lowest_of(temps, count);` and
`printf("lowest_of: %d\n", *p);` in `main`. GCC warns:

    exercises/26/07-min-max.c: In function 'lowest_of':
    exercises/26/07-min-max.c:29:12: warning: function returns address of local variable [-Wreturn-local-addr]
       29 |     return &lowest;
          |            ^~~~~~~

Run anyway, the program prints nothing and stops with
`Segmentation fault (core dumped)`. GCC knows the address is useless and
returns `NULL` in its place, so `*p` crashes right away. Without that
replacement, the program would read whatever happens to be in that
memory by then. Either way, the result is wrong.

There are three right ways:

- **Return the value, not its address**: `int lowest_of(...)` with
  `return lowest;`. This is what Chapter 21 did.
- **Let the caller own the variable** and pass its address in, as
  `min_max` does with `&lowest`.
- **Return the address of something that outlives the function**, such
  as an element of the caller's array (Chapter 27), or memory from
  `malloc`, which Chapter 29 introduces.

## Homework

Homework files are in `exercises/26/homework/`. Each starter compiles and
runs as it is, except Problem 4. Replace the `TODO` parts with your own
code.

::: homework
### Problem 1 — Double it

Open `exercises/26/homework/01-double-it.c`. Write
`void double_it(int *value)`, which doubles the caller's variable, and
`void add_to(int *total, int amount)`, which adds `amount` to it. Use
them so that the program prints:

    coins: 7
    coins after double_it: 14
    coins after double_it: 28
    total: 25

### Problem 2 — Sort three

Open `exercises/26/homework/02-sort-three.c`. Write
`void sort_three(int *a, int *b, int *c)`, which puts the caller's three
variables in order, `*a <= *b <= *c`, using the `swap` function in the
file:

    3 1 2 -> 1 2 3
    9 8 7 -> 7 8 9
    5 5 1 -> 1 5 5

### Problem 3 — Divide with a remainder

Open `exercises/26/homework/03-divide.c`. Write
`bool divide(int dividend, int divisor, int *quotient, int *remainder)`.
It stores both results and returns `true`, or returns `false` for a
divisor of 0. The program reads two numbers per line until the input
ends:

    Two numbers: 17 5
    17 / 5 = 3 remainder 2
    Two numbers: 8 0
    Cannot divide by zero.

### Problem 4 — Fix the pointers

Open `exercises/26/homework/04-fix-the-pointers.c`. It does not compile.
Fix every error and warning, compiling again after each fix, until it
compiles with no warnings and prints:

    Health 100, gold 50
    Health 70, gold 65
    Potions: 2

### Challenge — A stack of numbers

Open `exercises/26/homework/05-stack.c`. A **stack** adds values at the
end and takes them off from the end. Write
`bool push(int values[], size_t *count, size_t capacity, int value)`
and `bool pop(int values[], size_t *count, int *value)`, then handle the
commands `push N`, `pop` and `show`:

Input:

```text
pop
push 3
push 8
show
pop
```

Output:

    A stack of up to 4 numbers.
    > pop
    Stack is empty.
    > push 3
    > push 8
    > show
    Stack: 3 8 (2)
    > pop
    Popped 8
:::

Stuck or finished? Open the
[homework solutions page](26-pointers-solutions.html).
