# 09. Decisions

A program becomes interesting when it does different things in different
situations. That is what `if` is for.

## if, else if, else

```cpp
if (age < 0) {
    std::cout << "That is not an age.\n";
} else if (age < 12) {
    std::cout << "Child ticket: 20000\n";
} else {
    std::cout << "Adult ticket: 40000\n";
}
```

    Age: 9
    Child ticket: 20000

The conditions are checked from top to bottom. The first one that is
true wins, its block runs, and the rest is skipped. `else` catches
everything that is left. You can have as many `else if` parts as you
like, and `else` is optional.

Because the order counts, `age < 12` does not need to say "and not below
0". That case was already handled.

Always write the braces, even around a single statement. Without them,
only the first statement belongs to the `if`, whatever the indentation
suggests.

## Comparing

| Operator | Meaning |
|---|---|
| `==` | equal to |
| `!=` | not equal to |
| `<` `>` | less than, greater than |
| `<=` `>=` | at most, at least |

A comparison gives a `bool`. They work on strings too: `"apple" <
"banana"` compares in dictionary order when at least one side is a
`std::string`. Uppercase letters come before all lowercase ones.

One `=` is an assignment, two are a comparison. Mixing them up compiles.
From `exercises/09/05-single-equals.cpp`:

    exercises/09/05-single-equals.cpp: In function ‘int main()’:
    exercises/09/05-single-equals.cpp:11:15: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
       11 |     if (score = 10) {
          |         ~~~~~~^~~~

That program prints `You win with 10` when the score was 0: it stored 10
in `score`, and any number except 0 counts as true. The warning is the
only sign, and you only get it with `-Wall`.

## Combining conditions

```cpp
int age = 15;
bool with_parent = true;
bool banned = false;

bool old_enough = age >= 18 || (age >= 13 && with_parent);

if (old_enough && !banned) {
```

| Operator | Name | True when |
|---|---|---|
| `a && b` | and | both are true |
| `a \|\| b` | or | at least one is true |
| `!a` | not | `a` is false |

- `&&` is done before `||`. Add parentheses anyway when you mix them.
- The right side is skipped when the left side already decides. So
  `count != 0 && total / count > 5` never divides by zero.
- Ranges need two comparisons. `0 <= x <= 10` compiles but does not do
  what it says. Write `0 <= x && x <= 10`.

Giving a long condition a name, as with `old_enough`, makes the `if`
read like a sentence.

## A variable inside the if

A variable can be created in the `if` itself. It only exists inside the
`if` and its `else`:

```cpp
if (auto at = email.find('@'); at != std::string::npos) {
    std::cout << "user: " << email.substr(0, at) << "\n";
} else {
    std::cout << "there is no @ in it\n";
}
```

    Email: budi.example.com
    there is no @ in it

This is the check for `npos` that Chapter 7 promised.

## switch

When one value is compared with a list of fixed values, `switch` is
easier to read than many `else if`s:

```cpp
// Chapter 09 example: choosing between fixed values with switch.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o switch exercises/09/03-switch.cpp
// Run:     ./switch

#include <iostream>

int main() {
    char key = ' ';
    std::cout << "Move (w/a/s/d): ";
    std::cin >> key;

    switch (key) {
    case 'w':
        std::cout << "up\n";
        break;
    case 's':
        std::cout << "down\n";
        break;
    case 'a':
    case 'd':
        std::cout << "sideways\n";
        break;
    default:
        std::cout << "unknown key\n";
        break;
    }
```

- Each `case` is one value. `default` runs when none matches.
- `break` leaves the `switch`. Without it, the program continues into
  the next case. Here that is used on purpose: `'a'` has no code of its
  own and shares the code of `'d'`.
- It works with whole numbers, `char` and enumerations (Chapter 17), not
  with strings.

## The conditional operator

For choosing between two values there is a short form:

```cpp
std::string label = score >= 50 ? "pass" : "fail";
```

Read it as "if the score is at least 50 then pass, else fail". Use it
for small choices only.

::: try-this
Add a senior ticket to `exercises/09/01-ticket.cpp`: 30000 from age 60.
Where must the new `else if` go? Test 11, 12, 59 and 60.
:::

## Homework

::: homework
### Problem 1 — Grade

Open `exercises/09/homework/01-grade.cpp`. Turn a score into a letter:
90 and up is A, 80 and up is B, 70 and up is C, the rest is D. Scores
below 0 or above 100 are not valid.

### Problem 2 — Leap year

Open `exercises/09/homework/02-leap-year.cpp`. A year is a leap year if
it can be divided by 4. Years that can be divided by 100 are an
exception: they are leap years only if they can also be divided by 400.
Test 2023, 2024, 1900 and 2000.

### Problem 3 — Calculator

Open `exercises/09/homework/03-calculator.cpp`. It reads something like
`7 / 2`. Print the result for `+`, `-`, `*` and `/`. Handle division by
zero and an unknown operation.

### Challenge — Tic-tac-toe line

Open `exercises/09/homework/04-tic-tac-toe-line.cpp`. It reads one line
of a board, such as `X.X`. Print `X wins` or `O wins` for three equal
marks, `still open` if there is a `.` left, and `nobody` otherwise.
Reject input that is not three characters of `X`, `O` or `.`.

`line.find_first_not_of("XO.")` finds the first character that is none
of these three.
:::

Stuck or finished? Open the
[homework solutions page](09-decisions-solutions.html).
