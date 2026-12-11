# 16. if, else and switch

So far, programs ran the same lines every time. This chapter adds a
**condition**: a question whose answer is true or false. The answer
decides which lines run. Chapter 03 drew this as a diamond in a
flowchart; here it becomes C. As before, short examples show only the
lines that go inside `main`.

## Comparing values

Conditions are built from comparison operators. Each compares two
values.

| Operator | Meaning                  |
|----------|--------------------------|
| `==`     | equal to                 |
| `!=`     | not equal to             |
| `<`      | less than                |
| `>`      | greater than             |
| `<=`     | less than or equal to    |
| `>=`     | greater than or equal to |

A comparison gives an `int`: `1` when it is true and `0` when it is
false. This is `exercises/16/01-compare.c`:

```c
int a = 7;
int b = 8;

printf("7 == 7: %d\n", a == 7);
printf("7 == 8: %d\n", a == b);
printf("7 != 8: %d\n", a != b);
printf("7 <  8: %d\n", a < b);
printf("7 >  8: %d\n", a > b);
printf("7 <= 7: %d\n", a <= 7);
printf("7 >= 8: %d\n", a >= b);
printf("'a' == 'A': %d\n", 'a' == 'A');
```

Output:

    7 == 7: 1
    7 == 8: 0
    7 != 8: 1
    7 <  8: 1
    7 >  8: 0
    7 <= 7: 1
    7 >= 8: 0
    'a' == 'A': 0

A `char` is a small number (Chapter 13), so comparing two characters
compares their codes. `'a'` is 97 and `'A'` is 65, so they are not
equal. Chapter 17 looks closer at the `1` and `0`.

## The `if` statement

`if` runs a block of code only when its condition is true.

```c
int age = 16;

if (age >= 18) {
    puts("You can vote.");
}
```

Read it left to right: *if the age is at least 18, print the message*.
Here `age` is 16, so the program prints nothing.

The shape:

- The condition goes in **parentheses**. They are required: `if age >=
  18 {` stops with `expected '(' before 'age'`.
- The **braces** `{ }` hold the lines that run when the condition is
  true. This is called a *block*. There is no `;` after `)` or after the
  closing `}`.
- The body is indented by 4 spaces, the same as the body of `main`.

### Always write the braces

C lets you leave the braces out when the body is a single line. Then
`if` controls exactly one statement, the one right after it, whatever
the indentation suggests. `exercises/16/04-missing-braces.c` shows the
trap:

```c
int gold = 5;

if (gold >= 10)
    puts("You buy a sword.");
    puts("Your gold goes down by 10.");

printf("Gold: %d\n", gold);
```

The second `puts` looks as if it belongs to the `if`. It does not. GCC
notices the indentation and warns:

    exercises/16/04-missing-braces.c: In function 'main':
    exercises/16/04-missing-braces.c:13:5: warning: this 'if' clause does not guard... [-Wmisleading-indentation]
       13 |     if (gold >= 10)
          |     ^~
    exercises/16/04-missing-braces.c:15:9: note: ...this statement, but the latter is misleadingly indented as if it were guarded by the 'if'
       15 |         puts("Your gold goes down by 10.");
          |         ^~~~

The output shows the bug: no sword, but the message about paying for it.

    Your gold goes down by 10.
    Gold: 5

This book writes the braces every time, even around one line. A second
line added later then lands inside the block, where it was meant to go.

::: try-this
Open `exercises/16/04-missing-braces.c`, compile it and read the
warning. Add `{` after the condition and `}` after the second `puts`.
Compile and run it again. Then change `gold` to `15`.
:::

## `else` for the other case

`else` runs when the condition is false. Together with `if`, exactly
one of the two blocks runs:

```c
int age = 16;

if (age >= 18) {
    puts("You can vote.");
} else {
    puts("Not old enough to vote yet.");
}
```

Output:

    Not old enough to vote yet.

`} else {` on one line is the style of this book. C also accepts `else`
on the line below the `}`.

## `else if` for chains

For more than two cases, chain them with `else if`. C tests each
condition in order and runs the block of the first one that is true.
The rest are skipped. This is `exercises/16/02-grade.c`:

```c
char line[50] = "";

printf("Score: ");
fgets(line, sizeof line, stdin);
int score = atoi(line);

if (score >= 90) {
    puts("Grade: A");
} else if (score >= 80) {
    puts("Grade: B");
} else if (score >= 70) {
    puts("Grade: C");
} else if (score >= 60) {
    puts("Grade: D");
} else {
    puts("Grade: F");
}
```

    Score: 73
    Grade: C

73 is not `>= 90` and not `>= 80`, but it is `>= 70`, so the third block
runs and the chain ends there. `73 >= 60` is also true, but it is never
tested.

Order matters. With `score >= 60` on top, every passing score would get
a `D`, and nobody would see A, B or C.

::: try-this
Run `exercises/16/02-grade.c` with scores right at the boundaries: 60,
70, 80, 90, and also 59 and 100. Check that `>=` includes the boundary.
:::

## A variable made inside a block

A variable declared inside a block exists only until that block's
closing `}`. This looks fine, but does not compile:

```c
int score = 73;
if (score >= 60) {
    int bonus = 10;
}
printf("Bonus: %d\n", bonus);
```

GCC reports two problems: `warning: unused variable 'bonus'` inside the
block, and `error: 'bonus' undeclared (first use in this function)` at
the `printf`. The `bonus` inside the braces is gone by the time the
`printf` runs. Declare the variable *before* the `if`, with a starting
value, and only assign to it inside:

```c
int score = 73;
int bonus = 0;
if (score >= 60) {
    bonus = 10;
}
printf("Bonus: %d\n", bonus);   // Bonus: 10
```

Chapter 24 covers this rule, called *scope*, in full.

## `=` is not `==`

The equality operator is `==`, two equals signs. A single `=` is
assignment: it changes the variable. In C, an assignment inside a
condition is allowed, so this mistake compiles.
`exercises/16/03-assign-or-compare.c`:

```c
int lives = 3;

if (lives = 0) {
    puts("Game over.");
} else {
    puts("Keep playing.");
}
printf("Lives left: %d\n", lives);
```

GCC warns:

    exercises/16/03-assign-or-compare.c: In function 'main':
    exercises/16/03-assign-or-compare.c:13:9: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
       13 |     if (lives = 0) {
          |         ^~~~~

And the program prints:

    Keep playing.
    Lives left: 0

`lives = 0` sets `lives` to 0, and the value of the whole assignment is
that 0, which counts as false. So the player lost all lives without the
game noticing. With `lives = 1` instead, the condition would always be
true.

"Suggest parentheses" means: if you really want an assignment here,
write `if ((lives = 0))` to say so. In this book that is never the
intent. When you see this warning, you meant `==`.

::: try-this
Compile `exercises/16/03-assign-or-compare.c`, read the warning and run
it. Change `=` to `==`, then run it with `lives` set to `3` and to `0`.
:::

## Comparing `double` values

Chapter 12 showed that a `double` holds most decimals only
approximately. `==` compares every bit, so two values that should be
equal can come out different. `exercises/16/05-compare-doubles.c`:

```c
const double TOLERANCE = 0.000001;
double total = 0.1 + 0.2;

if (total == 0.3) {
    puts("== says: equal");
} else {
    puts("== says: not equal");
}

if (fabs(total - 0.3) < TOLERANCE) {
    puts("tolerance says: equal");
} else {
    puts("tolerance says: not equal");
}
```

Output:

    == says: not equal
    tolerance says: equal

The second test asks whether the two values are *close enough*: `fabs`
from `<math.h>` (Chapter 12) gives the distance between them without its
sign, and the test checks that the distance is below a small limit. How
small depends on the program; for money in euros, half a cent
(`0.005`) is a sensible choice. The file uses `<math.h>`, so its Compile
line ends with `-lm`.

`<`, `>`, `<=` and `>=` on doubles are fine, as long as an answer right
at the boundary does not matter much. `==` and `!=` on doubles need the
tolerance.

## Comparing strings: `strcmp`

`==` on two `char` arrays does not compare the text. It compares the
places in memory where the arrays are kept, which are always different.
GCC warns about both forms:

- `if (answer == "swordfish")` gives `comparison with string literal
  results in unspecified behavior [-Waddress]`
- `if (answer == other)`, with two arrays, gives `comparison between two
  arrays [-Warray-compare]`

Use `strcmp` from Chapter 14. It gives 0 when the strings are equal, so
the test is `strcmp(...) == 0`. This is
`exercises/16/06-compare-strings.c`:

```c
char answer[50] = "";

printf("Password: ");
fgets(answer, sizeof answer, stdin);
answer[strcspn(answer, "\n")] = '\0';

if (strcmp(answer, "swordfish") == 0) {
    puts("Welcome in.");
} else {
    puts("Wrong password.");
}
```

    Password: swordfish
    Welcome in.

    Password: Swordfish
    Wrong password.

The `strcspn` line matters here. Without it, `answer` holds
`"swordfish\n"`, which is not equal to `"swordfish"`, and even the right
password is refused.

`strcmp(a, b) != 0` means the strings differ. `strcmp(a, b) < 0` means
`a` comes first by character code; only the sign is promised, so never
test for `== -1`.

::: note
Chapter 14 said that `snprintf` returns the length the text wanted, and
that a result equal to or larger than the size means the text was cut.
Now the program can check it:

```c
int wanted = snprintf(tag, sizeof(tag), "%s", name);
if (wanted >= (int)sizeof(tag)) {
    puts("The name was cut.");
}
```

The `(int)` cast is needed because `sizeof` gives an unsigned type, a
whole number that cannot be negative. Without the cast, GCC warns
`comparison of integer expressions of different signedness`.
:::

## Checking input

Chapter 15 ended with a promise: `scanf` and `sscanf` return how many
values they filled, and an `if` can check that number. Chapter 12 made
another: dividing an `int` by zero stops the program, so check the
divisor first. `exercises/16/07-divide.c` does both:

```c
char line[50] = "";
int total = 0;
int people = 0;

printf("Coins and people: ");
fgets(line, sizeof line, stdin);

if (sscanf(line, "%d %d", &total, &people) != 2) {
    puts("Please type two whole numbers, such as 17 5.");
} else if (people == 0) {
    puts("Nobody to share with.");
} else {
    printf("Each gets %d, %d left over.\n", total / people, total % people);
}
```

    Coins and people: 17 5
    Each gets 3, 2 left over.

    Coins and people: 17
    Please type two whole numbers, such as 17 5.

    Coins and people: 17 0
    Nobody to share with.

Read the chain in order:

1. `sscanf` runs as part of the condition. It fills `total` and
   `people` and returns how many it filled. Anything but `2` means the
   line was not what the program asked for. (For an empty line it
   returns `-1`, called `EOF`; that is not `2` either.)
2. Only when both numbers are there does the chain reach `people == 0`.
3. Only when `people` is not zero does the division run.

The order makes each test safe: the division is never reached with a
zero, and `people` is never checked when it was not read.

`atoi` cannot report a problem this way: it returns `0` for `abc` and
for `0` alike. When the difference matters, read the number with
`sscanf(line, "%d", &n)` and check that it returns `1`. Chapter 38 shows
`strtol`, which reports even more.

::: try-this
Run `exercises/16/07-divide.c` and type `abc`, then `17 x`, then
`17 0`. Then remove the `else if (people == 0)` block, compile, and
type `17 0` again. The program stops at the division without printing
the result line, and the shell reports `Floating point exception`
(possibly followed by `(core dumped)`). Despite the name, this is the
message for an integer division by zero. Put the block back.
:::

## `switch` for one value and many cases

When a chain compares one value with several constants, `switch` says
it more directly. This is `exercises/16/08-switch.c`:

```c
char line[50] = "";

puts("n) New game");
puts("l) Load game");
puts("q) Quit");
printf("Choice: ");
fgets(line, sizeof line, stdin);
char choice = line[0];

switch (choice) {
case 'n':
case 'N':
    puts("Starting a new game.");
    break;
case 'l':
case 'L':
    puts("Loading.");
    break;
case 'q':
case 'Q':
    puts("Goodbye.");
    break;
case '\n':
    puts("Nothing chosen.");
    break;
default:
    printf("No option '%c'.\n", choice);
    break;
}
```

    n) New game
    l) Load game
    q) Quit
    Choice: L
    Loading.

`line[0]` is the first character the user typed. If they pressed Enter
without typing, it is the `'\n'` that `fgets` keeps, which is why that
case is in the list.

How it works:

- `switch (choice)` takes the value once. Each `case` names one constant
  value, followed by a colon.
- The program jumps to the `case` that matches and runs the lines from
  there **until it reaches `break`**. `break` jumps out of the `switch`,
  to the line after its closing `}`.
- Several `case` labels in a row share the lines that follow them. `'n'`
  and `'N'` both start a new game.
- `default` runs when no case matches. It is optional, but write it:
  it is where unexpected input ends up. The `break` after it is not
  needed, as nothing follows, but writing it keeps every case the same
  shape.
- The `case` lines sit at the same indentation as `switch`, and the
  lines under them are indented once more.

`switch` works only on whole-number types: `int`, `char`, `long long`.
A `double` or a string stops with `switch quantity not an integer`. The
`case` values must be written-out constants, such as `3` or `'n'`. A
`const` variable is not enough in C: `case TOP:` stops with `case label
does not reduce to an integer constant`. For strings, use an `else if`
chain with `strcmp`.

### Fallthrough: a forgotten `break`

Without `break`, the program does not stop at the next `case`. It
*falls through* and runs the lines of the next case too.
`exercises/16/09-fallthrough.c` forgets one:

```c
switch (place) {
case 1:
    puts("Gold");
case 2:
    puts("Silver");
    break;
case 3:
    puts("Bronze");
    break;
default:
    puts("No medal");
    break;
}
```

`-Wextra` turns on a warning for this:

    exercises/16/09-fallthrough.c: In function 'main':
    exercises/16/09-fallthrough.c:20:9: warning: this statement may fall through [-Wimplicit-fallthrough=]
       20 |         puts("Gold");
          |         ^~~~~~~~~~~~
    exercises/16/09-fallthrough.c:21:5: note: here
       21 |     case 2:
          |     ^~~~

The winner gets two medals:

    Medal place (1-3): 1
    Gold
    Silver

The warning fires only when a case has lines of its own and then runs
into the next one. Labels stacked with nothing between them, like
`case 'n':` and `case 'N':` above, are not warned about: sharing lines is
clearly the intent there. This book never falls through on purpose
otherwise. Every case ends with `break`.

::: try-this
Compile `exercises/16/09-fallthrough.c`, read the warning, and run it
with `1`, `2` and `7`. Add the missing `break` and run it with `1`
again.
:::

## Homework

Homework files are in `exercises/16/homework/`. Problems 1, 3 and the
Challenge compile, run and print a placeholder line, which you replace
with your own code. Problem 2 prints its two values and a placeholder.
Problem 4 compiles with warnings on purpose.

::: homework
### Problem 1 — Even or odd

Open `exercises/16/homework/01-even-or-odd.c`. Prompt for a whole
number, read the line with `fgets` and take the number out with
`sscanf`. If `sscanf` did not find a number, print `That is not a whole
number.` Otherwise print, for example, `14 is even.` or `-3 is odd.`
Try a negative odd number.

### Problem 2 — Level gate

Open `exercises/16/homework/02-level-gate.c`. Two variables sit at the
top: `level` (an `int`) and `has_key` (a `bool`). Print
`You can enter the dungeon.` only when the level is at least 10 **and**
the player has the key. Otherwise print exactly one of:

- `Level too low.` (the level alone is the problem),
- `Missing the key.` (the level is fine but the key is missing),
- `Level too low and missing the key.` (both).

Use only `if` and `else`; an `if` may sit inside another one's block. A
`bool` can be the whole condition: `if (has_key)`. Change the two
values and run all four combinations.

### Problem 3 — Grade with switch

Open `exercises/16/homework/03-grade-switch.c`. Read a score. If it is
below 0 or above 100, print `Score must be from 0 to 100.` Otherwise
print the grade with the cutoffs from this chapter, but choose it with a
`switch` on `score / 10` instead of an `if` chain. Integer division
helps: `73 / 10` is `7`.

### Problem 4 — Fix the shop

Open `exercises/16/homework/04-fix-the-shop.c`. It compiles with four
warnings and never sells anything. Fix it so that it compiles without
warnings and:

    Item (potion, sword): sword
    Pay with (c)oins or (g)ems: g
    Price: 15
    Paid with gems.

The file's top comment lists two more inputs to check.

### Challenge — Calculator

Open `exercises/16/homework/05-calculator.c`. Read a calculation such
as `12 / 4` from one line with `sscanf(line, "%d %c %d", ...)`. Check
that all three parts were found, then use a `switch` on the operator to
handle `+`, `-`, `*`, `/` and `%`. Refuse to divide by zero, and report
an unknown operator:

    Calculation: 12 / 4
    12 / 4 = 3

    Calculation: 7 % 0
    Cannot divide by zero.

    Calculation: 3 ^ 2
    Unknown operator '^'.
:::

Stuck or finished? Open the
[homework solutions page](16-if-else-switch-solutions.html).
