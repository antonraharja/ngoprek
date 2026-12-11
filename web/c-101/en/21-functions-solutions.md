# 21. Functions — Homework solutions

The `.c` solution files are in `exercises/21/homework/solutions/`.

## Problem 1 — Box

**Problem.** Write `print_row(edge, middle, width)` and draw a 10 by 4
box with four calls.

**How to think about it.** Every row of the box has the same shape: one
character, a run of another character, the first character again. Only
the two characters change, so they become parameters, with the width as
the third. The run is `width - 2` long, because the two edges take up
two of the `width` places. `main` then only describes the box: a top, two
sides, a bottom.

**Worked solution.**

```c
// Homework 21, problem 1 -- solution.
//
// print_row prints the first edge, a loop of width - 2 middle
// characters, the second edge and the newline. main describes the box
// as four rows and leaves the drawing to the function.

#include <stdio.h>

void print_row(char edge, char middle, int width) {
    putchar(edge);
    for (int i = 0; i < width - 2; i++) {
        putchar(middle);
    }
    putchar(edge);
    putchar('\n');
}

int main(void) {
    print_row('+', '-', 10);
    print_row('|', ' ', 10);
    print_row('|', ' ', 10);
    print_row('+', '-', 10);
    return 0;
}
```

Output:

    +--------+
    |        |
    |        |
    +--------+

**Common mistakes.**

- Looping `width` times for the middle. Each row is then 12 characters
  wide, not 10.
- Swapping `edge` and `middle` in a call. `print_row('-', '+', 10)`
  compiles and prints `-++++++++-`. Arguments go by position, and two
  `char` parameters cannot be told apart by type.
- Writing `print_row` below `main` without a prototype. GCC stops with
  `implicit declaration of function 'print_row'`.

## Problem 2 — Leap year

**Problem.** Return whether a year is a leap year.

**How to think about it.** The rule has three cases, and they overlap:
2000 is divisible by 4, by 100 and by 400. Test the most specific case
first and return as soon as one matches. Divisible by 400: leap year.
Otherwise divisible by 100: not a leap year. Otherwise the answer is
whether it is divisible by 4. The last test is already a `bool`, so it
can be returned directly.

**Worked solution.**

```c
// Homework 21, problem 2 -- solution.
//
// The rule as early returns, from the most specific case to the most
// general one: divisible by 400 is a leap year, by 100 is not, by 4
// is. Anything else is not.

#include <stdbool.h>
#include <stdio.h>

bool is_leap_year(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    return year % 4 == 0;
}

int main(void) {
    printf("1900: %d\n", is_leap_year(1900));
    printf("2000: %d\n", is_leap_year(2000));
    printf("2024: %d\n", is_leap_year(2024));
    printf("2026: %d\n", is_leap_year(2026));
    return 0;
}
```

Output:

    1900: 0
    2000: 1
    2024: 1
    2026: 0

The same rule fits in one expression, using `&&` and `||` from Chapter
17:

```c
return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
```

Both versions are correct. The early returns are easier to check
against the rule one line at a time.

**Common mistakes.**

- Testing 4 first. `if (year % 4 == 0) { return true; }` returns `true`
  for 1900 before the 100 rule is ever checked.
- Printing inside `is_leap_year`. The problem asks for a function that
  returns the answer, so the caller can also use it in an `if`.
- Leaving out the last `return`. GCC warns `control reaches end of
  non-void function`.

## Problem 3 — Clamp

**Problem.** Return `x`, pulled into the range from `low` to `high`.

**How to think about it.** Two cases need a change: below the range and
above it. Each is a guard with an early return. A value that passes both
guards is already in range and comes back as it is. Test each case with
its own call, so a mistake in one case cannot hide behind the others.

**Worked solution.**

```c
// Homework 21, problem 3 -- solution.
//
// Two guards with early returns handle the out-of-range cases. When
// neither fires, x is already in range and is returned unchanged.

#include <stdio.h>

int clamp(int x, int low, int high) {
    if (x < low) {
        return low;
    }
    if (x > high) {
        return high;
    }
    return x;
}

int main(void) {
    printf("clamp(-5, 0, 100) = %d\n", clamp(-5, 0, 100));
    printf("clamp(150, 0, 100) = %d\n", clamp(150, 0, 100));
    printf("clamp(42, 0, 100) = %d\n", clamp(42, 0, 100));
    return 0;
}
```

Output:

    clamp(-5, 0, 100) = 0
    clamp(150, 0, 100) = 100
    clamp(42, 0, 100) = 42

**Common mistakes.**

- Changing `x` and forgetting to return it: `x = low;` inside the `if`,
  and no `return x;` at the end. GCC warns `control reaches end of
  non-void function`.
- Expecting `clamp(x, 0, 100);` on its own line to change `x`. The
  function gets a copy (pass by value). Write `x = clamp(x, 0, 100);`.
- Mixing up the argument order in a call, such as `clamp(0, 100, -5)`.
  All three are `int`, so GCC cannot catch it.

## Problem 4 — Fix the functions

**Problem.** Make the file compile without warnings, keeping `main` at
the top.

**How to think about it.** Compile it and read the messages from the
top:

    exercises/21/homework/04-fix-the-functions.c: In function 'main':
    exercises/21/homework/04-fix-the-functions.c:19:14: error: implicit declaration of function 'take_damage' [-Wimplicit-function-declaration]
       19 |     health = take_damage(health, 12);
          |              ^~~~~~~~~~~
    exercises/21/homework/04-fix-the-functions.c:25:27: error: implicit declaration of function 'is_alive' [-Wimplicit-function-declaration]
       25 |     printf("Alive: %d\n", is_alive(health));
          |                           ^~~~~~~~
    exercises/21/homework/04-fix-the-functions.c: At top level:
    exercises/21/homework/04-fix-the-functions.c:37:6: error: conflicting types for 'is_alive'; have '_Bool(int,  int)'
       37 | bool is_alive(int health, int max_health) {
          |      ^~~~~~~~
    exercises/21/homework/04-fix-the-functions.c:25:27: note: previous implicit declaration of 'is_alive' with type 'int()'
       25 |     printf("Alive: %d\n", is_alive(health));
          |                           ^~~~~~~~
    exercises/21/homework/04-fix-the-functions.c: In function 'is_alive':
    exercises/21/homework/04-fix-the-functions.c:37:31: warning: unused parameter 'max_health' [-Wunused-parameter]
       37 | bool is_alive(int health, int max_health) {
          |                           ~~~~^~~~~~~~~~
    exercises/21/homework/04-fix-the-functions.c: In function 'take_damage':
    exercises/21/homework/04-fix-the-functions.c:35:1: warning: control reaches end of non-void function [-Wreturn-type]
       35 | }
          | ^

Three problems:

1. **Calls before the definitions.** `main` may not move, so both
   functions need a prototype above it. The `conflicting types` error
   is a result of the first one: after the unknown call, GCC guessed a
   function returning `int`, and the definition returns `bool`. It goes
   away together with the `implicit declaration` errors.
2. **`unused parameter 'max_health'`.** `is_alive` takes two parameters,
   uses one, and `main` passes one argument. The second parameter is
   left over, so it goes, in the definition and in the prototype.
3. **`control reaches end of non-void function`.** The two tests in
   `take_damage` are opposites, so one of them is always true, but GCC
   does not reason about that: it sees an `else if` with no `else`
   after it. Replace the second test with a plain `return` after the
   `if`.

**Worked solution.**

```c
// Homework 21, problem 4 -- solution.
//
// 1. main calls take_damage and is_alive before their definitions, so
//    both get a prototype above main.
// 2. take_damage could reach its closing brace without a return. The
//    second test is the opposite of the first, so it becomes a plain
//    return after the if.
// 3. is_alive never used max_health, and main passes one argument, so
//    the parameter goes.

#include <stdbool.h>
#include <stdio.h>

int take_damage(int health, int damage);
bool is_alive(int health);

int main(void) {
    int health = 100;

    health = take_damage(health, 12);
    printf("Damage 12 -> health %d\n", health);

    health = take_damage(health, 150);
    printf("Damage 150 -> health %d\n", health);

    printf("Alive: %d\n", is_alive(health));
    return 0;
}

int take_damage(int health, int damage) {
    if (damage >= health) {
        return 0;
    }
    return health - damage;
}

bool is_alive(int health) {
    return health > 0;
}
```

Output:

    Damage 12 -> health 88
    Damage 150 -> health 0
    Alive: 0

**Common mistakes.**

- Fixing the prototype for `is_alive` with two parameters,
  `bool is_alive(int health, int max_health);`. GCC then stops with
  `too few arguments to function 'is_alive'` at the call in `main`.
- Silencing the return warning with `return 0;` at the end and keeping
  the `else if`. That compiles, but the line can never run, and the
  next reader has to work out why it is there.
- Fixing only the first error and expecting the rest to stay. Compile
  again after each fix: the `conflicting types` error disappears on its
  own, the two warnings do not.

## Challenge — Clock

**Problem.** Read an hour and a minute, and print the time on a 12-hour
clock.

**How to think about it.** Two jobs, two functions. Reading a valid
number is the job of `read_in_range`, copied from the example. Turning
24-hour time into 12-hour time is the job of `print_12_hour`:

- AM or PM depends only on the hour: below 12 is AM, from 12 on is PM.
- The hour shown is `hour % 12`, which gives 0 for both 0 and 12. Both
  of those are shown as 12.
- The minute needs a leading zero: `%02d`.

`main` asks the two questions, checks each answer for the "no input"
value (`low - 1`, here `-1`), and calls `print_12_hour`.

**Worked solution.**

```c
// Homework 21, challenge -- solution.
//
// read_in_range is the function from exercises/21/09-read-in-range.c.
// print_12_hour turns 0 into 12, 13-23 into 1-11, and picks AM or PM
// from the original hour.

#include <stdbool.h>
#include <stdio.h>

int read_in_range(int low, int high) {
    char line[50] = "";
    int number = 0;

    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return low - 1;
        }
        if (sscanf(line, "%d", &number) == 1 && number >= low && number <= high) {
            return number;
        }
        printf("Enter a number from %d to %d: ", low, high);
    }
}

void print_12_hour(int hour, int minute) {
    char suffix = 'A';
    if (hour >= 12) {
        suffix = 'P';
    }

    int shown = hour % 12;
    if (shown == 0) {
        shown = 12;
    }

    printf("Time: %d:%02d %cM\n", shown, minute, suffix);
}

int main(void) {
    printf("Hour (0 to 23): ");
    int hour = read_in_range(0, 23);
    if (hour < 0) {
        puts("No time given.");
        return 1;
    }

    printf("Minute (0 to 59): ");
    int minute = read_in_range(0, 59);
    if (minute < 0) {
        puts("No time given.");
        return 1;
    }

    print_12_hour(hour, minute);
    return 0;
}
```

Three runs:

    Hour (0 to 23): 15
    Minute (0 to 59): 7
    Time: 3:07 PM

    Hour (0 to 23): 24
    Enter a number from 0 to 23: abc
    Enter a number from 0 to 23: 0
    Minute (0 to 59): 30
    Time: 12:30 AM

    Hour (0 to 23): 12
    Minute (0 to 59): 
    No time given.

In the last run the input ended (Ctrl+D) at the minute question.

`print_12_hour` keeps `hour` unchanged and puts the converted value in a
new variable, `shown`. AM or PM is decided from the original hour, so
the order of the two steps does not matter.

**Common mistakes.**

- Checking `hour < 1` after reading. That was the "no input" test for a
  range starting at 1. Here 0 is a valid hour, and the "no input" value
  is `-1`, so the test is `hour < 0`.
- Changing `hour` to 12-hour form first and then deciding AM or PM from
  it. After `hour = hour % 12`, 15 has become 3, and the time is printed
  as `3:07 AM`.
- Printing the minute with `%d`. 7 minutes appear as `3:7 PM`.
- Writing `if (hour > 12)` for PM. Hour 12 is noon, which is PM.

## Done?

You can now write your own functions with parameters and return values,
declare them with prototypes, return early from loops, and you know that
every argument is passed as a copy. The next chapter, **Arrays**, stores
many values of the same type under one name, and shows how to pass them
to functions.
