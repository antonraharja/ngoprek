# 26. Pointers — Homework solutions

The `.c` solution files are in `exercises/26/homework/solutions/`.

## Problem 1 — Double it

**Problem.** Write two functions that change a variable of the caller.

**How to think about it.** A function can only change the caller's
variable if it knows where that variable is. So both functions take a
pointer, `int *`, and the calls pass `&coins` and `&total`. Inside, the
variable is `*value` or `*total`, and the usual operators work on it:
`*value *= 2` doubles it, `*total += amount` adds to it.

**Worked solution.**

```c
// Homework 26, problem 1 -- solution.
//
// Each function receives the address of the caller's variable and
// changes the variable through *. The call passes &coins, not coins.

#include <stdio.h>

void double_it(int *value) {
    *value *= 2;
}

void add_to(int *total, int amount) {
    *total += amount;
}

int main(void) {
    int coins = 7;
    int total = 0;

    printf("coins: %d\n", coins);
    double_it(&coins);
    printf("coins after double_it: %d\n", coins);
    double_it(&coins);
    printf("coins after double_it: %d\n", coins);

    add_to(&total, 5);
    add_to(&total, 12);
    add_to(&total, 8);
    printf("total: %d\n", total);
    return 0;
}
```

Output:

    coins: 7
    coins after double_it: 14
    coins after double_it: 28
    total: 25

**Common mistakes.**

- Writing `value *= 2;` without the `*`. That multiplies the address,
  and GCC stops with `invalid operands to binary *`: an address cannot
  be multiplied.
- Calling `double_it(coins)`. GCC stops with
  `makes pointer from integer without a cast` and suggests the `&`.
- Writing `int double_it(int value)` and returning the result. That
  works too, but the task is to change the variable through a pointer.

## Problem 2 — Sort three

**Problem.** Put three of the caller's variables in order.

**How to think about it.** Three values can be sorted with three
compare-and-swap steps, like one small bubble sort (Chapter 23):

1. If `*a > *b`, swap them. Now `*b` is the larger of the first two.
2. If `*b > *c`, swap them. Now `*c` is the largest of all three.
3. If `*a > *b`, swap them again. The first two are now in order.

`a`, `b` and `c` already hold addresses, so they are passed to `swap`
as they are: `swap(a, b)`, not `swap(&a, &b)`.

**Worked solution.**

```c
// Homework 26, problem 2 -- solution.
//
// Three compare-and-swap steps sort three values: after the first two,
// the largest is in *c; the third puts the smaller two in order. a, b
// and c are already pointers, so they are passed to swap without &.

#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sort_three(int *a, int *b, int *c) {
    if (*a > *b) {
        swap(a, b);
    }
    if (*b > *c) {
        swap(b, c);
    }
    if (*a > *b) {
        swap(a, b);
    }
}

void show(int x, int y, int z) {
    printf("%d %d %d -> ", x, y, z);
    sort_three(&x, &y, &z);
    printf("%d %d %d\n", x, y, z);
}

int main(void) {
    show(3, 1, 2);
    show(9, 8, 7);
    show(5, 5, 1);
    return 0;
}
```

Output:

    3 1 2 -> 1 2 3
    9 8 7 -> 7 8 9
    5 5 1 -> 1 5 5

`show`'s parameters `x`, `y` and `z` are its own variables, so
`sort_three(&x, &y, &z)` sorts them, and the second `printf` shows the
result.

**Common mistakes.**

- `swap(&a, &b)` inside `sort_three`. `&a` is the address of the
  pointer `a`, of type `int **`, and GCC stops with
  `passing argument 1 of 'swap' from incompatible pointer type`.
- Comparing `a > b` instead of `*a > *b`. That compares the addresses,
  which says where the variables are, not which value is larger. GCC
  does not warn.
- Stopping after two steps. `3 1 2` then becomes `1 2 3`, but `9 8 7`
  becomes `8 7 9`.

## Problem 3 — Divide with a remainder

**Problem.** Return two results and a success flag from one function.

**How to think about it.** This is the pattern of `read_in_range` in
`exercises/26/04-read-int.c`: the return value says whether it worked,
and the results go out through pointers. The divisor is checked first;
when it is 0, the function returns `false` before it divides, so the
program never divides by zero (Chapter 16). The caller declares the two
result variables and passes their addresses.

**Worked solution.**

```c
// Homework 26, problem 3 -- solution.
//
// The return value answers "did it work?"; the two results go out
// through the pointers. The check comes before the division, so the
// program never divides by zero.

#include <stdbool.h>
#include <stdio.h>

bool divide(int dividend, int divisor, int *quotient, int *remainder) {
    if (divisor == 0) {
        return false;
    }
    *quotient = dividend / divisor;
    *remainder = dividend % divisor;
    return true;
}

int main(void) {
    char line[50] = "";
    int dividend = 0;
    int divisor = 0;

    printf("Two numbers: ");
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d %d", &dividend, &divisor) != 2) {
            puts("Please type two whole numbers.");
        } else {
            int quotient = 0;
            int remainder = 0;
            if (divide(dividend, divisor, &quotient, &remainder)) {
                printf("%d / %d = %d remainder %d\n", dividend, divisor, quotient, remainder);
            } else {
                puts("Cannot divide by zero.");
            }
        }
        printf("Two numbers: ");
    }
    printf("\n");
    return 0;
}
```

A session, ended with Ctrl+D:

    Two numbers: 17 5
    17 / 5 = 3 remainder 2
    Two numbers: 8 0
    Cannot divide by zero.
    Two numbers: hello
    Please type two whole numbers.
    Two numbers: -17 5
    -17 / 5 = -3 remainder -2
    Two numbers: 

For a negative dividend, `/` rounds towards zero and `%` takes the sign
of the dividend (Chapter 12): -3 times 5 plus -2 is -17.

**Common mistakes.**

- Dividing before the check: `*quotient = dividend / divisor;` as the
  first line. For `8 0` the program stops with
  `Floating point exception`.
- Printing the result inside `divide`. Then `divide` cannot be used by a
  program that wants the numbers for something else.
- Forgetting the `&` in `divide(dividend, divisor, quotient, remainder)`.
  GCC stops with `makes pointer from integer without a cast` for both
  arguments.

## Problem 4 — Fix the pointers

**Problem.** Make the file compile without warnings.

**How to think about it.** Compile it and read the messages from the
top:

    exercises/26/homework/04-fix-the-pointers.c: In function 'add_potion':
    exercises/26/homework/04-fix-the-pointers.c:24:5: warning: value computed is not used [-Wunused-value]
       24 |     *potions++;
          |     ^~~~~~~~~~
    exercises/26/homework/04-fix-the-pointers.c: In function 'main':
    exercises/26/homework/04-fix-the-pointers.c:35:14: error: passing argument 1 of 'take_hit' makes pointer from integer without a cast [-Wint-conversion]
       35 |     take_hit(health, 30);
          |              ^~~~~~
          |              |
          |              int
    exercises/26/homework/04-fix-the-pointers.c:35:14: note: possible fix: take the address with '&'
       35 |     take_hit(health, 30);
          |              ^~~~~~
          |              &
    exercises/26/homework/04-fix-the-pointers.c:15:20: note: expected 'int *' but argument is of type 'int'
       15 | void take_hit(int *health, int damage) {
          |               ~~~~~^~~~~~
    exercises/26/homework/04-fix-the-pointers.c:36:21: error: initialization of 'double *' from incompatible pointer type 'int *' [-Wincompatible-pointer-types]
       36 |     double *purse = &gold;
          |                     ^
    exercises/26/homework/04-fix-the-pointers.c:37:14: error: passing argument 1 of 'add_gold' from incompatible pointer type [-Wincompatible-pointer-types]
       37 |     add_gold(purse, 15);
          |              ^~~~~
          |              |
          |              double *
    exercises/26/homework/04-fix-the-pointers.c:19:20: note: expected 'int *' but argument is of type 'double *'
       19 | void add_gold(int *gold, int amount) {
          |               ~~~~~^~~~

1. **`*potions++`** moves the pointer instead of adding to the `int`.
   Write `(*potions)++;`.
2. **`take_hit(health, 30)`** passes the value of `health`; the function
   needs its address. Write `take_hit(&health, 30)`, as the note says.
3. **`double *purse = &gold;`** points a `double *` at an `int`. `purse`
   must be an `int *`. The error on line 37 is a result of this one and
   goes away with it.

With these fixed, compiling again shows one more warning, which GCC
only checks once the errors are gone:

    exercises/26/homework/04-fix-the-pointers.c: In function 'main':
    exercises/26/homework/04-fix-the-pointers.c:40:13: warning: 'target' is used uninitialized [-Wuninitialized]
       40 |     *target = 0;
          |     ~~~~~~~~^~~
    exercises/26/homework/04-fix-the-pointers.c:31:10: note: 'target' was declared here
       31 |     int *target;
          |          ^~~~~~

4. **`int *target;`** points nowhere, and `*target = 0` writes to a
   random place. Nothing in the program needs `target`, so it goes,
   with its declaration.

**Worked solution.**

```c
// Homework 26, problem 4 -- solution.
//
// take_hit needs the address of health: &health. purse must have the
// type of what it points to: int *. *potions++ moved the pointer
// instead of adding to the int; (*potions)++ adds to the int. target
// pointed nowhere and was not needed, so it is gone.

#include <stdio.h>

void take_hit(int *health, int damage) {
    *health -= damage;
}

void add_gold(int *gold, int amount) {
    *gold += amount;
}

void add_potion(int *potions) {
    (*potions)++;
}

int main(void) {
    int health = 100;
    int gold = 50;
    int potions = 0;

    printf("Health %d, gold %d\n", health, gold);

    take_hit(&health, 30);
    int *purse = &gold;
    add_gold(purse, 15);
    printf("Health %d, gold %d\n", health, gold);

    add_potion(&potions);
    add_potion(&potions);
    printf("Potions: %d\n", potions);
    return 0;
}
```

Output:

    Health 100, gold 50
    Health 70, gold 65
    Potions: 2

**Common mistakes.**

- Fixing `purse` with a cast, `double *purse = (double *) &gold;`. The
  error goes away, but the type is still wrong; the cast only tells GCC
  to stop checking. Make the types match instead.
- Changing `int *target;` to `int *target = NULL;` and keeping
  `*target = 0;`. The warning goes, and the program crashes with
  `Segmentation fault`. A `NULL` pointer may not be dereferenced either.
- Stopping when the errors are gone, before the last warning appears.
  Always compile once more after a fix.

## Challenge — A stack of numbers

**Problem.** Write `push` and `pop` for a stack in an array, and a
command loop that uses them.

**How to think about it.** `count` does two jobs: it is the number of
values on the stack, and the index where the next value goes.

- **push**: if `*count == capacity`, the stack is full: return `false`.
  Otherwise store the value at `values[*count]` and add 1 to the count.
- **pop**: if `*count == 0`, the stack is empty: return `false`.
  Otherwise take 1 off the count first; `values[*count]` is then the
  last value. Store it in `*value`.

`pop` has two results, the value and "did it work", so it uses the
pattern of Problem 3: `bool` return, value through a pointer.

For the commands, `sscanf(line, "push %d", &value) == 1` matches a line
that starts with the word `push` followed by a number. Text in the
format other than `%` conversions must appear in the input as it is.
`pop` and `show` are whole-line matches with `strcmp`.

**Worked solution.**

```c
// Homework 26, challenge -- solution.
//
// count is the number of values on the stack and also the index where
// the next push goes. push and pop change the caller's count through
// the pointer; pop hands the value out through a second pointer, so
// the return value is free to say whether it worked.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void print_stack(const int values[], size_t count) {
    printf("Stack:");
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    printf(" (%zu)\n", count);
}

bool push(int values[], size_t *count, size_t capacity, int value) {
    if (*count == capacity) {
        return false;
    }
    values[*count] = value;
    (*count)++;
    return true;
}

bool pop(int values[], size_t *count, int *value) {
    if (*count == 0) {
        return false;
    }
    (*count)--;
    *value = values[*count];
    return true;
}

int main(void) {
    int stack[4] = {0};
    const size_t CAPACITY = sizeof(stack) / sizeof(stack[0]);
    size_t count = 0;
    char line[50] = "";

    printf("A stack of up to %zu numbers.\n", CAPACITY);
    while (true) {
        printf("> ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            break;
        }

        int value = 0;
        if (sscanf(line, "push %d", &value) == 1) {
            if (!push(stack, &count, CAPACITY, value)) {
                puts("Stack is full.");
            }
        } else if (strcmp(line, "pop") == 0) {
            if (pop(stack, &count, &value)) {
                printf("Popped %d\n", value);
            } else {
                puts("Stack is empty.");
            }
        } else if (strcmp(line, "show") == 0) {
            print_stack(stack, count);
        } else {
            puts("Unknown command.");
        }
    }

    print_stack(stack, count);
    return 0;
}
```

A session, ended with a blank line:

Input:

```text
pop
push 3
push 8
push 1
show
pop
push 4
push 9
push 2
show
hello
```

Output:

    A stack of up to 4 numbers.
    > pop
    Stack is empty.
    > push 3
    > push 8
    > push 1
    > show
    Stack: 3 8 1 (3)
    > pop
    Popped 1
    > push 4
    > push 9
    > push 2
    Stack is full.
    > show
    Stack: 3 8 4 9 (4)
    > hello
    Unknown command.
    > 
    Stack: 3 8 4 9 (4)

**Common mistakes.**

- In `pop`, reading `values[*count]` before taking 1 off the count. That
  reads one past the last value: the old copy left behind, or
  `values[4]`, past the end of the array, when the stack is full.
- Writing `*count--;`. As with `*count++`, GCC warns
  `value computed is not used`, and the count never changes.
- Testing `push` with `strcmp(line, "push") == 0`. The line is
  `push 3`, not `push`, so it never matches.

## Done?

You can now take the address of a variable, store it in a pointer, and
use the pointer to read and change the variable. Functions can change
their caller's variables, hand back several results, and say whether
they worked. The next chapter, **Pointers and arrays**, shows that
arrays have been working with pointers all along, and uses that to
walk through arrays and sort them with the library's `qsort`.
