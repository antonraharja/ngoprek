# 16. if, else and switch — Homework solutions

The `.c` solution files are in `exercises/16/homework/solutions/`.

## Problem 1 — Even or odd

**Problem.** Read a whole number; say whether it is even or odd, or that
it is not a number.

**How to think about it.** Two decisions, in order. First: did the line
hold a number at all? `sscanf` answers that with its return value, so
the call goes straight into the condition. Second: is the number even?
A number is even when `n % 2` is `0`. Test for `0`, not for `1`: for a
negative odd number such as `-3`, `n % 2` is `-1` (Chapter 12), so a
test for `== 1` would call it even.

**Worked solution.**

```c
// Homework 16, problem 1 -- solution.
//
// sscanf returns how many values it filled. Anything other than 1
// means the line held no number at the start. For a negative odd
// number, n % 2 is -1, not 1, so the test asks whether it is 0.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int n = 0;

    printf("Whole number: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d", &n) != 1) {
        puts("That is not a whole number.");
    } else if (n % 2 == 0) {
        printf("%d is even.\n", n);
    } else {
        printf("%d is odd.\n", n);
    }
    return 0;
}
```

    Whole number: 14
    14 is even.

    Whole number: -3
    -3 is odd.

    Whole number: abc
    That is not a whole number.

**Common mistakes.**

- `if (n % 2 == 1)` for odd, with even in the `else`. `-3` then prints
  `-3 is even.`
- `if (n % 2 = 0)`. GCC stops with `lvalue required as left operand of
  assignment`: `n % 2` is a value, not a variable, so nothing can be
  assigned to it.
- Using `atoi` and no check. `abc` then prints `0 is even.`

## Problem 2 — Level gate

**Problem.** Four combinations of level and key, four messages, using
only `if` and `else`.

**How to think about it.** Draw it as two questions. First: is the level
high enough? Then, on each side of that answer, ask about the key. That
gives an `if` inside each block of the outer `if`, and each of the four
paths ends in one `puts`. A `bool` holds true or false already, so
`if (has_key)` needs no comparison. Chapter 17 writes the same decision
with `&&`, in fewer lines.

**Worked solution.**

```c
// Homework 16, problem 2 -- solution.
//
// The outer if splits on the level, the inner ifs split on the key.
// Each of the four combinations ends in exactly one puts.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int level = 12;
    bool has_key = false;

    if (level >= 10) {
        if (has_key) {
            puts("You can enter the dungeon.");
        } else {
            puts("Missing the key.");
        }
    } else {
        if (has_key) {
            puts("Level too low.");
        } else {
            puts("Level too low and missing the key.");
        }
    }
    return 0;
}
```

With `level = 12` and `has_key = false`, the output is:

    Missing the key.

**Common mistakes.**

- Testing only `level >= 10` and then `has_key` in two separate `if`
  statements. A low level without a key then prints two lines instead
  of one.
- Testing `level > 10`. Level 10 is then too low, although the task says
  "at least 10".
- Writing `if (has_key == true)`. It works, but it compares a yes/no
  answer with yes; `if (has_key)` says the same.

## Problem 3 — Grade with switch

**Problem.** Check the range, then choose the grade with a `switch` on
`score / 10`.

**How to think about it.** A `switch` needs constants, not ranges such
as "80 to 89". Integer division turns each range of ten into one number:
every score from 80 to 89 gives `8`. After the range check only 0 to 10
are possible. `100 / 10` is `10`, which is also an A, so `case 10:` and
`case 9:` are stacked over the same lines. Everything below 6 is an F,
which is the `default`.

The range check has two conditions that print the same message. Here it
is two branches of the chain; Chapter 17 joins them into one with `||`.

**Worked solution.**

```c
// Homework 16, problem 3 -- solution.
//
// Integer division drops the last digit: 73 / 10 is 7. That leaves
// eleven possible values, 0 to 10, which a switch can list. 100 / 10
// is 10, so case 10 shares the A with case 9. The range check comes
// first, so -5 or 250 never reach the switch.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Score: ");
    fgets(line, sizeof line, stdin);
    int score = atoi(line);

    if (score < 0) {
        puts("Score must be from 0 to 100.");
    } else if (score > 100) {
        puts("Score must be from 0 to 100.");
    } else {
        switch (score / 10) {
        case 10:
        case 9:
            puts("Grade: A");
            break;
        case 8:
            puts("Grade: B");
            break;
        case 7:
            puts("Grade: C");
            break;
        case 6:
            puts("Grade: D");
            break;
        default:
            puts("Grade: F");
            break;
        }
    }
    return 0;
}
```

    Score: 73
    Grade: C

    Score: 100
    Grade: A

    Score: 101
    Score must be from 0 to 100.

**Common mistakes.**

- Forgetting `case 10:`. A score of 100 then falls to `default` and
  gets an F.
- Leaving out a `break`. GCC warns `this statement may fall through`,
  and an A also prints `Grade: B`.
- Writing `case score >= 90:`. A case needs a constant; GCC stops with
  `case label does not reduce to an integer constant`.
- Skipping the range check. A score of `250` gives `25`, which lands in
  `default` and prints an F.

## Problem 4 — Fix the shop

**Problem.** Four warnings, three kinds of mistake; fix them so the shop
sells.

**How to think about it.** Compile first and take the warnings one by
one, top to bottom:

    exercises/16/homework/04-fix-the-shop.c:33:14: warning: comparison with string literal results in unspecified behavior [-Waddress]
    exercises/16/homework/04-fix-the-shop.c:35:21: warning: comparison with string literal results in unspecified behavior [-Waddress]
    exercises/16/homework/04-fix-the-shop.c:39:9: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
    exercises/16/homework/04-fix-the-shop.c:45:13: warning: this statement may fall through [-Wimplicit-fallthrough=]

1. Lines 33 and 35 compare `item` with `==`. That compares places in
   memory, never the text, so `price` stays 0. Use `strcmp(...) == 0`.
2. Line 39 assigns 0 to `price` instead of comparing. The assignment's
   value is 0, so the condition is always false: the shop never says
   "Not for sale", and it prints `Price: 0` for every item.
3. Line 45 is the coins case, which has no `break`. Paying with coins
   would also print `Paid with gems.`

Before the fix, `sword` and `g` print:

    Price: 0
    Paid with gems.

**Worked solution.**

```c
// Homework 16, problem 4 -- solution.
//
// Three fixes: strcmp(...) == 0 compares the text of two strings,
// == compares instead of = assigning, and a break ends case 'c'
// so it does not run on into case 'g'.

#include <stdio.h>
#include <string.h>

int main(void) {
    char item[50] = "";
    char line[50] = "";
    int price = 0;

    printf("Item (potion, sword): ");
    fgets(item, sizeof item, stdin);
    item[strcspn(item, "\n")] = '\0';

    printf("Pay with (c)oins or (g)ems: ");
    fgets(line, sizeof line, stdin);
    char method = line[0];

    if (strcmp(item, "potion") == 0) {
        price = 5;
    } else if (strcmp(item, "sword") == 0) {
        price = 15;
    }

    if (price == 0) {
        puts("Not for sale.");
    } else {
        printf("Price: %d\n", price);
        switch (method) {
        case 'c':
            puts("Paid with coins.");
            break;
        case 'g':
            puts("Paid with gems.");
            break;
        default:
            puts("Unknown payment.");
            break;
        }
    }
    return 0;
}
```

    Item (potion, sword): potion
    Pay with (c)oins or (g)ems: c
    Price: 5
    Paid with coins.

**Common mistakes.**

- Writing `if (strcmp(item, "potion"))` without `== 0`. `strcmp` gives
  0 for equal strings, and 0 is false, so this condition is true for
  every item *except* `potion`.
- Silencing the second warning with `if ((price = 0))`. The warning
  goes away, the bug stays.
- Removing the `strcspn` line. `item` then holds `"sword\n"` and nothing
  is for sale.

## Challenge — Calculator

**Problem.** Read `a op b` from one line, check it, compute with a
`switch`, refuse division by zero.

**How to think about it.** Three steps, each depending on the one
before:

1. Did `sscanf` fill all three? If not, nothing else makes sense.
2. Which operator? A `char` is a whole number, so `switch` works. Each
   operator gets a case, and anything else goes to `default`.
3. Inside the `/` and `%` cases only: is `b` zero? An `if` inside a
   `case` is fine; the `break` comes after the whole `if`/`else`.

In the format `"%d %c %d"`, the space before `%c` matters. `%d` skips
spaces by itself, `%c` does not: it would take the space as the
operator. The space in the format skips any spaces first, so `12 / 4`
and `12/4` both work. To print a `%` sign, the format string needs
`%%`.

**Worked solution.**

```c
// Homework 16, challenge -- solution.
//
// One sscanf takes all three parts. The space before %c in the
// format skips any spaces before the operator. The switch picks the
// operation; inside the / and % cases an if checks the divisor first,
// because dividing an int by zero stops the program.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int a = 0;
    int b = 0;
    char op = ' ';

    printf("Calculation: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d %c %d", &a, &op, &b) != 3) {
        puts("Type a number, an operator and a number, such as 12 / 4.");
    } else {
        switch (op) {
        case '+':
            printf("%d + %d = %d\n", a, b, a + b);
            break;
        case '-':
            printf("%d - %d = %d\n", a, b, a - b);
            break;
        case '*':
            printf("%d * %d = %d\n", a, b, a * b);
            break;
        case '/':
            if (b == 0) {
                puts("Cannot divide by zero.");
            } else {
                printf("%d / %d = %d\n", a, b, a / b);
            }
            break;
        case '%':
            if (b == 0) {
                puts("Cannot divide by zero.");
            } else {
                printf("%d %% %d = %d\n", a, b, a % b);
            }
            break;
        default:
            printf("Unknown operator '%c'.\n", op);
            break;
        }
    }
    return 0;
}
```

    Calculation: 12 / 4
    12 / 4 = 3

    Calculation: 5 * -2
    5 * -2 = -10

    Calculation: 7 % 0
    Cannot divide by zero.

    Calculation: 3 ^ 2
    Unknown operator '^'.

    Calculation: abc
    Type a number, an operator and a number, such as 12 / 4.

**Common mistakes.**

- `"%d%c%d"` without the spaces. `12 / 4` then reads the space as the
  operator, and the `/` stops the second `%d`: `sscanf` returns 2.
- Checking `b == 0` before the `switch`, for every operator. `5 + 0`
  is then refused, although it is a fine sum.
- `case "+":` in double quotes. That is a string, not a `char`; GCC
  stops with `pointers are not permitted as case values`.
- `printf("%d % %d = %d\n", ...)` with a single `%`. GCC warns
  `conversion lacks type at end of format`, and the output is wrong.

## Done?

Move on to [Chapter 17 — Boolean logic in depth](17-boolean-logic.html),
which joins conditions with `&&`, `||` and `!`.
