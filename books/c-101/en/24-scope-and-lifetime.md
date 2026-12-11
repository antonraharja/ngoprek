# 24. Scope and lifetime

Chapter 16 declared a variable inside an `if` and could not use it after
the closing brace. Chapter 18 did the same with a `for` counter, and
Chapter 21 noted that each function has its own variables. All three are
one rule, and this chapter covers it in full. Every variable has two
properties:

- **Scope**: the part of the source code where its name can be used.
- **Lifetime**: the time, while the program runs, during which the
  variable exists and keeps its value.

For most variables the two go together: the variable exists while the
program is inside its block. This chapter also covers the exceptions:
global variables and `static` variables. Every example is a complete
program in `exercises/24/`.

## Block scope

A **block** is the code between a `{` and its matching `}`: the body of
a function, an `if`, a loop. A variable declared inside a block can be
used from its declaration to the end of that block, and nowhere else.
This is called **block scope**, and such a variable is a **local
variable**. This is `exercises/24/01-blocks.c`:

```c
// Chapter 24 example: each variable exists from its declaration to the
// end of the block it is declared in.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o blocks exercises/24/01-blocks.c
// Run:     ./blocks

#include <stdio.h>

int main(void) {
    int total = 0;                      // until the end of main

    for (int i = 1; i <= 3; i++) {      // i: the whole for loop
        int doubled = i * 2;            // doubled: one round of the body
        total += doubled;
        printf("i = %d, doubled = %d, total = %d\n", i, doubled, total);
    }

    if (total > 10) {
        int extra = total - 10;         // extra: this if block only
        printf("%d over ten\n", extra);
    }

    printf("total = %d\n", total);
    return 0;
}
```

Output:

    i = 1, doubled = 2, total = 2
    i = 2, doubled = 4, total = 6
    i = 3, doubled = 6, total = 12
    2 over ten
    total = 12

The comments mark each scope:

- **`total`** is declared in the block of `main`, so it can be used
  everywhere in `main` after its declaration, including inside the loop
  and the `if`. Inner blocks see the variables of the blocks around them.
- **`i`** is declared in the head of the `for`. Its scope is the whole
  loop: the condition, the step and the body. After the loop, `i` is
  unknown (Chapter 18).
- **`doubled`** is declared in the body of the loop. Each round is a new
  entry into that block, so each round creates `doubled` again, with a
  new starting value. Its value does not carry over to the next round.
- **`extra`** exists only inside the `if` block. After the `}`, the name
  is unknown again (Chapter 16).

Using a name outside its scope is an error, not a warning: GCC stops
with `'extra' undeclared (first use in this function)`. The fix is
always the same: when a value is needed after a block, declare the
variable **before** the block and only assign to it inside.

The other way round is a good habit: **declare each variable in the
smallest block that works**. A variable that only one loop needs belongs
inside that loop. Then it cannot be changed by mistake somewhere else,
and the reader knows where to look for every use.

## Every function has its own variables

The body of a function is a block too. Its local variables, and its
parameters, belong to that function. This is
`exercises/24/02-own-variables.c`:

```c
// Chapter 24 example: every function has its own local variables,
// and they start again on every call.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o own-variables exercises/24/02-own-variables.c
// Run:     ./own-variables

#include <stdio.h>

int sum_to(int n) {
    int total = 0;
    for (int i = 1; i <= n; i++) {
        total += i;
    }
    return total;
}

void visit(void) {
    int visits = 0;
    visits++;
    printf("Visit number %d\n", visits);
}

int main(void) {
    int total = sum_to(10);
    printf("1 + 2 + ... + 10 = %d\n", total);

    total = 99;
    printf("sum_to(4) = %d, main's total is still %d\n", sum_to(4), total);

    visit();
    visit();
    visit();
    return 0;
}
```

Output:

    1 + 2 + ... + 10 = 55
    sum_to(4) = 10, main's total is still 99
    Visit number 1
    Visit number 1
    Visit number 1

Two things to see:

- **Same name, different variables.** `main` and `sum_to` both have a
  `total`. They do not touch each other: `sum_to` sets its own `total`
  to 0 and adds to it, and `main`'s `total` stays 99. So you can pick
  names inside a function without checking every other function.
- **A local variable starts fresh on every call.** `visit` creates
  `visits`, sets it to 0, adds one and prints 1. When the function
  returns, `visits` is gone. The next call creates a new one, again
  starting at 0. A local variable cannot remember anything from one call
  to the next.

**Parameters are local variables** that start with the value of their
argument. That is pass by value from Chapter 21, seen from the inside:
`n` in `sum_to` is a local variable of `sum_to`, set to a copy of the
argument when the call begins and gone when it returns.

A function also cannot see the local variables of its caller.
`sum_to` cannot read `main`'s `total`, and `main` cannot read `sum_to`'s
`i`. If a function needs a value, it gets it as a parameter; if the
caller needs a result, the function returns it.

## Shadowing: the same name in an inner block

A block can declare a variable with the same name as one in an outer
block. Inside the inner block, the name then means the inner variable,
and the outer one is hidden. This is called **shadowing**, and it is
almost always a mistake. This is `exercises/24/03-shadowing.c`:

```c
// Chapter 24 example: a variable in an inner block hides one with the
// same name outside it. This compiles without warnings with the usual
// flags. Add -Wshadow to see the problem:
//   gcc -std=c17 -Wall -Wextra -pedantic -Wshadow -o shadowing exercises/24/03-shadowing.c
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o shadowing exercises/24/03-shadowing.c
// Run:     ./shadowing

#include <stdio.h>

int main(void) {
    int score = 72;
    int bonus = 0;

    if (score >= 60) {
        int bonus = 15;
        printf("Bonus inside the if: %d\n", bonus);
    }

    printf("Bonus after the if: %d\n", bonus);
    printf("Final score: %d\n", score + bonus);
    return 0;
}
```

Output:

    Bonus inside the if: 15
    Bonus after the if: 0
    Final score: 72

The program meant to set the bonus to 15. The `int` in front of
`bonus = 15` turns the assignment into a **declaration** of a second
`bonus`, which exists only inside the `if`. That one gets 15, is printed,
and is gone at the `}`. The outer `bonus` was never touched.

This is the fix from Chapter 16 gone wrong: declare before the block,
**assign** inside. One extra word, `int`, turns the assignment into a new
variable.

`-Wall -Wextra` do not report shadowing, because it is legal C and
sometimes done on purpose. GCC has a separate option for it, `-Wshadow`:

    gcc -std=c17 -Wall -Wextra -pedantic -Wshadow -o shadowing exercises/24/03-shadowing.c

and with it:

    exercises/24/03-shadowing.c: In function 'main':
    exercises/24/03-shadowing.c:16:13: warning: declaration of 'bonus' shadows a previous local [-Wshadow]
       16 |         int bonus = 15;
          |             ^~~~~
    exercises/24/03-shadowing.c:13:9: note: shadowed declaration is here
       13 |     int bonus = 0;
          |         ^~~~~

The warning points at the inner declaration, and the note at the one it
hides. Remove the `int` on line 16, and the final score is 87.

The rule for your own code: **do not reuse a name in an inner block**.
When a program prints a value that should have changed and did not, a
shadowed variable is one of the first things to check. Adding `-Wshadow`
to the compile line finds every one.

::: try-this
Fix `exercises/24/03-shadowing.c` by removing the `int` inside the `if`.
Compile it with `-Wshadow` until there is no warning, and check that the
final score is 87.
:::

## Global variables

A variable declared **outside** every function is a **global variable**.
Its scope is the rest of the file, from its declaration on, so every
function below it can read and change it. This is
`exercises/24/04-global.c`:

```c
// Chapter 24 example: a global variable, which every function can read
// and change.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o global exercises/24/04-global.c
// Run:     ./global

#include <stdbool.h>
#include <stdio.h>

int gold = 0;

void earn(int amount) {
    gold += amount;
}

bool spend(int amount) {
    if (amount > gold) {
        return false;
    }
    gold -= amount;
    return true;
}

int main(void) {
    earn(30);
    if (spend(12)) {
        puts("Bought a potion.");
    }
    if (!spend(25)) {
        puts("Not enough gold for a sword.");
    }
    printf("Gold left: %d\n", gold);
    return 0;
}
```

Output:

    Bought a potion.
    Not enough gold for a sword.
    Gold left: 18

It works, and it looks convenient: no parameters, no return values. It
is also the start of most hard-to-find bugs in larger programs:

- **Any function can change it.** When `gold` has the wrong value, the
  culprit can be any function in the file. With a local variable, it is
  one of the lines in its own block.
- **The calls hide what happens.** `earn(30);` does not show that it
  changes `gold`. You have to read the body of `earn` to know.
- **Names collide.** A local variable named `gold` in any function
  hides the global one (shadowing again), and `-Wshadow` reports
  `shadows a global declaration`.
- **Functions cannot be reused.** `earn` only works on that one `gold`.
  A second player with their own gold needs a second set of functions.

The same shop, written without a global, is
`exercises/24/05-no-global.c`:

```c
// Chapter 24 example: the same shop without a global variable. gold
// belongs to main; the functions get it as a parameter and return
// what changes.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o no-global exercises/24/05-no-global.c
// Run:     ./no-global

#include <stdbool.h>
#include <stdio.h>

int earn(int gold, int amount) {
    return gold + amount;
}

bool can_afford(int gold, int price) {
    return price <= gold;
}

int main(void) {
    int gold = 0;

    gold = earn(gold, 30);
    if (can_afford(gold, 12)) {
        gold -= 12;
        puts("Bought a potion.");
    }
    if (!can_afford(gold, 25)) {
        puts("Not enough gold for a sword.");
    }
    printf("Gold left: %d\n", gold);
    return 0;
}
```

The output is the same. Now `gold` belongs to `main`, and every line
that changes it is in `main` and starts with `gold =` or `gold -=`. The
functions only compute: they get values in and hand a value back.
`spend` had two results, "did it work" and "the new amount". A function
returns one value, so it became `can_afford`, and `main` does the
subtraction. Chapter 26 shows how a function can change a variable of
its caller directly, and Chapter 31 how to keep related values together
in a struct.

Two differences between global and local variables, besides scope:

- **A global variable lives as long as the program.** It exists before
  `main` starts and until the program ends.
- **A global variable without a starting value starts at 0.** A local
  variable without one holds an unpredictable value (Chapter 11). This
  book gives every variable a starting value anyway.

Rule of thumb: **avoid global variables**. Pass values as parameters and
return results. A global constant is fine, since nobody can change it.

## `static` local variables: remembering between calls

Sometimes a function does need to remember something from one call to
the next: a counter, the last number handed out. A normal local
variable cannot, as `visit` showed. A global variable can, but then
every function can change it. A **`static` local variable** has both
properties you want: the scope of a local variable and the lifetime of a
global one. This is `exercises/24/06-static-counter.c`:

```c
// Chapter 24 example: a static local variable keeps its value between
// calls.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o static-counter exercises/24/06-static-counter.c
// Run:     ./static-counter

#include <stdio.h>

void visit_plain(void) {
    int visits = 0;
    visits++;
    printf("plain:  visit %d\n", visits);
}

void visit_static(void) {
    static int visits = 0;
    visits++;
    printf("static: visit %d\n", visits);
}

int main(void) {
    for (int i = 0; i < 3; i++) {
        visit_plain();
        visit_static();
    }
    return 0;
}
```

Output:

    plain:  visit 1
    static: visit 1
    plain:  visit 1
    static: visit 2
    plain:  visit 1
    static: visit 3

The only difference is the word `static`. It changes two things:

- **The variable is created once**, before the program starts, and
  lives until the program ends. Returning from the function does not
  destroy it.
- **`= 0` runs once**, at that moment, not on every call. That is why
  the second call sees 1 and makes it 2.

The scope does not change: the name `visits` can still only be used
inside `visit_static`. No other function can reach it.

Because the starting value is set before the program runs, it must be a
constant. Using a parameter is an error:

```c
int count_from(int start) {
    static int next = start;
    ...
```

    st.c: In function 'count_from':
    st.c:4:23: error: initializer element is not constant
        4 |     static int next = start;
          |                       ^~~~~

Use `static` locals sparingly. A function with one gives a different
answer each time it is called with the same arguments, which makes it
harder to test and to reason about. A ticket counter or a "first call"
check is a good use. A running total that the rest of the program needs
is not: return it, or keep it in the caller.

## Lifetime: when a local variable is gone

When a function returns, all its local variables are gone, and the
memory they used is reused by the next call. Two things follow.

**A function cannot hand back its own local array.** In C a function
cannot return an array at all. Write the function so that the caller
owns the array, and the function fills it. Arrays are passed without
copying (Chapter 22), so the function works on the caller's elements.
This is `exercises/24/07-array-owner.c`:

```c
// Chapter 24 example: the caller owns the array, the function fills it.
// A function cannot return an array, and its own local array is gone
// when it returns.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o array-owner exercises/24/07-array-owner.c
// Run:     ./array-owner

#include <stdio.h>

void fill_squares(int a[], size_t n) {
    for (size_t i = 0; i < n; i++) {
        int k = i + 1;
        a[i] = k * k;
    }
}

int main(void) {
    int squares[6] = {0};
    size_t count = sizeof(squares) / sizeof(squares[0]);

    fill_squares(squares, count);

    for (size_t i = 0; i < count; i++) {
        printf("%d ", squares[i]);
    }
    printf("\n");
    return 0;
}
```

Output:

    1 4 9 16 25 36 

`squares` is a local variable of `main`, so it lives until `main` ends.
`fill_squares` only works on it during the call, and the results are
still there afterwards. `= {0}` starts every element at 0, so the array
holds known values even before it is filled.

**A function must not hand out the address of its local variable.**
Chapter 26 introduces addresses. When a function returns the address
of one of its locals, the caller gets the address of memory that no
longer belongs to anything. GCC warns `function returns address of
local variable`, and the program reads garbage or crashes. Chapters 26
and 29 come back to this, with the ways to do it right.

## `static` outside a function: private to the file

`static` has a second meaning, at the top level of a file. In front of
a global variable or a function, it means "only this file can use this
name":

```c
static int calls = 0;

static int twice(int n) {
    calls++;
    return n * 2;
}
```

Every program so far is a single `.c` file, so this changes nothing you
can see yet. Chapter 25 splits a program into several source files.
There, a function without `static` can be called from the other files,
and a `static` one is a private helper of its own file. Two files can
then each have a `static` helper with the same name without a clash.

## Summary

| Kind | Declared | Scope | Lifetime | Without a starting value |
|---|---|---|---|---|
| Local variable | inside a block | to the end of the block | while the block runs | unpredictable |
| Parameter | in the function head | the function body | one call | the argument's value |
| `static` local | inside a block, with `static` | to the end of the block | the whole program | 0 |
| Global variable | outside every function | the rest of the file | the whole program | 0 |

In practice:

- Declare variables in the smallest block that works.
- Do not reuse a name in an inner block; `-Wshadow` finds the cases.
- Pass values in as parameters and return results, instead of using
  global variables.
- Use a `static` local only for a value that one function must keep
  between calls.

## Homework

Homework starters are in `exercises/24/homework/`. Problem 2 is the "fix
the error" kind and does not compile as it is. The others compile and
run.

::: homework
### Problem 1 — Predict the output

Open `exercises/24/homework/01-predict.c`. **Do not run it yet.** Read
it and write down the five lines it prints, `A:` to `E:`, in the comment
at the top. Then compile and run it. For every line you got wrong, find
the rule from this chapter that explains it.

### Problem 2 — Fix the scope errors

Open `exercises/24/homework/02-fix-scope.c`. It does not compile: each
error is a variable used outside its scope. Fix them all, so that it
compiles with no warnings and prints:

    Checked 5 scores
    Best score: 90
    3 of 5 passed

### Problem 3 — Remove the global

Open `exercises/24/homework/03-remove-global.c`. The program works, but
all four functions use the global variable `lives`. Rewrite it without
a global variable: `lives` becomes a local variable of `main`, each
function gets it as a parameter, and a function that changes it returns
the new value. The output must stay exactly the same.

### Problem 4 — Tickets

Open `exercises/24/homework/04-tickets.c`. Write `int next_ticket(void)`,
which returns 1 on the first call, 2 on the second, and so on, using a
`static` local variable. In `main`, read names until a blank line or the
end of input, and print a ticket for each:

    Name: Keiko
    Ticket 1: Keiko
    Name: Budi
    Ticket 2: Budi
    Name: 
    2 tickets given out.

### Challenge — Shadow hunt

Open `exercises/24/homework/05-shadow-hunt.c`. It compiles without a
warning, and prints wrong results. Compile it with `-Wshadow` added,
use the warnings to find the two bugs, and fix them, so that it
compiles with no warnings even with `-Wshadow` and prints:

    New highest on day 2: 24
    New highest on day 4: 26
    Total 156, average 22.3, highest 26
:::

Stuck or finished? Open the
[homework solutions page](24-scope-and-lifetime-solutions.html).
