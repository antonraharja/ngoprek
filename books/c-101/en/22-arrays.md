# 22. Arrays

The min-max program of Chapter 20 read five temperatures and kept only
the lowest and the highest. Each value was gone as soon as the next one
was read. That is enough for a running total, but not for a question
such as "which days were warmer than the average?": the average is only
known after the last value, and by then the first four are lost.

Five separate variables, `day1` to `day5`, would keep them, but every
line of code that uses them has to be written five times, and a loop
cannot walk through them. An **array** solves both problems: one name
for a fixed number of values of the same type, stored side by side and
picked by position.

You have used arrays since Chapter 13: a string lives in a `char` array.
This chapter covers arrays of any type, how to loop over them, and how
to pass them to the functions of Chapter 21. The examples are in
`exercises/22/`.

## Declaring an array

```c
int scores[5] = {90, 85, 72, 64, 99};
```

- **`int`** is the type of every element. An array holds values of one
  type only.
- **`scores`** is the name of the whole array.
- **`[5]`** is the number of elements. It is fixed when the program is
  compiled and never changes.
- **`{90, 85, 72, 64, 99}`** is the **initialiser list**: the starting
  values, in order.

Each value is an **element**. `scores[0]` is the first, `scores[4]` the
last: as with strings, the index starts at 0, so an array of 5 elements
has the indexes 0 to 4. An element works like an ordinary `int`
variable: you can print it, assign to it and use it in arithmetic. This
is `exercises/22/01-first-array.c`:

```c
// Chapter 22 example: declare an int array, read and change elements, loop over it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o first-array exercises/22/01-first-array.c
// Run:     ./first-array

#include <stdio.h>

int main(void) {
    int scores[5] = {90, 85, 72, 64, 99};

    printf("First score: %d\n", scores[0]);
    printf("Last score:  %d\n", scores[4]);

    scores[2] = 75;             // replace the third score
    scores[3] += 10;            // add 10 to the fourth score

    for (size_t i = 0; i < 5; i++) {
        printf("scores[%zu] = %d\n", i, scores[i]);
    }
    return 0;
}
```

Output:

    First score: 90
    Last score:  99
    scores[0] = 90
    scores[1] = 85
    scores[2] = 75
    scores[3] = 74
    scores[4] = 99

The loop is the shape from Chapter 18 for positions: start at 0, run
while `i < 5`. The counter is a `size_t`, as for string positions, and
is printed with `%zu`. Inside the brackets any expression that gives a
whole number can stand: `scores[i]`, `scores[i + 1]`, `scores[count - 1]`.

## Initialising

There are several ways to give an array its starting values. This is
`exercises/22/02-initialise.c`:

```c
// Chapter 22 example: ways to initialise an array, and counting its elements.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o initialise exercises/22/02-initialise.c
// Run:     ./initialise

#include <stdio.h>

int main(void) {
    int full[4] = {3, 1, 4, 1};
    int partial[4] = {7, 8};                // the rest become 0
    int zeros[4] = {0};                     // every element becomes 0
    double prices[] = {1.50, 2.25, 0.99};   // size taken from the list: 3

    for (size_t i = 0; i < 4; i++) {
        printf("%zu: full %d, partial %d, zeros %d\n", i, full[i], partial[i], zeros[i]);
    }

    size_t count = sizeof(prices) / sizeof(prices[0]);

    printf("sizeof(prices):    %zu\n", sizeof(prices));
    printf("sizeof(prices[0]): %zu\n", sizeof(prices[0]));
    printf("count:             %zu\n", count);

    for (size_t i = 0; i < count; i++) {
        printf("prices[%zu] = %.2f\n", i, prices[i]);
    }
    return 0;
}
```

Output:

    0: full 3, partial 7, zeros 0
    1: full 1, partial 8, zeros 0
    2: full 4, partial 0, zeros 0
    3: full 1, partial 0, zeros 0
    sizeof(prices):    24
    sizeof(prices[0]): 8
    count:             3
    prices[0] = 1.50
    prices[1] = 2.25
    prices[2] = 0.99

- **A full list** gives every element a value.
- **A shorter list** fills the first elements, and the rest become `0`.
  `partial` gets `7` and `8`, then two zeros.
- **`= {0}`** is the short form of that rule: the first element gets
  `0`, and so do all the others. Use it for an array that the program
  fills later.
- **No size** in the brackets: the compiler counts the list. `prices`
  has 3 elements.

An array declared without any initialiser, such as `int temps[5];`,
holds garbage, like the uninitialised variable of Chapter 11. GCC does
not always warn about reading it, so give every array a starting value.

A list with more values than the size, such as `int a[2] = {1, 2, 3};`,
gets the warning `excess elements in array initializer`, and the extra
values are dropped.

## Counting the elements with `sizeof`

`sizeof` gives the size of the whole array in bytes: 3 `double` values
of 8 bytes each make 24. Divided by the size of one element, it gives
the number of elements:

```c
size_t count = sizeof(prices) / sizeof(prices[0]);
```

Write the size once, in the declaration, and let this line work out the
count. When you add a fourth price to the list, the loops follow without
another change. The loops over `full`, `partial` and `zeros` above still
say `4`, and would have to be changed by hand.

::: note
Why not keep the size in a constant, `const int SIZE = 4;`, and declare
`int zeros[SIZE] = {0};`? In C, a `const` variable is not a constant
in the sense the array size needs, so the array becomes a
*variable-length array*, and those cannot have an initialiser list:

    exercises/22/02-initialise.c: In function 'main':
    exercises/22/02-initialise.c:11:23: error: variable-sized object may not be initialized except with an empty initializer
       11 |     int zeros[SIZE] = {0};
          |                       ^

This book writes array sizes as numbers and gets the count with
`sizeof`. Chapter 25 shows `#define`, which can give such a number a
name.
:::

## Filling an array from input

Back to the question from the start of the chapter. This is
`exercises/22/03-above-average.c`:

```c
// Chapter 22 example: keep every value in an array, so the program can
// look at them a second time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o above-average exercises/22/03-above-average.c
// Run:     ./above-average

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int temps[5] = {0};
    size_t count = sizeof(temps) / sizeof(temps[0]);
    char line[50] = "";
    int total = 0;

    for (size_t i = 0; i < count; i++) {
        printf("Temperature on day %zu: ", i + 1);
        fgets(line, sizeof line, stdin);
        temps[i] = atoi(line);
        total += temps[i];
    }

    double average = (double) total / count;
    printf("Average: %.1f\n", average);

    for (size_t i = 0; i < count; i++) {
        if (temps[i] > average) {
            printf("Day %zu was above average: %d\n", i + 1, temps[i]);
        }
    }
    return 0;
}
```

A run:

    Temperature on day 1: 21
    Temperature on day 2: 25
    Temperature on day 3: 19
    Temperature on day 4: 28
    Temperature on day 5: 22
    Average: 23.0
    Day 2 was above average: 25
    Day 4 was above average: 28

Two loops over the same array:

1. The first loop reads each answer into `temps[i]` and adds it to the
   total. The array starts as `{0}` and is filled one element per round.
2. After the loop the average is known. The second loop goes over the
   stored values again and compares each with it.

The day number shown to the user is `i + 1`, so the program counts days
from 1 while the array counts from 0. The `(double)` cast keeps the
fraction of the average, as in Chapter 20.

::: try-this
Change `exercises/22/03-above-average.c` to read seven days instead of
five. Only one number in the file has to change. Then make it also print
the days that were below the average.
:::

## Out of bounds

`scores` has the indexes 0 to 4. C does not check an index while the
program runs: `scores[5]` reads whatever lies in memory right after the
array, and `scores[5] = 1;` overwrites it. This is called an access
**out of bounds**. Its result is **undefined behavior**, like the
integer overflow of Chapter 12: the program may print a wrong value,
crash, or seem to work.

The most common way to get there is a loop with `<=` where `<` belongs.
`exercises/22/04-off-by-one.c` has that bug on purpose:

```c
// Chapter 22 example: this program has a bug on purpose.
// The loop runs while i <= count, so the last round reads scores[5],
// one element past the end of the array. Compile it, run it, then
// change <= to < and run it again.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o off-by-one exercises/22/04-off-by-one.c
// Run:     ./off-by-one

#include <stdio.h>

int main(void) {
    int scores[5] = {90, 85, 72, 64, 99};
    size_t count = sizeof(scores) / sizeof(scores[0]);
    int total = 0;

    for (size_t i = 0; i <= count; i++) {      // BUG: should be i < count
        total += scores[i];
    }

    printf("Total: %d\n", total);
    return 0;
}
```

GCC compiles it without a warning, and here it printed:

    Total: 410

That is the correct total of the five scores. The sixth round read
`scores[5]`, which happened to be `0` on this machine. With other
compiler settings, another program around it, or another machine, the
same line can read any other number. A program that looks right is not
proof that it is right.

GCC can find some of these bugs when it optimises the program. The
option `-O2` tells GCC to make the program faster, and the extra analysis
for that also feeds some warnings:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -O2 -o off-by-one exercises/22/04-off-by-one.c
```

Output:

    exercises/22/04-off-by-one.c: In function 'main':
    exercises/22/04-off-by-one.c:17:24: warning: iteration 5 invokes undefined behavior [-Waggressive-loop-optimizations]
       17 |         total += scores[i];
          |                  ~~~~~~^~~
    exercises/22/04-off-by-one.c:16:26: note: within this loop
       16 |     for (size_t i = 0; i <= count; i++) {      // BUG: should be i < count
          |                        ~~^~~~~~~~

"Iteration 5" is the round with `i == 5`. A fixed index past the end is
caught the same way. With `printf("After the end: %d\n", scores[5]);`
added to `exercises/22/01-first-array.c`, `-O2` gives:

    exercises/22/01-first-array.c: In function 'main':
    exercises/22/01-first-array.c:12:5: warning: array subscript 5 is above array bounds of 'int[5]' [-Warray-bounds=]
       12 |     printf("After the end: %d\n", scores[5]);
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    exercises/22/01-first-array.c:8:9: note: while referencing 'scores'
        8 |     int scores[5] = {90, 85, 72, 64, 99};
          |         ^~~~~~

Without `-O2`, neither warning appears. And with `-O2`, GCC only sees
an index it can work out while compiling; an index typed by the user is
never checked. So the real protection is the loop shape: start at `0`,
test `i < count`, and take `count` from `sizeof`. Chapter 30 shows tools
that catch out-of-bounds access while the program runs.

::: try-this
Compile `exercises/22/04-off-by-one.c` with and without `-O2`. Then fix
the loop and compile it with `-O2` again: the warning is gone.
:::

## Arrays cannot be assigned

Chapter 13 showed that `=` cannot put new text into a `char` array. The
same is true for every array: `copy = original;` does not compile, even
when both arrays have the same type and size. Copy the elements one by
one instead. This is `exercises/22/05-copy.c`:

```c
// Chapter 22 example: copy an array one element at a time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy exercises/22/05-copy.c
// Run:     ./copy

#include <stdio.h>

int main(void) {
    int original[4] = {10, 20, 30, 40};
    int copy[4] = {0};
    size_t count = sizeof(original) / sizeof(original[0]);

    for (size_t i = 0; i < count; i++) {
        copy[i] = original[i];
    }

    copy[0] = 99;               // changes only the copy

    for (size_t i = 0; i < count; i++) {
        printf("original[%zu] = %d, copy[%zu] = %d\n", i, original[i], i, copy[i]);
    }
    return 0;
}
```

Output:

    original[0] = 10, copy[0] = 99
    original[1] = 20, copy[1] = 20
    original[2] = 30, copy[2] = 30
    original[3] = 40, copy[3] = 40

After the loop the two arrays are separate: changing `copy[0]` leaves
`original` alone. Replacing the loop with `copy = original;` gives:

    exercises/22/05-copy.c: In function 'main':
    exercises/22/05-copy.c:12:10: error: assignment to expression with array type
       12 |     copy = original;
          |          ^

"Expression with array type" is the array `copy`. For the same reason,
`==` cannot compare two arrays (Chapter 16 showed the warning for
strings). To compare, loop over the elements and compare them in pairs.

## Passing an array to a function

A function that works on an array takes it as a parameter with empty
brackets, and **its element count as a second parameter**. This is
`exercises/22/06-functions.c`:

```c
// Chapter 22 example: pass an array and its element count to functions.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o functions exercises/22/06-functions.c
// Run:     ./functions

#include <stdio.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("\n");
}

int sum(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int main(void) {
    int week[7] = {3, 5, 2, 8, 6, 4, 7};
    int weekend[2] = {9, 1};
    size_t week_count = sizeof(week) / sizeof(week[0]);
    size_t weekend_count = sizeof(weekend) / sizeof(weekend[0]);

    print_values(week, week_count);
    printf("Sum: %d\n", sum(week, week_count));

    print_values(weekend, weekend_count);
    printf("Sum: %d\n", sum(weekend, weekend_count));
    return 0;
}
```

Output:

    3, 5, 2, 8, 6, 4, 7
    Sum: 35
    9, 1
    Sum: 10

- **`const int values[]`** declares a parameter that receives an array
  of `int`. The brackets stay empty: the function accepts arrays of any
  length. `const` promises that the function only reads the elements
  (more below).
- **`size_t count`** tells the function how many elements there are.
- **The call** passes the array by its name, without brackets:
  `sum(week, week_count)`.

The same two functions work for `week`, with 7 elements, and `weekend`,
with 2. That is why the count is a parameter.

Why not let the function work out the count with `sizeof`? Because a
function does not receive the array itself. It receives only where the
array starts, so `sizeof` inside the function measures that, not the
array. GCC warns when you try it. With
`printf("sizeof(values): %zu\n", sizeof(values));` as the first line of
`print_values`:

    exercises/22/06-functions.c: In function 'print_values':
    exercises/22/06-functions.c:8:43: warning: 'sizeof' on array function parameter 'values' will return size of 'const int *' [-Wsizeof-array-argument]
        8 |     printf("sizeof(values): %zu\n", sizeof(values));
          |                                           ^
    exercises/22/06-functions.c:7:29: note: declared here
        7 | void print_values(const int values[], size_t count) {
          |                   ~~~~~~~~~~^~~~~~~~

and the program prints `sizeof(values): 8` for both arrays, 7 elements
and 2 alike. `const int *` is a *pointer*, which Chapter 26 introduces;
Chapter 27 explains why an array turns into one when it is passed. For
now the rule is: **`sizeof(a) / sizeof(a[0])` works only where the
array is declared.** Work out the count there and pass it on.

::: try-this
Add a third array to `exercises/22/06-functions.c`, `int month[]` with
any ten numbers, and print it and its sum with the same two functions.
:::

## A function can change the caller's array

Chapter 21 showed that a function gets a copy of each argument: changing
an `int` parameter does not change the caller's variable. Arrays are
different. Since the function receives where the array starts, it works
on the caller's elements themselves, not on a copy. This is
`exercises/22/07-change-caller.c`:

```c
// Chapter 22 example: a function can change the elements of the
// caller's array, but not the caller's int variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o change-caller exercises/22/07-change-caller.c
// Run:     ./change-caller

#include <stdio.h>

void add_bonus_to_one(int score, int bonus) {
    score += bonus;
    printf("Inside add_bonus_to_one: %d\n", score);
}

void add_bonus(int values[], size_t count, int bonus) {
    for (size_t i = 0; i < count; i++) {
        values[i] += bonus;
    }
}

int main(void) {
    int single = 70;
    int scores[3] = {70, 82, 64};

    add_bonus_to_one(single, 5);
    printf("single after the call: %d\n", single);

    add_bonus(scores, 3, 5);
    printf("scores after the call: %d, %d, %d\n", scores[0], scores[1], scores[2]);
    return 0;
}
```

Output:

    Inside add_bonus_to_one: 75
    single after the call: 70
    scores after the call: 75, 87, 69

`add_bonus_to_one` changed its own copy of `single`, and the caller's
`single` is still 70. `add_bonus` changed the caller's `scores`. That is
useful: a function can fill, sort or clean up an array for its caller,
as the next chapter does many times. It also means that any function you
pass an array to *could* change it. Chapter 27 explains what happens
underneath.

This is what `const` is for. `print_values` and `sum` above take
`const int values[]`, which says "this function does not change the
elements". If the function tries anyway, for example with
`values[i] = 0;` inside the loop of `sum`, GCC stops:

    exercises/22/06-functions.c: In function 'sum':
    exercises/22/06-functions.c:21:19: error: assignment of read-only location '*(values + (sizetype)(i * 4))'
       21 |         values[i] = 0;
          |                   ^

The location is written in the pointer form of Chapter 27; it is
`values[i]`. "Read-only" is the `const`. Write `const` on every array
parameter whose elements the function only reads, and leave it off
when changing them is the function's job, as in `add_bonus`.

## Strings revisited

A string is a `char` array, so everything above applies to it. A
function takes it as `char text[]`, or `const char text[]` when it only
reads the text. One thing is different: a string carries its own end,
the `'\0'`. A function that reads a string needs no count; it loops
until the `'\0'`, as the loops of Chapter 18 did. This is
`exercises/22/08-string-functions.c`:

```c
// Chapter 22 example: a string is a char array, so functions take it
// the same way. The '\0' marks the end, so no count is needed to read it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o string-functions exercises/22/08-string-functions.c
// Run:     ./string-functions

#include <ctype.h>
#include <stdio.h>

size_t count_char(const char text[], char wanted) {
    size_t count = 0;
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == wanted) {
            count++;
        }
    }
    return count;
}

void make_upper(char text[]) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        text[i] = toupper(text[i]);
    }
}

void make_greeting(char out[], size_t size, const char name[]) {
    snprintf(out, size, "Hello, %s!", name);
}

int main(void) {
    char name[20] = "Keiko Tanaka";
    char greeting[40] = "";

    printf("'a' appears %zu times in %s\n", count_char(name, 'a'), name);

    make_upper(name);
    printf("%s\n", name);

    make_greeting(greeting, sizeof(greeting), name);
    puts(greeting);
    return 0;
}
```

Output:

    'a' appears 3 times in Keiko Tanaka
    KEIKO TANAKA
    Hello, KEIKO TANAKA!

- **`count_char`** only reads, so its parameter is `const char text[]`.
- **`make_upper`** changes the caller's text in place, like `add_bonus`
  changed the caller's scores. No `const`.
- **`make_greeting`** writes a new string into `out`. Reading stops at a
  `'\0'`, but writing has to stop at the end of the array, and the
  function cannot find that out with `sizeof`. So the caller passes the
  size, `sizeof(greeting)`, and `snprintf` uses it as its limit
  (Chapter 14).

That is the general rule for text: **a function that reads a string
needs only the string; a function that writes into a `char` array needs
the array and its size.** `fgets(line, sizeof line, stdin)` from
Chapter 15 follows the same rule: the array and its size.

This also settles a point left open in Chapter 21: a function such as
`read_in_range` can now take the text of its question as a parameter,
`const char prompt[]`, and the call can pass a string literal:
`read_in_range("Level (1 to 99): ", 1, 99)`.

::: try-this
Add a function `void make_lower(char text[])` to
`exercises/22/08-string-functions.c` and call it after the greeting.
Then try to change `count_char` so that it also changes `text[i]`, and
read the error.
:::

## Homework

Homework files are in `exercises/22/homework/`. Each starter compiles and
runs as it is. Replace the `TODO` parts with your own code.

::: homework
### Problem 1 — Daily steps

Open `exercises/22/homework/01-steps.c`. An array holds the steps walked
on each day of a week. Print one line per day, numbered from 1, then the
total and the average with one decimal. The last two lines are:

    Total: 52600
    Average: 7514.3

Get the number of days with `sizeof`.

### Problem 2 — Reverse order

Open `exercises/22/homework/02-reverse-order.c`. Read five whole numbers,
one per line, into an array, then print them in the opposite order. For
3, 8, 1, 9 and 4 the last line is:

    Reversed: 4 9 1 8 3

### Problem 3 — Count above a limit

Open `exercises/22/homework/03-count-above.c`. Write a function
`size_t count_above(const int values[], size_t count, int limit)` that
returns how many elements are greater than `limit`. Call it for the two
arrays in the file, which have different lengths:

    Morning: 3 above 50
    Evening: 1 above 50

### Problem 4 — Capitalise words

Open `exercises/22/homework/04-capitalise.c`. Write a function
`void capitalise(char text[])` that makes the first letter of each word
upper case and every other letter lower case, in the caller's array. For
`keIKo ana TANAKA` the program prints:

    Keiko Ana Tanaka

### Challenge — Letter counts

Open `exercises/22/homework/05-letter-counts.c`. Read a line and count how
often each letter appears, ignoring case, in an `int counts[26]`: one
counter per letter, `counts[0]` for `a`. Then print each letter that
appears at least once. For `Keiko Tanaka`:

    a: 3
    e: 1
    i: 1
    k: 3
    n: 1
    o: 1
    t: 1

Hint: the codes of `'a'` to `'z'` follow each other, so
`c - 'a'` is 0 for `'a'` and 25 for `'z'`.
:::

Stuck or finished? Open the
[homework solutions page](22-arrays-solutions.html).
