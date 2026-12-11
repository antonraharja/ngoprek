# 24. Scope and lifetime — Homework solutions

The `.c` solution files are in `exercises/24/homework/solutions/`.

## Problem 1 — Predict the output

**Problem.** Predict five printed lines, then check.

**How to think about it.** For every use of `n`, ask which declaration
it refers to: the closest one whose block contains the use. For the
counter, ask whether the variable is created again on each call.

- **A** is inside the `if` block, which declares its own `n = 2`. That
  `n` hides `main`'s `n`: **2**.
- **B** is after the block. The inner `n` is gone, and `main`'s `n` was
  never changed: **1**.
- **C** calls `add_ten(n)`. The parameter `n` is a local variable of
  `add_ten`, set to a copy of 1. It becomes 11 and is returned: **11**.
- **D**: `add_ten` changed its copy, not `main`'s `n`: **1**.
- **E**: `last` is `static`, so it is created once and keeps its value.
  The loop calls `next_number` three times (1, 2, 3, results thrown
  away), and the call in the `printf` is the fourth: **4**.

**Worked solution.** The program is unchanged. The solution file has
the predictions in its header comment:

```c
// Homework 24, problem 1 -- solution.
//
// The program is unchanged; the prediction with the reason for each
// line:
//   A: 2   the inner n, declared in the if block, hides main's n
//   B: 1   the inner n is gone after the block; main's n was never
//          changed
//   C: 11  add_ten works on a copy of n and returns 1 + 10
//   D: 1   the copy changed, main's n did not
//   E: 4   last is static: it keeps counting over the three calls in
//          the loop, and the fourth call returns 4
```

Output:

    A: 2
    B: 1
    C: 11
    D: 1
    E: 4

**Common mistakes.**

- Predicting **B: 2**. That would be true with `n = 2;` inside the
  block. With `int n = 2;`, it is a new variable.
- Predicting **D: 11**. A function gets a copy of each argument
  (Chapter 21).
- Predicting **E: 1**, as if `static int last = 0;` ran on every call.
  The starting value of a `static` local is set once.

## Problem 2 — Fix the scope errors

**Problem.** Make the program compile by fixing every variable used
outside its scope.

**How to think about it.** Compile and read each error:

    exercises/24/homework/02-fix-scope.c: In function 'print_report':
    exercises/24/homework/02-fix-scope.c:16:42: error: 'count' undeclared (first use in this function)
       16 |     printf("%d of %zu passed\n", passed, count);
          |                                          ^~~~~
    exercises/24/homework/02-fix-scope.c:16:42: note: each undeclared identifier is reported only once for each function it appears in
    exercises/24/homework/02-fix-scope.c: In function 'main':
    exercises/24/homework/02-fix-scope.c:28:35: error: 'best' undeclared (first use in this function)
       28 |         if (i == 0 || scores[i] > best) {
          |                                   ^~~~
    exercises/24/homework/02-fix-scope.c:29:17: warning: unused variable 'best' [-Wunused-variable]
       29 |             int best = scores[i];
          |                 ^~~~
    exercises/24/homework/02-fix-scope.c:33:36: error: 'i' undeclared (first use in this function)
       33 |     printf("Checked %zu scores\n", i);
          |                                    ^

Three causes:

1. **`count` in `print_report`.** `count` is a local variable of `main`.
   Another function cannot see it, so it must come in as a parameter.
2. **`best`.** It is declared inside the `if`, so it does not exist in
   the condition of that `if`, nor in the next round, nor after the
   loop. The `unused variable` warning says the same from the other
   side: the inner `best` is set and gone at once. Declare it once,
   before the loop, and only assign inside. The error after the loop
   (`best` in the last `printf`) is not listed separately: "each
   undeclared identifier is reported only once" per function.
3. **`i` after the loop.** The counter belongs to the `for`. After the
   loop, the number of checked scores is `count`.

**Worked solution.**

```c
// Homework 24, problem 2 -- solution.
//
// 1. count is a local variable of main, so print_report cannot see it.
//    It becomes a second parameter.
// 2. best was declared inside the if, so it was gone before the next
//    round and after the loop. It is declared once, before the loop,
//    and only assigned inside.
// 3. i belongs to the for loop. After the loop, the number of scores
//    checked is count.

#include <stdio.h>

void print_report(int passed, size_t count) {
    printf("%d of %zu passed\n", passed, count);
}

int main(void) {
    int scores[5] = {72, 45, 90, 58, 81};
    size_t count = sizeof(scores) / sizeof(scores[0]);
    int passed = 0;
    int best = 0;

    for (size_t i = 0; i < count; i++) {
        if (scores[i] >= 60) {
            passed++;
        }
        if (i == 0 || scores[i] > best) {
            best = scores[i];
        }
    }

    printf("Checked %zu scores\n", count);
    printf("Best score: %d\n", best);
    print_report(passed, count);
    return 0;
}
```

Output:

    Checked 5 scores
    Best score: 90
    3 of 5 passed

`best` starts at 0, but the `i == 0 ||` test makes the first score the
real start value (Chapter 20), so a list of negative numbers would also
work.

**Common mistakes.**

- Fixing `best` by declaring it before the loop and keeping the `int`
  inside: `int best = scores[i];`. That compiles, with the `unused
  variable` warning still there, and prints `Best score: 0`: the inner
  `best` shadows the outer one.
- Fixing `count` by making it a global variable. It compiles, but the
  fix for "a function needs a value" is a parameter.
- Declaring `i` before the loop to print it afterwards. That works
  (`i` is 5 after the loop), but `count` already holds the answer, and
  `i` can stay inside the loop.

## Problem 3 — Remove the global

**Problem.** Rewrite the program without the global variable `lives`,
with the same output.

**How to think about it.** Sort the functions into two groups:

- **Read only**: `print_lives` and `is_game_over`. They take `lives` as
  a parameter and are otherwise unchanged.
- **Change it**: `lose_life` and `gain_life`. They take `lives` as a
  parameter and **return** the new value. Changing the parameter alone
  would only change the copy.

`main` declares `lives` and stores every returned value:
`lives = lose_life(lives);`.

**Worked solution.**

```c
// Homework 24, problem 3 -- solution.
//
// lives is a local variable of main. Functions that only read it take
// it as a parameter; functions that change it also return the new
// value, and main stores it. Every change to lives is now visible in
// main as an assignment.

#include <stdbool.h>
#include <stdio.h>

int lose_life(int lives) {
    puts("Hit!");
    return lives - 1;
}

int gain_life(int lives) {
    puts("Extra life!");
    return lives + 1;
}

void print_lives(int lives) {
    printf("Lives: %d\n", lives);
}

bool is_game_over(int lives) {
    return lives <= 0;
}

int main(void) {
    int lives = 3;

    print_lives(lives);
    lives = lose_life(lives);
    lives = lose_life(lives);
    print_lives(lives);
    lives = gain_life(lives);
    print_lives(lives);
    printf("Game over: %d\n", is_game_over(lives));
    return 0;
}
```

Output:

    Lives: 3
    Hit!
    Hit!
    Lives: 1
    Extra life!
    Lives: 2
    Game over: 0

Every function now shows in its head what it uses, and every change to
`lives` is a line in `main` that starts with `lives =`.

**Common mistakes.**

- Calling `lose_life(lives);` without storing the result. It compiles
  without a warning, prints `Hit!`, and `lives` stays 3.
- Keeping `void lose_life(int lives)` with `lives--;` inside. The
  function changes its own copy, and `main` never sees it.
- Removing the global line first and then compiling. That is a fine way
  to start: GCC lists every place that still uses the global as
  `'lives' undeclared`, which is the list of functions to change.

## Problem 4 — Tickets

**Problem.** Number the tickets with a function that remembers the last
number.

**How to think about it.** The function takes no parameters, and yet
returns a different number each call, so it needs a variable that
survives between calls: a `static` local, starting at 0. Each call adds
one and returns it. `main` is the sentinel loop from Chapter 20: read a
line, stop on the end of input or a blank line, otherwise strip the
newline and print a ticket. The last ticket number is also the number of
tickets.

**Worked solution.**

```c
// Homework 24, problem 4 -- solution.
//
// next_ticket keeps the last number in a static local. It starts at 0
// once, when the program starts, and every call adds one and returns
// it. main does not count: the last ticket number is the count.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int next_ticket(void) {
    static int last = 0;
    last++;
    return last;
}

int main(void) {
    char name[50] = "";
    int tickets = 0;

    while (true) {
        printf("Name: ");
        if (fgets(name, sizeof name, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (name[0] == '\n') {
            break;
        }
        name[strcspn(name, "\n")] = '\0';

        tickets = next_ticket();
        printf("Ticket %d: %s\n", tickets, name);
    }

    printf("%d tickets given out.\n", tickets);
    return 0;
}
```

    Name: Keiko
    Ticket 1: Keiko
    Name: Budi
    Ticket 2: Budi
    Name: 
    2 tickets given out.

`tickets` in `main` starts at 0, so with no names the program prints
`0 tickets given out.`.

**Common mistakes.**

- Leaving out `static`. Every call starts a new `last` at 0, and every
  ticket is number 1.
- Calling `next_ticket()` twice per name, once for the line and once to
  count. Each call hands out a new number, so the tickets go 1, 3, 5.
- Making `last` a global variable. It works, but then any function can
  change the ticket numbers. The `static` local keeps it inside
  `next_ticket`.

## Challenge — Shadow hunt

**Problem.** Find and fix two bugs that only `-Wshadow` reports.

**How to think about it.** Compile with the extra option:

    exercises/24/homework/05-shadow-hunt.c: In function 'main':
    exercises/24/homework/05-shadow-hunt.c:26:9: warning: declaration of 'total' shadows a global declaration [-Wshadow]
       26 |     int total = 0;
          |         ^~~~~
    exercises/24/homework/05-shadow-hunt.c:17:5: note: shadowed declaration is here
       17 | int total = 0;
          |     ^~~~~
    exercises/24/homework/05-shadow-hunt.c:32:17: warning: declaration of 'highest' shadows a previous local [-Wshadow]
       32 |             int highest = temps[i];
          |                 ^~~~~~~
    exercises/24/homework/05-shadow-hunt.c:27:9: note: shadowed declaration is here
       27 |     int highest = temps[0];
          |         ^~~~~~~

and compare with what the program printed:

    New highest on day 2: 24
    New highest on day 4: 26
    New highest on day 5: 23
    New highest on day 7: 25
    Total 0, average 0.0, highest 21

1. **`total`.** There are two: the global one, which `add_reading` adds
   to, and `main`'s local one, which hides the global inside `main` and
   stays 0. The total ends up in the variable that `main` does not
   print. Fix it by keeping one `total`. Since this chapter advises
   against globals, the global and `add_reading` go, and `main` adds to
   its own `total` directly.
2. **`highest`.** The `int` inside the `if` declares a new `highest`
   that is gone at the `}`. The outer `highest` stays 21, so every day
   warmer than 21 is reported as a new highest. Remove the `int`.

**Worked solution.**

```c
// Homework 24, challenge -- solution.
//
// -Wshadow names two hidden variables:
// 1. main's total hid the global total. add_reading added to the
//    global, and main printed its own total, which stayed 0. The global
//    and add_reading go; main adds to its own total.
// 2. The highest inside the if was a new variable, gone at the closing
//    brace, so main's highest stayed 21 and every day above 21 counted
//    as a new highest. The inner declaration becomes an assignment.

#include <stdio.h>

int main(void) {
    int temps[7] = {21, 24, 19, 26, 23, 18, 25};
    size_t days = sizeof(temps) / sizeof(temps[0]);
    int total = 0;
    int highest = temps[0];

    for (size_t i = 0; i < days; i++) {
        total += temps[i];
        if (temps[i] > highest) {
            highest = temps[i];
            printf("New highest on day %zu: %d\n", i + 1, highest);
        }
    }

    printf("Total %d, average %.1f, highest %d\n",
           total, (double) total / days, highest);
    return 0;
}
```

Output:

    New highest on day 2: 24
    New highest on day 4: 26
    Total 156, average 22.3, highest 26

**Common mistakes.**

- Removing only `main`'s `int total = 0;` line. That also compiles
  cleanly and prints the right total, because `main` then uses the
  global. It fixes the symptom and keeps the global, which any function
  can still change.
- Fixing only the `total` bug. The total is right, but the "new
  highest" lines are still wrong. Compile again with `-Wshadow` after
  each fix until it is silent.
- Renaming the inner variable to `new_highest`. The warning goes away,
  and the bug stays: the outer `highest` is still never updated.

## Done?

You can now tell where each variable can be used and how long it lives,
spot and avoid shadowing, replace global variables with parameters and
return values, and keep a value between calls with a `static` local.
The next chapter, **Header files and several source files**, splits a
program into several `.c` files, where `static` decides what each file
keeps to itself.
