# 23. Working with arrays — Homework solutions

The `.c` solution files are in `exercises/23/homework/solutions/`.

## Problem 1 — Last match

**Problem.** Return the index of the last element equal to a target, or
`-1`.

**How to think about it.** This is `find_index` from
`exercises/23/01-search.c`, running the other way. Searching from the
end, the first match met is the last one in the array, and the function
can return at once.

Counting down needs care with a `size_t`, which cannot go below 0. The
shape from Chapter 18 avoids the problem: `i` runs from `count` down to
1, and the element looked at is `values[i - 1]`, which goes from the
last index down to 0.

**Worked solution.**

```c
// Homework 23, problem 1 -- solution.
//
// The loop counts down with a size_t from count to 1 and reads i - 1,
// so it never needs i >= 0, which is always true for a size_t. The
// first match met from the end is the last one in the array.

#include <stdio.h>

int last_index(const int values[], size_t count, int target) {
    for (size_t i = count; i > 0; i--) {
        if (values[i - 1] == target) {
            return (int) (i - 1);
        }
    }
    return -1;
}

int main(void) {
    int readings[8] = {4, 7, 2, 7, 9, 2, 7, 1};
    size_t count = sizeof(readings) / sizeof(readings[0]);
    int targets[3] = {7, 2, 5};

    for (size_t i = 0; i < 3; i++) {
        int index = last_index(readings, count, targets[i]);
        if (index != -1) {
            printf("Last %d at index %d\n", targets[i], index);
        } else {
            printf("No %d\n", targets[i]);
        }
    }
    return 0;
}
```

    Last 7 at index 6
    Last 2 at index 5
    No 5

Searching forward also works: go through the whole array and remember
the index of every match, so the last one remembered wins. It always
looks at every element, though, while the backward search stops at the
first match it meets.

**Common mistakes.**

- `for (size_t i = count - 1; i >= 0; i--)`. GCC warns that the
  comparison is always true, and when `i` passes 0 it wraps around to a
  huge value and the loop reads far outside the array.
- Returning `i` instead of `i - 1`. Every index comes out one too high:
  `Last 7 at index 7`.
- Starting at `i = count` and reading `values[i]`. The first round reads
  one element past the end.

## Problem 2 — Remove every match

**Problem.** Remove every element equal to a value in one pass, keeping
the order, and return the new count.

**How to think about it.** Use the two indexes of the build-text pattern
from Chapter 20. `i` reads every element. `kept` counts the elements
kept so far and is also the index where the next one goes. An element
that stays is copied to `values[kept]`; an unwanted one is skipped.

`kept` is never larger than `i`, so a write never lands on an element
that has not been read yet. When nothing has been removed, `kept` equals
`i` and each element is copied onto itself.

**Worked solution.**

```c
// Homework 23, problem 2 -- solution.
//
// i reads every element; kept is the number of elements kept so far and
// also the index where the next one goes. kept never passes i, so a
// kept element is never written over before it has been read.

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

size_t remove_all(int values[], size_t count, int unwanted) {
    size_t kept = 0;
    for (size_t i = 0; i < count; i++) {
        if (values[i] != unwanted) {
            values[kept] = values[i];
            kept++;
        }
    }
    return kept;
}

int main(void) {
    int list[10] = {3, 0, 5, 0, 0, 8, 1, 0};
    size_t count = 8;

    print_list(list, count);
    count = remove_all(list, count, 0);
    print_list(list, count);
    return 0;
}
```

    [3, 0, 5, 0, 0, 8, 1, 0] (8 used)
    [3, 5, 8, 1] (4 used)

The elements after index 3 still hold old values, but with a count of 4
they are no longer in use.

**Common mistakes.**

- Calling `remove_at` from the chapter for each match inside a loop with
  `i++`. After a removal, the next element moves into position `i` and
  the loop steps over it. Two zeros in a row leave one behind:
  `[3, 5, 0, 8, 1] (5 used)`. One pass with two indexes avoids this, and
  moves each element only once.
- Forgetting `count = ` in `main`. The elements are moved, but the list
  is still printed with 8 elements.
- Returning `count` instead of `kept`.

## Problem 3 — Bubble sort

**Problem.** Sort by swapping neighbours, pass after pass, until a pass
makes no swap.

**How to think about it.** One pass is a loop over the pairs
`values[i]` and `values[i + 1]`. The last pair starts at `count - 2`, so
the loop runs while `i + 1 < count`. Each pass carries the largest
remaining value to the end, like a bubble rising.

How many passes? Not known in advance. A `bool swapped` records whether
the current pass changed anything; when it did not, the array is in
order. The outer loop is a `while (swapped)`, with `swapped` set to
`true` before it so that the first pass runs.

**Worked solution.**

```c
// Homework 23, problem 3 -- solution.
//
// Each pass compares values[i] with values[i + 1] for every i up to the
// second-to-last element. swapped records whether the pass changed
// anything; a pass without a swap means the array is sorted.

#include <stdbool.h>
#include <stdio.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", values[i]);
    }
    printf("\n");
}

void bubble_sort(int values[], size_t count) {
    int pass = 0;
    bool swapped = true;

    while (swapped) {
        swapped = false;
        for (size_t i = 0; i + 1 < count; i++) {
            if (values[i] > values[i + 1]) {
                int temp = values[i];
                values[i] = values[i + 1];
                values[i + 1] = temp;
                swapped = true;
            }
        }
        pass++;
        printf("Pass %d: ", pass);
        print_values(values, count);
    }
}

int main(void) {
    int numbers[6] = {29, 10, 14, 37, 13, 5};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    printf("Before: ");
    print_values(numbers, count);
    bubble_sort(numbers, count);
    return 0;
}
```

    Before: 29 10 14 37 13 5
    Pass 1: 10 14 29 13 5 37
    Pass 2: 10 14 13 5 29 37
    Pass 3: 10 13 5 14 29 37
    Pass 4: 10 5 13 14 29 37
    Pass 5: 5 10 13 14 29 37
    Pass 6: 5 10 13 14 29 37

Pass 5 already gives the sorted order, but the function cannot know
that until a pass finds nothing to swap. That is pass 6. A `do ... while`
loop (Chapter 18) fits too: run a pass, repeat while it swapped.

**Common mistakes.**

- Running the inner loop while `i < count`. The last round compares
  `values[count - 1]` with `values[count]`, one past the end.
- Not setting `swapped = false` at the start of each pass. Once it is
  `true` it stays `true`, and the loop never ends. Stop the program with
  Ctrl+C.
- Starting with `bool swapped = false;` and a `while (swapped)` loop.
  The loop never runs, and nothing is sorted.

## Problem 4 — Sales table

**Problem.** Print a 2D table with row totals, column totals and a grand
total.

**How to think about it.** The row totals come with the printing: inside
the row loop, add each element of the row to `row_total`, then print it
at the end of the line. A column total needs the elements of one column
from every row, so for the last line the loops are nested the other way
round: the columns outside, the rows inside. The grand total is the sum
of the row totals.

**Worked solution.**

```c
// Homework 23, problem 4 -- solution.
//
// Row totals are summed inside the row loop. Column totals need a loop
// over the columns on the outside and the rows on the inside: the same
// two loops, nested the other way round.

#include <stdio.h>

int main(void) {
    int sales[3][4] = {
        {12, 15, 9, 20},
        {8, 11, 14, 10},
        {17, 6, 13, 18}
    };
    size_t rows = sizeof(sales) / sizeof(sales[0]);
    size_t cols = sizeof(sales[0]) / sizeof(sales[0][0]);
    int grand_total = 0;

    for (size_t row = 0; row < rows; row++) {
        int row_total = 0;
        printf("Shop %zu:", row + 1);
        for (size_t col = 0; col < cols; col++) {
            printf("%5d", sales[row][col]);
            row_total += sales[row][col];
        }
        printf("%5d\n", row_total);
        grand_total += row_total;
    }

    printf("Total: ");
    for (size_t col = 0; col < cols; col++) {
        int col_total = 0;
        for (size_t row = 0; row < rows; row++) {
            col_total += sales[row][col];
        }
        printf("%5d", col_total);
    }
    printf("%5d\n", grand_total);
    return 0;
}
```

    Shop 1:   12   15    9   20   56
    Shop 2:    8   11   14   10   43
    Shop 3:   17    6   13   18   54
    Total:    37   32   36   48  153

`row_total` and `col_total` are declared inside their outer loops, so
each row and each column starts again from 0.

**Common mistakes.**

- Declaring `row_total` once before the loops. It keeps growing: the
  totals come out as 56, 99 and 153.
- Swapping the indexes: `sales[col][row]`. With 3 rows and 4 columns
  that reads `sales[3][...]`, outside the array.
- Writing `%5d` for the label too. The labels are text; only the
  numbers use the width.

## Challenge — Ranking

**Problem.** Read names and scores into parallel arrays, sort both by
score, highest first, and print the ranking.

**How to think about it.** Three parts.

1. **Read.** The sentinel loop of Chapter 20 with a count. Before each
   read, check whether the arrays are full. One `sscanf` reads both
   values straight into the next free elements:
   `sscanf(line, "%19s %d", names[count], &scores[count])`. `names[count]`
   is a `char` array and takes no `&`, as in Chapter 15; `scores[count]`
   is an `int` element and takes one, like any `int` variable. `%19s`
   leaves room for the `'\0'` in a row of 20. Only when `sscanf` returns
   2 does `count` go up; a bad line leaves the count alone, and the next
   line overwrites what was half-read.
2. **Sort.** Selection sort from `exercises/23/05-selection-sort.c`, with
   `>` to put the highest first. Whenever two scores swap, the two names
   at the same indexes swap too. Names are arrays, so they cannot be
   swapped with `=`; `swap_names` copies through a temporary array with
   `snprintf`.
3. **Print.** The place is `i + 1`.

**Worked solution.**

```c
// Homework 23, challenge -- solution.
//
// names[i] and scores[i] belong together, so the sort swaps both at the
// same index. Names are swapped through a temporary char array with
// snprintf, because arrays cannot be assigned with =. The swap is
// skipped when best == i: snprintf must not copy a string onto itself.

#include <stdbool.h>
#include <stdio.h>

// a and b are rows of a char [][20] array, so both hold 20 chars, like temp.
void swap_names(char a[], char b[]) {
    char temp[20] = "";
    snprintf(temp, sizeof(temp), "%s", a);
    snprintf(a, sizeof(temp), "%s", b);
    snprintf(b, sizeof(temp), "%s", temp);
}

int main(void) {
    char names[5][20] = {""};
    int scores[5] = {0};
    const size_t CAPACITY = sizeof(scores) / sizeof(scores[0]);
    size_t count = 0;
    char line[50] = "";

    while (true) {
        if (count == CAPACITY) {
            puts("List is full.");
            break;
        }
        printf("Name and score: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (line[0] == '\n') {
            break;
        }
        if (sscanf(line, "%19s %d", names[count], &scores[count]) != 2) {
            puts("Skipped.");
            continue;
        }
        count++;
    }

    if (count == 0) {
        puts("No players.");
        return 0;
    }

    // Selection sort, highest first, on both arrays.
    for (size_t i = 0; i + 1 < count; i++) {
        size_t best = i;
        for (size_t j = i + 1; j < count; j++) {
            if (scores[j] > scores[best]) {
                best = j;
            }
        }

        if (best != i) {
            int temp_score = scores[i];
            scores[i] = scores[best];
            scores[best] = temp_score;

            swap_names(names[i], names[best]);
        }
    }

    for (size_t i = 0; i < count; i++) {
        printf("%zu. %s %d\n", i + 1, names[i], scores[i]);
    }
    return 0;
}
```

    Name and score: Ana 82
    Name and score: Mei 74
    Name and score: Budi
    Skipped.
    Name and score: Keiko 91
    Name and score: 
    1. Keiko 91
    2. Ana 82
    3. Mei 74

`swap_names` is a separate function for one more reason. Copying
`names[best]` to `names[i]` with `snprintf` directly in `main` makes GCC
warn with `-Wrestrict` that the source and the destination are in the
same array, `names`: GCC does not keep track of the rows. Copying a
string onto itself is not allowed, so the warning asks a fair question.
In the function, the two rows are separate parameters, and the
`best != i` check makes sure they are never the same row.

Players with equal scores keep no particular order: selection sort may
swap them past each other.

**Common mistakes.**

- Sorting only `scores`. The scores come out in order, but the names
  stay where they were: `1. Ana 91`.
- Checking for a full list after reading. The sixth line is then read
  into `names[5]`, which does not exist.
- `%s` without a width. A name longer than 19 characters writes past the
  end of its row, into the next name.
- Increasing `count` even when `sscanf` does not return 2. The line
  `Budi` then stays in the list, with a score of 0.

## Done?

You can now search, count, sort, reverse, insert into and remove from
arrays, keep tables in two-dimensional arrays, and keep lists of names.
The next chapter, **Scope and lifetime**, looks at where a variable can
be used and how long it exists, which explains why a variable declared
inside a loop or a function disappears after it.
