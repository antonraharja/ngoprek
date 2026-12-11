# 23. Working with arrays

Chapter 22 showed how to declare an array, loop over it and pass it to a
function. This chapter is about the jobs programs do with arrays, each
written as a function you can reuse:

1. **Search**: where is a value, if it is there at all?
2. **Count, sum, lowest and highest**: the loop patterns of Chapter 20,
   over an array.
3. **Reverse** the elements in place.
4. **Insert and remove** in an array that is only partly used.
5. **Sort** from low to high.

Then three ways to arrange more data: **two-dimensional arrays** for
tables, **arrays of strings** for lists of names, and **parallel
arrays** for records with several fields. Every example is a complete
program in `exercises/23/`.

## Search: index or -1

A search function answers two questions at once: is the value there,
and where? In Chapter 20 that took two variables, a found flag and a
position. A function returns only one value, so it uses a value that
can never be a position to mean "not found": `-1`. This is
`exercises/23/01-search.c`:

```c
// Chapter 23 example: search an array, returning the index or -1.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o search exercises/23/01-search.c
// Run:     ./search

#include <stdbool.h>
#include <stdio.h>

int find_index(const int values[], size_t count, int target) {
    for (size_t i = 0; i < count; i++) {
        if (values[i] == target) {
            return (int) i;         // first match: stop here
        }
    }
    return -1;                      // no element matched
}

bool contains(const int values[], size_t count, int target) {
    return find_index(values, count, target) != -1;
}

int main(void) {
    int tickets[6] = {104, 233, 87, 410, 233, 56};
    size_t count = sizeof(tickets) / sizeof(tickets[0]);
    int wanted[3] = {233, 999, 56};

    for (size_t i = 0; i < 3; i++) {
        int index = find_index(tickets, count, wanted[i]);
        if (index != -1) {
            printf("%d is at index %d\n", wanted[i], index);
        } else {
            printf("%d is not in the list\n", wanted[i]);
        }
    }

    bool has_87 = contains(tickets, count, 87);
    printf("Contains 87: %d\n", has_87);
    return 0;
}
```

Output:

    233 is at index 1
    999 is not in the list
    56 is at index 5
    Contains 87: 1

- **`return (int) i;`** leaves the function, and with it the loop, at
  the first match (Chapter 21). `233` appears twice; the search stops at
  index 1 and never looks at index 4.
- **`return -1;`** after the loop is only reached when no element
  matched.
- **The return type is `int`**, not `size_t`, because a `size_t` cannot
  hold `-1`. The `(int)` cast (Chapter 12) turns the index into an
  `int`; arrays in this book are far smaller than the largest `int`.
- **The caller** must check for `-1` before using the result as an index.
  `tickets[-1]` is out of bounds.

`contains` answers only "is it there?" and is written with
`find_index`, so the loop exists only once. The list of numbers to look
for, `wanted`, is an array too, and `main` loops over it.

::: try-this
Add a `count_matches` function to `exercises/23/01-search.c` that returns
how many elements equal the target, and print it for 233. Then search for
a number that is the first element: is the result `0` or `-1`?
:::

## Count, sum, lowest and highest

The patterns of Chapter 20 work the same way over an array, and each
fits in a short function. This is `exercises/23/02-statistics.c`:

```c
// Chapter 23 example: count, sum, average, lowest and highest of an array.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o statistics exercises/23/02-statistics.c
// Run:     ./statistics

#include <stdio.h>

size_t count_at_least(const int values[], size_t count, int limit) {
    size_t matches = 0;
    for (size_t i = 0; i < count; i++) {
        if (values[i] >= limit) {
            matches++;
        }
    }
    return matches;
}

int sum(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

// count must be at least 1.
int lowest(const int values[], size_t count) {
    int result = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < result) {
            result = values[i];
        }
    }
    return result;
}

// count must be at least 1.
size_t index_of_highest(const int values[], size_t count) {
    size_t best = 0;
    for (size_t i = 1; i < count; i++) {
        if (values[i] > values[best]) {
            best = i;
        }
    }
    return best;
}

int main(void) {
    int scores[8] = {72, 95, 60, 88, 95, 41, 79, 83};
    size_t count = sizeof(scores) / sizeof(scores[0]);

    int total = sum(scores, count);
    size_t best = index_of_highest(scores, count);

    printf("Scores:      %zu\n", count);
    printf("80 or more:  %zu\n", count_at_least(scores, count, 80));
    printf("Total:       %d\n", total);
    printf("Average:     %.1f\n", (double) total / count);
    printf("Lowest:      %d\n", lowest(scores, count));
    printf("Highest:     %d (index %zu)\n", scores[best], best);
    return 0;
}
```

Output:

    Scores:      8
    80 or more:  4
    Total:       613
    Average:     76.6
    Lowest:      41
    Highest:     95 (index 1)

- **`count_at_least`** and **`sum`** are the count and accumulate
  patterns: a variable set before the loop, updated in it, returned
  after it.
- **`lowest`** starts from the first element, `values[0]`, not from a
  made-up number, for the reason shown in Chapter 20. The loop then
  starts at index 1. The comment above the function says what it
  needs: with `count` equal to 0, `values[0]` does not exist. A function
  cannot check every way it can be misused, but it can say what it
  expects.
- **`index_of_highest`** returns the *position* of the highest value
  instead of the value. From a position the caller can get the value,
  `scores[best]`, and more: in a parallel array (later in this chapter)
  the same index gives the name of the player. With `>`, the first of
  two equal values wins: `95` is at index 1 and 4, and the result is 1.

`main` stores `sum(...)` in `total` and uses it twice, for the total and
the average, instead of calling `sum` twice.

## Reverse in place

To reverse an array without a second array, swap the first element with
the last, the second with the second-to-last, and so on, until the two
meet in the middle. A **swap** needs a temporary variable: after
`a = b;` the old value of `a` is gone, so it has to be saved first. This
is `exercises/23/03-reverse.c`:

```c
// Chapter 23 example: reverse an array in place by swapping pairs.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o reverse exercises/23/03-reverse.c
// Run:     ./reverse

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

void reverse(int values[], size_t count) {
    for (size_t i = 0; i < count / 2; i++) {
        size_t j = count - 1 - i;   // the partner from the other end
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }
}

int main(void) {
    int odd[5] = {1, 2, 3, 4, 5};
    int even[6] = {10, 20, 30, 40, 50, 60};

    reverse(odd, 5);
    print_values(odd, 5);

    reverse(even, 6);
    print_values(even, 6);
    return 0;
}
```

Output:

    5 4 3 2 1
    60 50 40 30 20 10

`j = count - 1 - i` is the partner of `i` from the other end: for 6
elements, 0 pairs with 5, 1 with 4, 2 with 3. The loop runs while
`i < count / 2`, which is 3 rounds for 6 elements and 2 rounds for 5
(integer division). With 5 elements the middle one, `3`, stays where it
is.

::: try-this
Change the condition in `exercises/23/03-reverse.c` to `i < count` and
run it. Both arrays come out in their original order. Why?
:::

## Capacity and count: insert and remove

An array's size is fixed, but the number of values a program has to keep
often changes: a to-do list grows and shrinks. The usual answer in C is
an array that is big enough, plus a second variable that counts how many
elements are **in use**:

- the **capacity** is the size of the array: how many elements fit,
- the **count** is how many of them hold real values, always at the
  start of the array, from index 0 to `count - 1`.

Elements from `count` on are unused, and every loop runs to `count`,
not to the capacity. This is `exercises/23/04-insert-remove.c`:

```c
// Chapter 23 example: a list with a fixed capacity and a count of used
// slots. Inserting shifts elements right, removing shifts them left.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o insert-remove exercises/23/04-insert-remove.c
// Run:     ./insert-remove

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

// Returns the new count. A full list or a position past the end is left
// unchanged, and the old count is returned.
size_t insert_at(int values[], size_t count, size_t capacity, size_t pos, int value) {
    if (count == capacity || pos > count) {
        return count;
    }
    for (size_t i = count; i > pos; i--) {
        values[i] = values[i - 1];
    }
    values[pos] = value;
    return count + 1;
}

// Returns the new count. A position that is not in use changes nothing.
size_t remove_at(int values[], size_t count, size_t pos) {
    if (pos >= count) {
        return count;
    }
    for (size_t i = pos; i + 1 < count; i++) {
        values[i] = values[i + 1];
    }
    return count - 1;
}

int main(void) {
    int list[5] = {0};
    const size_t CAPACITY = sizeof(list) / sizeof(list[0]);
    size_t count = 0;

    count = insert_at(list, count, CAPACITY, count, 30);    // add at the end
    count = insert_at(list, count, CAPACITY, count, 50);
    print_list(list, count);

    count = insert_at(list, count, CAPACITY, 0, 10);        // add at the front
    count = insert_at(list, count, CAPACITY, 2, 40);        // add in the middle
    print_list(list, count);

    count = remove_at(list, count, 1);                      // remove 30
    print_list(list, count);

    count = insert_at(list, count, CAPACITY, count, 60);
    count = insert_at(list, count, CAPACITY, count, 70);
    count = insert_at(list, count, CAPACITY, count, 80);    // full: ignored
    print_list(list, count);
    return 0;
}
```

Output:

    [30, 50] (2 used)
    [10, 30, 40, 50] (4 used)
    [10, 40, 50] (3 used)
    [10, 40, 50, 60, 70] (5 used)

**Inserting** at position `pos` makes room by moving every element from
`pos` on one place to the right. The loop has to start at the end: moving
`values[pos]` first would overwrite `values[pos + 1]` before that value
was moved. Inserting `40` at index 2 into `[10, 30, 50]`:

| Step | Array (count 3, capacity 5) |
|---|---|
| start | `10 30 50 _ _` |
| `values[3] = values[2]` | `10 30 50 50 _` |
| `values[2] = 40` | `10 30 40 50 _` |

The loop runs only once here, for `i = 3`; `i > pos` stops it before
index 2. Inserting at `count` moves nothing and adds at the end.

**Removing** at position `pos` moves every element after it one place to
the left, starting right after `pos`, so each value is copied before it
is overwritten. The last used element is then left behind as an old
copy, but the count goes down by one, so it is no longer in use.

Both functions **return the new count**, and the caller stores it:
`count = insert_at(...)`. A function cannot change the caller's `count`
variable, only its own copy (Chapter 21); Chapter 26 shows another way.
When the list is full, or the position is not valid, `insert_at` returns
the old count and changes nothing. The last insert of `80` is ignored
this way.

`CAPACITY` is a `const` worked out with `sizeof` where the array is
declared, so the functions never need the number 5.

::: warn
Forgetting `count = ` in front of the call compiles without a warning.
The function moves the elements, but `count` keeps its old value: after
an insert the last element is not printed, and after a remove the old
copy at the end still is.
:::

## Sorting

Many jobs are easier on a sorted array: the lowest value is first, the
highest last, and equal values are neighbours. **Selection sort** is a
simple way to sort:

1. Find the smallest element and swap it into position 0.
2. Find the smallest of the rest and swap it into position 1.
3. Go on until only the last element is left; it is then the largest.

This is `exercises/23/05-selection-sort.c`. It prints the array after
each round, so you can follow the steps:

```c
// Chapter 23 example: sort an array from low to high with selection sort.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o selection-sort exercises/23/05-selection-sort.c
// Run:     ./selection-sort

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

void selection_sort(int values[], size_t count) {
    for (size_t i = 0; i + 1 < count; i++) {
        // Find the smallest element from position i to the end.
        size_t smallest = i;
        for (size_t j = i + 1; j < count; j++) {
            if (values[j] < values[smallest]) {
                smallest = j;
            }
        }

        // Swap it into position i.
        int temp = values[i];
        values[i] = values[smallest];
        values[smallest] = temp;

        printf("After round %zu: ", i + 1);
        print_values(values, count);
    }
}

int main(void) {
    int numbers[6] = {29, 10, 14, 37, 13, 5};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    printf("Before:        ");
    print_values(numbers, count);
    selection_sort(numbers, count);
    return 0;
}
```

Output:

    Before:        29 10 14 37 13 5
    After round 1: 5 10 14 37 13 29
    After round 2: 5 10 14 37 13 29
    After round 3: 5 10 13 37 14 29
    After round 4: 5 10 13 14 37 29
    After round 5: 5 10 13 14 29 37

After round `n`, the first `n` elements are the `n` smallest, in order.
In round 2 the smallest of the rest, `10`, is already at index 1, so the
swap exchanges the element with itself and nothing moves.

The inner loop is the lowest-value pattern, starting from position `i`,
and it keeps the *index* of the smallest value, as `index_of_highest`
did. The outer loop runs while `i + 1 < count`, which is the same as
`i < count - 1` but cannot go wrong when `count` is 0: `count - 1` would
wrap around to the largest `size_t` value.

To sort from high to low, change `<` in the comparison to `>`. The
homework sorts with another method, bubble sort.

::: note
Selection sort compares every element with every later one: for 1000
elements that is about half a million comparisons. That is fine for the
small arrays in this book. The C library has a general sort function,
`qsort`, which is much faster on large arrays. Using it needs pointers
to functions, so it comes in Chapter 27.
:::

## Two-dimensional arrays

A table of numbers, such as points per player per round, has rows and
columns. C writes it as an array of arrays:

```c
int points[3][4];
```

That is 3 rows, each an array of 4 `int`. `points[1]` is the second row,
and `points[1][2]` is the third element of that row. The first index is
the row, the second the column, and both start at 0. This is
`exercises/23/06-grid.c`:

```c
// Chapter 23 example: a two-dimensional array, read with nested loops
// and passed to a function with its column count written in.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grid exercises/23/06-grid.c
// Run:     ./grid

#include <stdio.h>

int row_total(int points[][4], size_t row) {
    int total = 0;
    for (size_t col = 0; col < 4; col++) {
        total += points[row][col];
    }
    return total;
}

int main(void) {
    // 3 players (rows), 4 rounds (columns)
    int points[3][4] = {
        {5, 3, 8, 2},
        {7, 7, 1, 6},
        {4, 9, 3, 5}
    };
    size_t rows = sizeof(points) / sizeof(points[0]);
    size_t cols = sizeof(points[0]) / sizeof(points[0][0]);

    printf("%zu rows, %zu columns\n", rows, cols);
    points[1][2] = 4;           // player 2, round 3

    for (size_t row = 0; row < rows; row++) {
        printf("Player %zu:", row + 1);
        for (size_t col = 0; col < cols; col++) {
            printf(" %2d", points[row][col]);
        }
        printf("  total %d\n", row_total(points, row));
    }
    return 0;
}
```

Output:

    3 rows, 4 columns
    Player 1:  5  3  8  2  total 18
    Player 2:  7  7  4  6  total 24
    Player 3:  4  9  3  5  total 21

- **The initialiser** has one inner list per row. `= {0}` sets every
  element of a 2D array to 0, as for a plain array.
- **`sizeof`** gives both sizes: the whole array divided by one row is
  the number of rows, one row divided by one element is the number of
  columns.
- **Nested loops** (Chapter 19) walk through the table: the outer loop
  over the rows, the inner loop over the columns of the current row.
- **The parameter `int points[][4]`** leaves the number of rows open, so
  the caller passes it if the function needs it, but it must state the
  number of columns. To find `points[row][col]`, the function has to
  know how long each row is. A function for this parameter only accepts
  tables with exactly 4 columns.

`row_total` only reads the table, so it would normally be
`const int points[][4]`. In C17 that gives a warning at the call,
because a `const` table and a non-`const` table count as different
types:

    exercises/23/06-grid.c: In function 'main':
    exercises/23/06-grid.c:34:42: warning: invalid use of pointers to arrays with different qualifiers in ISO C before C23 [-Wpedantic]
       34 |         printf("  total %d\n", row_total(points, row));
          |                                          ^~~~~~

C23, the next version of the standard, allows it. Under C17 this book
leaves `const` off two-dimensional parameters.

::: try-this
Add a function `int round_total(int points[][4], size_t rows, size_t col)`
to `exercises/23/06-grid.c` that adds up one column, and print the total
of each round under the table. Which loop is outside now?
:::

## Arrays of strings

A string is a `char` array, so a list of strings is a two-dimensional
`char` array: one row per string, and each row long enough for the
longest string plus its `'\0'`.

```c
char names[3][20];
```

holds 3 names of up to 19 characters. `names[i]` is one row, a
`char[20]`, and works everywhere a string works: with `%s`, `strlen`,
`strcmp` and `fgets`. This is `exercises/23/07-names.c`:

```c
// Chapter 23 example: arrays of strings. Each row of a 2D char array
// holds one string.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o names exercises/23/07-names.c
// Run:     ./names

#include <stdio.h>
#include <string.h>

void print_menu(const char items[][9], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%zu. %s\n", i + 1, items[i]);
    }
}

int main(void) {
    const char moves[3][9] = {"rock", "paper", "scissors"};
    char names[3][20] = {""};
    size_t count = sizeof(names) / sizeof(names[0]);
    size_t longest = 0;

    print_menu(moves, 3);

    for (size_t i = 0; i < count; i++) {
        printf("Name %zu: ", i + 1);
        fgets(names[i], sizeof(names[i]), stdin);
        names[i][strcspn(names[i], "\n")] = '\0';
    }

    for (size_t i = 1; i < count; i++) {
        if (strlen(names[i]) > strlen(names[longest])) {
            longest = i;
        }
    }

    printf("Longest name: %s (%zu letters)\n", names[longest], strlen(names[longest]));
    printf("Its first letter: %c\n", names[longest][0]);
    return 0;
}
```

A run:

    1. rock
    2. paper
    3. scissors
    Name 1: Keiko
    Name 2: Anastasia
    Name 3: Budi
    Longest name: Anastasia (9 letters)
    Its first letter: A

- **`moves`** is the list that the Rock-Paper-Scissors project could not
  have yet. `"scissors"` has 8 letters, so each row needs 9 `char`s.
  With a move stored as a number 0, 1 or 2, `moves[move]` is its name,
  and no `switch` is needed to print it.
- **`print_menu`** takes `const char items[][9]`: the number of columns
  is part of the type, as for `int` tables. `moves` is declared `const`
  itself, so the `const` parameter gives no warning.
- **`= {""}`** sets the first name to the empty string, and the rest of
  the array to `'\0'` like any partial initialiser. Every row starts
  as an empty string.
- **`fgets(names[i], sizeof(names[i]), stdin)`** reads into one row. In
  `main`, `sizeof(names[i])` is 20, the size of one row.
- **`names[longest][0]`** is the first character of one name: first the
  row, then the position in it.

## Parallel arrays

To keep a name *and* a score for each player, use two arrays of the
same length, where index `i` in one belongs to index `i` in the other.
These are **parallel arrays**. This is `exercises/23/08-parallel.c`:

```c
// Chapter 23 example: parallel arrays. Index i in names and index i in
// scores belong to the same player.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parallel exercises/23/08-parallel.c
// Run:     ./parallel

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char names[4][20] = {"Ana", "Budi", "Keiko", "Mei"};
    int scores[4] = {82, 67, 91, 74};
    size_t count = sizeof(scores) / sizeof(scores[0]);
    char line[50] = "";

    size_t best = 0;
    for (size_t i = 0; i < count; i++) {
        printf("%-6s %3d\n", names[i], scores[i]);
        if (scores[i] > scores[best]) {
            best = i;
        }
    }
    printf("Best: %s with %d\n", names[best], scores[best]);

    printf("Look up a player: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    bool found = false;
    for (size_t i = 0; i < count; i++) {
        if (strcmp(names[i], line) == 0) {
            printf("%s has %d points\n", names[i], scores[i]);
            found = true;
            break;
        }
    }
    if (!found) {
        printf("No player called %s\n", line);
    }
    return 0;
}
```

Two runs:

    Ana     82
    Budi    67
    Keiko   91
    Mei     74
    Best: Keiko with 91
    Look up a player: Keiko
    Keiko has 91 points

    Ana     82
    Budi    67
    Keiko   91
    Mei     74
    Best: Keiko with 91
    Look up a player: keiko
    No player called keiko

`%-6s` prints the name left-aligned in 6 places (Chapter 9), so the
scores line up. `best` is an index, not a score, so it leads to the
name and the score together. The lookup is the search pattern with a
found flag; `strcmp` compares exactly, so `keiko` does not match
`Keiko`.

Parallel arrays have one weak point: nothing ties the two arrays
together except your care. Sorting the scores without moving the names
the same way mixes up who has which score. The homework challenge sorts
both together. Chapter 31 introduces **structs**, which keep a name and
a score in one value, so a single array of them is enough.

## Homework

Homework files are in `exercises/23/homework/`. Each starter compiles and
runs as it is. Replace the `TODO` parts with your own code.

::: homework
### Problem 1 — Last match

Open `exercises/23/homework/01-last-index.c`. Write
`int last_index(const int values[], size_t count, int target)`, which
returns the index of the **last** element equal to `target`, or `-1`.
Search from the end and stop at the first match. For the array in the
file:

    Last 7 at index 6
    Last 2 at index 5
    No 5

### Problem 2 — Remove every match

Open `exercises/23/homework/02-remove-all.c`. Write
`size_t remove_all(int values[], size_t count, int unwanted)`, which
removes every element equal to `unwanted`, keeps the rest in order and
returns the new count. Use one pass and two indexes. Removing `0`:

    [3, 0, 5, 0, 0, 8, 1, 0] (8 used)
    [3, 5, 8, 1] (4 used)

### Problem 3 — Bubble sort

Open `exercises/23/homework/03-bubble-sort.c`. Write
`void bubble_sort(int values[], size_t count)`. One pass compares every
pair of neighbours and swaps the pair if it is in the wrong order.
Repeat passes until a pass makes no swap, and print the array after
each pass. The output starts:

    Before: 29 10 14 37 13 5
    Pass 1: 10 14 29 13 5 37
    Pass 2: 10 14 13 5 29 37

### Problem 4 — Sales table

Open `exercises/23/homework/04-sales-table.c`. A 2D array holds the sales
of 3 shops in 4 quarters. Print each shop's row with its total, then a
line with the total of each quarter and the grand total:

    Shop 1:   12   15    9   20   56
    Shop 2:    8   11   14   10   43
    Shop 3:   17    6   13   18   54
    Total:    37   32   36   48  153

### Challenge — Ranking

Open `exercises/23/homework/05-ranking.c`. Read lines such as `Keiko 91`
until a blank line or the end of input, into parallel arrays for up to 5
players. Skip a line without a name and a score with `Skipped.`, and
stop with `List is full.` when there is no room. Then sort both arrays
together, highest score first, and print the ranking:

    1. Keiko 91
    2. Ana 82
    3. Mei 74

With no players, print `No players.`.
:::

Stuck or finished? Open the
[homework solutions page](23-working-with-arrays-solutions.html).
