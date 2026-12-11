# 27. Pointers and arrays

Chapter 22 left a few questions open. Why does a function that receives
an array see the caller's elements and not a copy? Why does `sizeof` on
an array parameter give 8, the size of a pointer? Why did GCC write
`values[i]` as `*(values + (sizetype)(i * 4))` in an error message? And
Chapter 15 asked why `scanf` needs `&` for an `int` but not for a `char`
array.

The answer to all four: in almost every expression, an array name
stands for a **pointer to its first element**. This chapter shows what
that means, how to move a pointer along an array, and how to sort any
array with the library function `qsort`. The examples are in
`exercises/27/`.

## An array name becomes a pointer

The elements of an array lie side by side in memory, with no gaps. When
you use the name of an array in an expression, C turns it into the
address of element 0. This is called **array decay**: the array
"decays" into a pointer. This is `exercises/27/01-decay.c`:

```c
// Chapter 27 example: an array name used in an expression becomes a
// pointer to its first element.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o decay exercises/27/01-decay.c
// Run:     ./decay

#include <stdio.h>

int main(void) {
    int scores[5] = {90, 85, 72, 64, 99};
    int *p = scores;            // the same as p = &scores[0]

    printf("scores:     %p\n", (void *) scores);
    printf("&scores[0]: %p\n", (void *) &scores[0]);
    printf("p:          %p\n", (void *) p);

    printf("*p = %d, p[1] = %d, p[4] = %d\n", *p, p[1], p[4]);
    p[1] = 80;                  // changes scores[1]
    printf("scores[1] = %d\n", scores[1]);

    printf("sizeof(scores): %zu\n", sizeof(scores));
    printf("sizeof(p):      %zu\n", sizeof(p));
    return 0;
}
```

A run (the addresses differ every time):

    scores:     0x7ffeabb4aec0
    &scores[0]: 0x7ffeabb4aec0
    p:          0x7ffeabb4aec0
    *p = 90, p[1] = 85, p[4] = 99
    scores[1] = 80
    sizeof(scores): 20
    sizeof(p):      8

- **`int *p = scores;`** needs no `&`. `scores` becomes `&scores[0]`,
  an `int *`, and the three printed addresses are the same.
- **`p[1]`** works on a pointer just as on an array, and `p[1] = 80`
  changes `scores[1]`: `p` points into `scores`; it is not a copy.
- **`sizeof(scores)`** is 20, the whole array. `sizeof` is one of the
  places where the array does *not* decay; `&scores` is the other.
  `sizeof(p)` is the size of the pointer, 8.

This explains two rules from Chapter 22. `copy = original;` cannot copy
an array: `original` on the right becomes an address, and `copy` on the
left is not a pointer variable that could take one. An array is the
elements themselves, and C has no `=` for all of them at once. And
`sizeof(a) / sizeof(a[0])` only works where the array itself is
declared: anywhere else you only have a pointer.

## Pointer arithmetic

A pointer to an element can be moved along the array with `+` and `-`.
`p + 1` is not the next byte, but the **next element**: the compiler
multiplies by the element size. For an `int *` that is 4 bytes on, for
a `double *` 8 bytes. This is `exercises/27/02-arithmetic.c`:

```c
// Chapter 27 example: pointer arithmetic counts in elements, not bytes.
// a[i] is the same as *(a + i).
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o arithmetic exercises/27/02-arithmetic.c
// Run:     ./arithmetic

#include <stdio.h>

int main(void) {
    int numbers[4] = {10, 20, 30, 40};
    double prices[4] = {1.50, 2.25, 0.99, 4.00};

    for (size_t i = 0; i < 4; i++) {
        printf("numbers + %zu = %p, *(numbers + %zu) = %d, numbers[%zu] = %d\n",
               i, (void *) (numbers + i), i, *(numbers + i), i, numbers[i]);
    }
    for (size_t i = 0; i < 4; i++) {
        printf("prices + %zu = %p, *(prices + %zu) = %.2f\n",
               i, (void *) (prices + i), i, *(prices + i));
    }

    int *first = &numbers[0];
    int *last = &numbers[3];
    printf("last - first = %td elements\n", last - first);
    return 0;
}
```

A run:

    numbers + 0 = 0x7ffec8581750, *(numbers + 0) = 10, numbers[0] = 10
    numbers + 1 = 0x7ffec8581754, *(numbers + 1) = 20, numbers[1] = 20
    numbers + 2 = 0x7ffec8581758, *(numbers + 2) = 30, numbers[2] = 30
    numbers + 3 = 0x7ffec858175c, *(numbers + 3) = 40, numbers[3] = 40
    prices + 0 = 0x7ffec8581760, *(prices + 0) = 1.50
    prices + 1 = 0x7ffec8581768, *(prices + 1) = 2.25
    prices + 2 = 0x7ffec8581770, *(prices + 2) = 0.99
    prices + 3 = 0x7ffec8581778, *(prices + 3) = 4.00
    last - first = 3 elements

The `int` addresses go up by 4 (`...50`, `...54`, `...58`, `...5c`),
the `double` addresses by 8. The program only ever adds 1.

`*(numbers + i)` and `numbers[i]` give the same value in every line.
That is not a coincidence: **`a[i]` is defined as `*(a + i)`**. The
brackets are a shorter way to write "move `i` elements on from `a`, and
take the element there". So indexing works on any pointer into an
array, and an array index is really a distance from the start.

Now the error message from Chapter 22 can be read:

    error: assignment of read-only location '*(values + (sizetype)(i * 4))'

GCC wrote `values[i]` in its long form, with the multiplication by the
element size, 4, spelled out. `sizetype` is GCC's own name for the type
it uses for sizes.

**Subtracting** two pointers into the same array gives the number of
elements between them: `last - first` is 3. The result has the type
`ptrdiff_t`, a signed whole number, printed with `%td`.

Pointer arithmetic is only valid inside one array, plus the position
**one past the last element**, which may be computed and compared but
not dereferenced. Anything further is out of bounds, with the same
undefined behavior as `scores[5]` in Chapter 22.

::: try-this
Add a `char letters[4] = "abc";` to `exercises/27/02-arithmetic.c` and
print `letters + i` for `i` from 0 to 3. By how much do these addresses
go up?
:::

## Array parameters are pointers

When an array is passed to a function, it decays like anywhere else:
the function receives the address of element 0. That is why C allows
two ways to write the parameter, and **they mean exactly the same**:

```c
int sum(const int values[], size_t count)
int sum(const int *values, size_t count)
```

The brackets are a reminder for the reader that an array is expected;
the compiler turns `const int values[]` into `const int *values`. This
is `exercises/27/03-parameters.c`:

```c
// Chapter 27 example: int values[] and int *values are the same
// parameter. The function receives a pointer to the first element.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parameters exercises/27/03-parameters.c
// Run:     ./parameters

#include <stdio.h>

int sum_brackets(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int sum_pointer(const int *values, size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int main(void) {
    int week[7] = {3, 5, 2, 8, 6, 4, 7};
    size_t count = sizeof(week) / sizeof(week[0]);

    printf("sum_brackets: %d\n", sum_brackets(week, count));
    printf("sum_pointer:  %d\n", sum_pointer(week, count));

    // Only the last three days: start at element 4.
    printf("Last three:   %d\n", sum_pointer(week + 4, 3));
    printf("Last three:   %d\n", sum_brackets(&week[4], 3));
    return 0;
}
```

Output:

    sum_brackets: 35
    sum_pointer:  35
    Last three:   17
    Last three:   17

- **Both functions** accept the same calls and give the same results.
  The body of `sum_pointer` uses `values[i]` too: indexing works on a
  pointer.
- **`week + 4`** and **`&week[4]`** are the same address. A function
  that receives it sees an array that starts at `week[4]`; with a count
  of 3 it adds 6, 4 and 7. Any part of an array can be passed this way.

This is what happened underneath in Chapter 22's `add_bonus`: the
function received the address of the caller's first element, so
`values[i] += bonus` was `*(values + i) += bonus`, a change to the
caller's element. A pointer parameter, as in Chapter 26, only written
with brackets.

It is also why `sizeof` cannot count the elements inside a function.
`sizeof(values)` measures the pointer. With
`printf("sizeof(values): %zu\n", sizeof(values));` as the first line of
`sum_brackets`, GCC warns as in Chapter 22:

    exercises/27/03-parameters.c: In function 'sum_brackets':
    exercises/27/03-parameters.c:9:43: warning: 'sizeof' on array function parameter 'values' will return size of 'const int *' [-Wsizeof-array-argument]
        9 |     printf("sizeof(values): %zu\n", sizeof(values));
          |                                           ^
    exercises/27/03-parameters.c:8:28: note: declared here
        8 | int sum_brackets(const int values[], size_t count) {
          |                  ~~~~~~~~~~^~~~~~~~

With `printf("elements: %zu\n", sizeof(values) / sizeof(values[0]));`
also added as the first line of `sum_pointer`, the pointer form gets
another warning:

    exercises/27/03-parameters.c: In function 'sum_pointer':
    exercises/27/03-parameters.c:18:46: warning: division 'sizeof (const int *) / sizeof (int)' does not compute the number of array elements [-Wsizeof-pointer-div]
       18 |     printf("elements: %zu\n", sizeof(values) / sizeof(values[0]));
          |                                              ^
    exercises/27/03-parameters.c:17:28: note: first 'sizeof' operand was declared here
       17 | int sum_pointer(const int *values, size_t count) {
          |                 ~~~~~~~~~~~^~~~~~

and prints `elements: 2`: 8 bytes of pointer divided by 4 bytes of
`int`. The count must come from the caller.

**Which form to write?** This book keeps `const int values[]` for a
parameter that receives a whole array, since it says "array" to the
reader, and uses `const int *` for a pointer that is moved along an
array, as in the next section. Both work in both cases.

## Walking through an array with a pointer

Instead of an index, a loop can move a pointer from element to
element. The loop stops at the position one past the last element,
`values + count`. This is `exercises/27/04-walk.c`:

```c
// Chapter 27 example: walk through an array with a pointer instead of
// an index. The loop stops when the pointer reaches one past the end.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o walk exercises/27/04-walk.c
// Run:     ./walk

#include <stdio.h>

void print_values(const int *values, size_t count) {
    const int *end = values + count;
    for (const int *p = values; p < end; p++) {
        printf("%d ", *p);
    }
    printf("\n");
}

void add_bonus(int *values, size_t count, int bonus) {
    int *end = values + count;
    for (int *p = values; p < end; p++) {
        *p += bonus;
    }
}

const int *find_highest(const int *values, size_t count) {
    const int *highest = values;
    for (const int *p = values + 1; p < values + count; p++) {
        if (*p > *highest) {
            highest = p;
        }
    }
    return highest;
}

int main(void) {
    int scores[6] = {70, 82, 64, 91, 58, 77};
    size_t count = sizeof(scores) / sizeof(scores[0]);

    print_values(scores, count);
    add_bonus(scores, count, 5);
    print_values(scores, count);

    const int *best = find_highest(scores, count);
    printf("Highest: %d at index %td\n", *best, best - scores);
    return 0;
}
```

Output:

    70 82 64 91 58 77 
    75 87 69 96 63 82 
    Highest: 96 at index 3

- **`p++`** moves the pointer one element on, the way `i++` moves an
  index. It changes `p`, not the element.
- **`p < end`** compares two pointers into the same array: the one
  closer to the start is the smaller. `<`, `<=`, `>` and `>=` are only
  defined for pointers into the same array (or one past its end);
  comparing pointers into two different variables with `<` is undefined
  behavior. `==` and `!=` work for any two pointers of the same type,
  and for a pointer and `NULL`.
- **`end`** is one past the last element. It is compared, never
  dereferenced.
- **`const int *`** in `print_values` and `find_highest` means "reads
  the elements", as `const int values[]` did. `add_bonus` changes them,
  so it takes `int *`.
- **`find_highest` returns a pointer** to the highest element. That is
  safe: the element belongs to the caller's array, which still exists
  after the function returns. Chapter 26 ruled out only the address of
  the function's own local variable. The caller gets the value with
  `*best` and the index with `best - scores`.

An index and a pointer do the same job here. Use whichever reads more
clearly; for most loops in this book that is still the index. Pointer
loops show up in library code, in string functions (Chapter 28), and
whenever a function should work on "the elements from here to there".

::: try-this
Add `const int *find_lowest(const int *values, size_t count)` to
`exercises/27/04-walk.c` and print the lowest score and its index.
:::

## Why `char` arrays take no `&` in `scanf`

Chapter 15 said: write `&` before an `int` or `double` variable passed
to `scanf`, and leave it off for a `char` array. Both rules come down
to the same thing: `scanf` and `sscanf` need an **address** to store
into.

- For `int age`, the value of `age` is not an address, so the call
  passes `&age`, an `int *`.
- For `char name[20]`, the name `name` already decays to `&name[0]`, a
  `char *`: the address where the first character goes.

This is `exercises/27/05-read-name.c`:

```c
// Chapter 27 example: why sscanf and scanf need & for an int but not
// for a char array. The array name already is an address.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-name exercises/27/05-read-name.c
// Run:     ./read-name

#include <stdio.h>

int main(void) {
    char line[50] = "";
    char name[20] = "";
    int age = 0;

    printf("Name and age: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%19s %d", name, &age) != 2) {
        puts("Please type a name and a number.");
        return 1;
    }
    printf("%s is %d.\n", name, age);
    return 0;
}
```

Two runs:

    Name and age: Keiko 34
    Keiko is 34.

    Name and age: Keiko
    Please type a name and a number.

`fgets(line, sizeof line, stdin)` follows the same rule: `line` is
passed without `&`, and `fgets` stores into it through the address.

Writing `&name` anyway gives a warning:

    exercises/27/05-read-name.c: In function 'main':
    exercises/27/05-read-name.c:16:26: warning: format '%s' expects argument of type 'char *', but argument 3 has type 'char (*)[20]' [-Wformat=]
       16 |     if (sscanf(line, "%19s %d", &name, &age) != 2) {
          |                       ~~~^      ~~~~~
          |                          |      |
          |                          char * char (*)[20]

`&name` is one of the two places where the array does not decay. It
gives the address of the whole array, with the type `char (*)[20]`,
"pointer to an array of 20 `char`". The number is the same as
`&name[0]`, so the program happens to work, but the type is wrong.
Fix the warning: leave the `&` off.

## Sorting with `qsort`

Chapter 23 sorted with selection sort, written for one array type and
one order. The C library has a general sort function, `qsort`, declared
in `<stdlib.h>`. It sorts arrays of any type, in any order, and is much
faster on large arrays. Its declaration is:

```c
void qsort(void *base, size_t count, size_t size,
           int (*compare)(const void *, const void *));
```

The four arguments:

- **`base`**: the array. The type `void *` is "an address of anything".
  `qsort` does not know the element type, so it accepts any pointer,
  and an `int` array decays to an `int *`, which converts to `void *`
  without a cast. The `(void *)` cast for `%p` in Chapter 26 used the
  same type.
- **`count`**: the number of elements.
- **`size`**: the size of one element in bytes, `sizeof(numbers[0])`.
  With the address and the size, `qsort` can find and move every
  element without knowing what it holds.
- **`compare`**: a **function** that `qsort` calls whenever it needs to
  know which of two elements comes first. You write it, and pass its
  name.

The comparison function always has this shape:

```c
int compare_ints(const void *a, const void *b)
```

`qsort` passes it the addresses of two elements, as `const void *`. The
function returns a negative number if the element at `a` should come
first, a positive number if the element at `b` should come first, and 0
if they are equal, like `strcmp` (Chapter 14). This is
`exercises/27/06-qsort.c`:

```c
// Chapter 27 example: sort with qsort from <stdlib.h>. qsort calls a
// comparison function that we write and pass to it by name.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o qsort exercises/27/06-qsort.c
// Run:     ./qsort

#include <stdio.h>
#include <stdlib.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%d ", values[i]);
    }
    printf("\n");
}

// Negative when a comes first, positive when b comes first, 0 when equal.
int compare_ints(const void *a, const void *b) {
    int x = *(const int *) a;
    int y = *(const int *) b;
    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

int compare_ints_descending(const void *a, const void *b) {
    return compare_ints(b, a);
}

int main(void) {
    int numbers[8] = {29, 10, 14, 37, 13, 5, 37, -4};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    print_values(numbers, count);

    qsort(numbers, count, sizeof(numbers[0]), compare_ints);
    print_values(numbers, count);

    qsort(numbers, count, sizeof(numbers[0]), compare_ints_descending);
    print_values(numbers, count);
    return 0;
}
```

Output:

    29 10 14 37 13 5 37 -4 
    -4 5 10 13 14 29 37 37 
    37 37 29 14 13 10 5 -4 

**Inside `compare_ints`.** A `void *` cannot be dereferenced: it has no
element type, so `*a` would not know how many bytes to read. The
function knows the elements are `int`, so it turns the pointer back
into what it is, `(const int *) a`, and dereferences that:
`*(const int *) a` is the `int` at `a`. Then it compares the two values
and returns -1, 1 or 0.

**`compare_ints` without `()`.** In
`qsort(numbers, count, sizeof(numbers[0]), compare_ints)`, the function
is not called; its name is passed, as a **pointer to the function**.
`qsort` calls it through that pointer, as often as it needs. The odd
part of the declaration, `int (*compare)(const void *, const void *)`,
is the type of such a pointer: "pointer to a function that takes two
`const void *` and returns `int`". You only need to write a function
that matches it.

**Descending order** needs only a second comparison function.
`compare_ints_descending` calls `compare_ints` with `a` and `b`
exchanged, so every answer is turned around.

The comparison function must match that type exactly. A function that
takes `const int *` parameters, which seems more natural, is rejected:

    exercises/27/06-qsort.c: In function 'main':
    exercises/27/06-qsort.c:39:47: error: passing argument 4 of 'qsort' from incompatible pointer type [-Wincompatible-pointer-types]
       39 |     qsort(numbers, count, sizeof(numbers[0]), compare_ints);
          |                                               ^~~~~~~~~~~~
          |                                               |
          |                                               int (*)(const int *, const int *)
    In file included from exercises/27/06-qsort.c:7:
    /usr/include/stdlib.h:999:34: note: expected '__compar_fn_t' {aka 'int (*)(const void *, const void *)'} but argument is of type 'int (*)(const int *, const int *)'
      999 |                    __compar_fn_t __compar) __nonnull ((1, 4));
          |                    ~~~~~~~~~~~~~~^~~~~~~~
    exercises/27/06-qsort.c:17:5: note: 'compare_ints' declared here
       17 | int compare_ints(const int *a, const int *b) {
          |     ^~~~~~~~~~~~
    /usr/include/stdlib.h:970:15: note: '__compar_fn_t' declared here
      970 | typedef int (*__compar_fn_t) (const void *, const void *);
          |               ^~~~~~~~~~~~~

The messages point into `/usr/include/stdlib.h`, where glibc declares
`qsort`; `__compar_fn_t` is glibc's name for the function pointer type.
The line that matters is the first note: expected
`int (*)(const void *, const void *)`.

::: warn
A common shortcut is `return x - y;` in the comparison function. It
fails when the subtraction overflows: for `x` = 2000000000 and
`y` = -2000000000 the difference does not fit in an `int`, and the
result can come out negative. Compare with `<` and `>` as
`compare_ints` does. For `double` values, `x - y` is wrong even
without overflow: a difference of 0.5 turned into an `int` is 0.
:::

::: try-this
Write `int compare_last_digit(const void *a, const void *b)` for
`exercises/27/06-qsort.c`, which orders the numbers by their last digit
(`x % 10`), and sort with it. Numbers with the same last digit may end
up in any order: `qsort` does not promise to keep the original order
of equal elements.
:::

## Two-dimensional arrays and pointers

A two-dimensional array is an array of rows (Chapter 23). The rows lie
one after the other in memory, and each row is an array of its own.
So `points[1]` is an `int[4]`, which decays like any array: to a pointer
to its first element, `&points[1][0]`. A function written for a plain
`int` array can therefore work on one row. This is
`exercises/27/07-grid.c`:

```c
// Chapter 27 example: a 2D array is an array of rows. Its name becomes
// a pointer to the first row, and the rows lie one after the other.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grid exercises/27/07-grid.c
// Run:     ./grid

#include <stdio.h>

int row_total(const int *row, size_t cols) {
    int total = 0;
    for (size_t col = 0; col < cols; col++) {
        total += row[col];
    }
    return total;
}

int main(void) {
    int points[3][4] = {
        {5, 3, 8, 2},
        {7, 7, 1, 6},
        {4, 9, 3, 5}
    };
    size_t rows = sizeof(points) / sizeof(points[0]);
    size_t cols = sizeof(points[0]) / sizeof(points[0][0]);

    for (size_t row = 0; row < rows; row++) {
        printf("Row %zu starts at %p, total %d\n",
               row, (void *) points[row], row_total(points[row], cols));
    }
    printf("sizeof(points[0]): %zu\n", sizeof(points[0]));
    return 0;
}
```

A run:

    Row 0 starts at 0x7ffd3cb77d60, total 18
    Row 1 starts at 0x7ffd3cb77d70, total 21
    Row 2 starts at 0x7ffd3cb77d80, total 21
    sizeof(points[0]): 16

The rows start 16 bytes apart (`...60`, `...70`, `...80`): one row is
4 `int` of 4 bytes. `row_total(points[row], cols)` passes one row as an
ordinary `int` array.

The name `points` itself decays too, to a pointer to its first
element, which is a whole row. Its type is `int (*)[4]`, "pointer to
an array of 4 `int`". That is why a function taking the whole table
must state the number of columns, `int points[][4]`: the parameter is
really `int (*points)[4]`, and `points + 1` must know to step over one
row of 4. You will rarely write the `(*)[4]` form yourself, but you
will see it in GCC's messages, as in the `char (*)[20]` warning above.

## Homework

Homework files are in `exercises/27/homework/`. Each starter compiles and
runs as it is. Replace the `TODO` parts with your own code.

::: homework
### Problem 1 — Sum of a range

Open `exercises/27/homework/01-range-sum.c`. Write
`int sum_range(const int *start, const int *end)`, which adds up the
elements from `start` up to, but not including, `end`. Walk with a
pointer, without an index:

    Whole week: 35
    Days 3 to 5: 16
    Empty range: 0

### Problem 2 — Reverse in place

Open `exercises/27/homework/02-reverse.c`. Write
`void reverse(int *values, size_t count)` with two pointers, one from
each end, that swap and move towards each other until they meet:

    1 2 3 4 5 -> 5 4 3 2 1
    10 20 30 40 -> 40 30 20 10
    7 -> 7

### Problem 3 — Sort prices

Open `exercises/27/homework/03-sort-prices.c`. Write
`int compare_doubles(const void *a, const void *b)` and sort the prices
with `qsort`, cheapest first:

    Sorted: 0.45 0.99 1.20 1.25 2.25 3.80 4.00
    Cheapest three: 0.45 0.99 1.20
    Most expensive: 4.00

### Problem 4 — Find and change

Open `exercises/27/homework/04-find.c`. Write
`int *find_first(int *values, size_t count, int target)`, which returns
a pointer to the first matching element, or `NULL`. Use the pointer to
print the index and to set the element to 0:

    64 found at index 2
    100 not found
    [70, 82, 0, 64, 58, 64]

### Challenge — Sort words

Open `exercises/27/homework/05-sort-words.c`. Sort a 2D `char` array of
words with `qsort`, first alphabetically, then by length with ties in
alphabetical order:

    Alphabetical: apple fig kiwi lemon mango pear plum
    By length: fig kiwi pear plum apple lemon mango
:::

Stuck or finished? Open the
[homework solutions page](27-pointers-and-arrays-solutions.html).
