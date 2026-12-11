# 27. Pointers and arrays — Homework solutions

The `.c` solution files are in `exercises/27/homework/solutions/`.

## Problem 1 — Sum of a range

**Problem.** Add up the elements between two pointers.

**How to think about it.** `start` points to the first element to add,
`end` one past the last, as `end` did in `exercises/27/04-walk.c`. The
loop moves `p` from `start` while `p < end`, and adds `*p`. When `start`
and `end` are the same, the condition is false at once, and the sum is
0: an empty range.

The calls in `main` are pointer arithmetic on `week`:

- The whole week runs from `week` to `week + count`.
- Days 3 to 5 are `week[2]`, `week[3]` and `week[4]`, so the range is
  `week + 2` to `week + 5`. The end is one past day 5.

**Worked solution.**

```c
// Homework 27, problem 1 -- solution.
//
// end points one past the last element to add, so the loop runs while
// p < end. When start equals end, the loop does not run and the sum is
// 0. Days 3 to 5 are week[2] to week[4], so the range ends at week + 5.

#include <stdio.h>

int sum_range(const int *start, const int *end) {
    int total = 0;
    for (const int *p = start; p < end; p++) {
        total += *p;
    }
    return total;
}

int main(void) {
    int week[7] = {3, 5, 2, 8, 6, 4, 7};
    size_t count = sizeof(week) / sizeof(week[0]);

    printf("Whole week: %d\n", sum_range(week, week + count));
    printf("Days 3 to 5: %d\n", sum_range(week + 2, week + 5));
    printf("Empty range: %d\n", sum_range(week + 3, week + 3));
    return 0;
}
```

Output:

    Whole week: 35
    Days 3 to 5: 16
    Empty range: 0

Two pointers make a convenient way to describe a part of an array: the
number of elements is `end - start`, and an empty part needs no special
case.

**Common mistakes.**

- `p <= end`. The loop then also adds `*end`, one past the range; for
  the whole week that is past the end of the array.
- Ending days 3 to 5 at `week + 4`. Then day 5 is left out, and the sum
  is 10.
- Adding `p` instead of `*p`. GCC stops with an error: an address
  cannot be added to an `int` total.

## Problem 2 — Reverse in place

**Problem.** Reverse an array with two pointers.

**How to think about it.**

1. `left` starts at the first element, `values`.
2. `right` starts at the last, `values + count - 1`.
3. While `left < right`, swap `*left` and `*right`, then move `left` one
   on and `right` one back.

For 5 elements the pointers meet on the middle element, which stays
where it is. For 4 elements they cross after two swaps, and
`left < right` becomes false. Both cases end the same loop.

An empty array needs a guard: with `count` 0, `values + count - 1`
would point before the array, which is not allowed even without
dereferencing it.

**Worked solution.**

```c
// Homework 27, problem 2 -- solution.
//
// left and right point into the same array, so they can be compared.
// While left < right there is a pair to swap. For an odd count they
// meet on the middle element, which stays where it is. An empty array
// returns first: values + count - 1 would point before the array.

#include <stdio.h>

void print_values(const int *values, size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", values[i]);
    }
}

void reverse(int *values, size_t count) {
    if (count == 0) {
        return;
    }
    int *left = values;
    int *right = values + count - 1;
    while (left < right) {
        int temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }
}

void show(int *values, size_t count) {
    print_values(values, count);
    printf(" -> ");
    reverse(values, count);
    print_values(values, count);
    printf("\n");
}

int main(void) {
    int odd[5] = {1, 2, 3, 4, 5};
    int even[4] = {10, 20, 30, 40};
    int one[1] = {7};

    show(odd, sizeof(odd) / sizeof(odd[0]));
    show(even, sizeof(even) / sizeof(even[0]));
    show(one, sizeof(one) / sizeof(one[0]));
    return 0;
}
```

Output:

    1 2 3 4 5 -> 5 4 3 2 1
    10 20 30 40 -> 40 30 20 10
    7 -> 7

**Common mistakes.**

- `while (left != right)`. For an odd count the pointers meet and the
  loop stops. For an even count they pass each other without ever being
  equal, and the loop runs on outside the array. Here the program
  crashed with `Segmentation fault`.
- `int *right = values + count;`. That is one past the end; the first
  swap writes outside the array.
- Swapping the pointers instead of the values: `int *temp = left;
  left = right; right = temp;`. The pointers change places, the array
  does not.

## Problem 3 — Sort prices

**Problem.** Sort an array of `double` with `qsort`.

**How to think about it.** The comparison function is `compare_ints`
from `exercises/27/06-qsort.c` with `double` in place of `int`:

1. Turn each `const void *` back into what it points to,
   `(const double *)`, and take the value with `*`.
2. Return -1, 1 or 0 with `<` and `>`.

The call passes the array, its count, the size of one element,
`sizeof(prices[0])`, which is 8, and the function's name. After the
sort, the cheapest prices are at the start and the most expensive at
`prices[count - 1]`.

**Worked solution.**

```c
// Homework 27, problem 3 -- solution.
//
// The comparison function receives two const void pointers. It turns
// them back into pointers to double and compares the doubles with < and
// >. It does not return x - y: that is a double, and turned into an int
// a difference such as 0.04 becomes 0, which says "equal".

#include <stdio.h>
#include <stdlib.h>

int compare_doubles(const void *a, const void *b) {
    double x = *(const double *) a;
    double y = *(const double *) b;
    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

int main(void) {
    double prices[7] = {2.25, 0.99, 4.00, 1.20, 0.45, 3.80, 1.25};
    size_t count = sizeof(prices) / sizeof(prices[0]);

    qsort(prices, count, sizeof(prices[0]), compare_doubles);

    printf("Sorted:");
    for (size_t i = 0; i < count; i++) {
        printf(" %.2f", prices[i]);
    }
    printf("\n");

    printf("Cheapest three: %.2f %.2f %.2f\n", prices[0], prices[1], prices[2]);
    printf("Most expensive: %.2f\n", prices[count - 1]);
    return 0;
}
```

Output:

    Sorted: 0.45 0.99 1.20 1.25 2.25 3.80 4.00
    Cheapest three: 0.45 0.99 1.20
    Most expensive: 4.00

**Common mistakes.**

- `return x - y;`. It compiles without a warning, because a `double`
  return value is quietly turned into an `int`. Every difference smaller
  than 1 becomes 0, "equal", and the result here was
  `Sorted: 0.99 1.20 0.45 1.25 2.25 4.00 3.80`.
- Casting to the wrong type: `int x = *(const int *) a;`. That reads 4
  of the 8 bytes of each `double` as an `int`, and the order comes out
  wrong without any message: `Sorted: 0.45 2.25 4.00 1.25 1.20 3.80 0.99`.
- Passing `sizeof(int)` or `4` as the element size. `qsort` then moves
  4-byte pieces, halves of `double`s, and mixes their bytes up. Here the
  first line came out as `Sorted: 2.25 0.99 0.00 1.20 0.45 3.80 1.25`,
  with a price that was never in the list.

## Problem 4 — Find and change

**Problem.** Return a pointer to the first matching element, or `NULL`.

**How to think about it.** This is the search of Chapter 23, but the
result is a pointer instead of an index, and `NULL` takes the place of
`-1`.

1. Walk with `p` from `values` to `values + count`.
2. At the first `*p == target`, return `p`. It points into the caller's
   array, which still exists after the function returns.
3. After the loop, nothing was found: return `NULL`.

The caller checks for `NULL` before using the pointer. With the
pointer, it can change the element directly, `*found = 0`, and get the
index as the distance from the start, `found - scores`, printed with
`%td`. The parameter is `int *`, not `const int *`, because the
returned pointer is used to change the element.

**Worked solution.**

```c
// Homework 27, problem 4 -- solution.
//
// find_first returns a pointer into the caller's array, which lives on
// after the function returns. NULL means "no such element", so the
// caller checks for it before using *. The index is the distance from
// the start of the array: found - scores.

#include <stdio.h>

void print_list(const int *values, size_t count) {
    printf("[");
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("]\n");
}

int *find_first(int *values, size_t count, int target) {
    for (int *p = values; p < values + count; p++) {
        if (*p == target) {
            return p;
        }
    }
    return NULL;
}

int main(void) {
    int scores[6] = {70, 82, 64, 64, 58, 64};
    size_t count = sizeof(scores) / sizeof(scores[0]);

    int *found = find_first(scores, count, 64);
    if (found != NULL) {
        printf("64 found at index %td\n", found - scores);
        *found = 0;
    }

    found = find_first(scores, count, 100);
    if (found == NULL) {
        puts("100 not found");
    }

    print_list(scores, count);
    return 0;
}
```

Output:

    64 found at index 2
    100 not found
    [70, 82, 0, 64, 58, 64]

**Common mistakes.**

- Using the result without the `NULL` check: `*found = 0;` after the
  search for 100 writes through `NULL`, and the program stops with
  `Segmentation fault`.
- Printing `found - scores` with `%d`. GCC warns
  `format '%d' expects argument of type 'int', but argument 2 has type 'long int'`:
  on Ubuntu, `ptrdiff_t` is a `long`. Use `%td`.
- Returning `values + count` for "not found". That is a valid pointer
  to compare with, but the caller must then know `count` to test it.
  `NULL` needs no extra knowledge.

## Challenge — Sort words

**Problem.** Sort the rows of a 2D `char` array with `qsort`, by two
different orders.

**How to think about it.** `qsort` sees `words` as an array of 7
elements, each a row of 12 `char`. So:

- the element size is `sizeof(words[0])`, which is 12;
- each `const void *` the comparison function receives is the address
  of the first `char` of a row, which is a string.

A `void *` converts to any other pointer type without a cast, so
`const char *word_a = a;` gives a pointer the string functions accept.

1. **Alphabetical:** `strcmp` already returns negative, 0 or positive,
   exactly what `qsort` wants. Return its result.
2. **By length:** compare `strlen` of both words with `<` and `>`. Only
   when the lengths are equal, fall back on `strcmp`, which keeps words
   of the same length in alphabetical order.

**Worked solution.**

```c
// Homework 27, challenge -- solution.
//
// Each element qsort moves is a row of 12 chars. The pointer the
// comparison function receives points to the first char of a row, so
// it can be used as a string: const char *word_a = a. strcmp already
// returns negative, 0 or positive, so compare_alphabetical returns it.
// compare_by_length compares the lengths and falls back on strcmp.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_words(const char label[], char words[][12], size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %s", words[i]);
    }
    printf("\n");
}

int compare_alphabetical(const void *a, const void *b) {
    const char *word_a = a;
    const char *word_b = b;
    return strcmp(word_a, word_b);
}

int compare_by_length(const void *a, const void *b) {
    const char *word_a = a;
    const char *word_b = b;
    size_t length_a = strlen(word_a);
    size_t length_b = strlen(word_b);
    if (length_a < length_b) {
        return -1;
    }
    if (length_a > length_b) {
        return 1;
    }
    return strcmp(word_a, word_b);
}

int main(void) {
    char words[7][12] = {"plum", "apple", "fig", "mango", "kiwi", "lemon", "pear"};
    size_t count = sizeof(words) / sizeof(words[0]);

    qsort(words, count, sizeof(words[0]), compare_alphabetical);
    print_words("Alphabetical", words, count);

    qsort(words, count, sizeof(words[0]), compare_by_length);
    print_words("By length", words, count);
    return 0;
}
```

Output:

    Alphabetical: apple fig kiwi lemon mango pear plum
    By length: fig kiwi pear plum apple lemon mango

**Common mistakes.**

- Passing `sizeof(words)`, 84, as the element size. `qsort` then
  believes each element is 84 bytes long and moves memory far past the
  array. Here glibc noticed and stopped the program with
  `*** stack smashing detected ***: terminated`.
- Declaring the parameters as `const char *a, const char *b`. GCC stops
  with `passing argument 4 of 'qsort' from incompatible pointer type`,
  as for `compare_ints` in the chapter. The parameters must be
  `const void *`; the conversion happens inside the function.
- Sorting by length without the `strcmp` fallback. `qsort` does not
  keep the order of equal elements, so `kiwi`, `pear` and `plum` may
  come out in any order.

## Done?

You now know what an array name really is, how indexing and pointer
arithmetic relate, why functions see the caller's array, and how to
walk an array with a pointer. With `qsort` you can sort any array by
any order. The next chapter, **Strings and pointers**, applies the same
ideas to strings: string literals, `char *`, walking a string with a
pointer, and the search functions `strchr` and `strstr`.
