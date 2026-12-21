# 09. Decisions

A program becomes interesting when it does different things in different
situations. A ticket machine charges a child less than an adult. A game
says "too high" or "too low". A calculator refuses to divide by zero.
Each of these is a **decision**: the program looks at a value and picks
one of several paths. In C++ the main tool for that is `if`.

So far every program in this book ran from the first line of `main` to
the last, in order. With `if`, some lines run and others are skipped,
depending on the data. That makes testing more important: a program can
work for one input and be wrong for another, so you have to try inputs
that take each path.

The chapter has many small rules. The ones the rest of the book uses
are: an `if`, `else if`, `else` chain and testing its edges, the
comparison operators, `&&`, `||` and `!` with short-circuit evaluation,
`switch` with `break`, and the conditional operator. The `if` with its
own variable comes back in Chapter 21. Three parts only add detail: the
note on comparing two string literals, the paragraph on `if (count)`,
and the section "A variable inside a case". They are marked; skip them
on a first reading if the chapter feels like a lot. The homework does
not need them.

## if, else if, else

From `exercises/09/01-ticket.cpp`:

```cpp
if (age < 0) {
    std::cout << "That is not an age.\n";
} else if (age < 12) {
    std::cout << "Child ticket: 20000\n";
} else {
    std::cout << "Adult ticket: 40000\n";
}
```

Input:

```text
9
```

Output:

    Age: 9
    Child ticket: 20000

The conditions are checked from top to bottom. The first one that is
true wins, its block runs, and the rest is skipped. `else` catches
everything that is left. You can have as many `else if` parts as you
like, and `else` is optional.

Because the order counts, `age < 12` does not need to say "and not below
0". That case was already handled. When the program reaches the
`else if`, it already knows that `age < 0` was false.

A chain like this always runs exactly one block, or none if there is no
`else`. That is what makes it different from several separate `if`s,
which are each checked on their own. The solutions page of this chapter
shows what goes wrong when the `else` is left out.

### Test the edges

A decision has edges: the values where the answer changes. For the
ticket program those are 0 and 12. Most mistakes sit right at an edge,
for example `<` where `<=` was meant. So test the edge itself and the
value next to it:

Input:

```text
12
```

Output:

    Age: 12
    Adult ticket: 40000

| Input | Expected | Why test it |
|---|---|---|
| -3 | not an age | the first branch |
| 0 | child | the lowest valid age, an edge |
| 11 | child | the last child age |
| 12 | adult | the first adult age, an edge |
| 40 | adult | an ordinary value |

There is one more input worth trying, which the program does not
handle well:

Input:

```text
abc
```

Output:

    Age: abc
    Child ticket: 20000

The read failed, so `std::cin` stored 0 in `age`, and 0 is a child.
Chapter 8 showed why a failed read is a problem. Chapter 10 shows how to
ask again until the input is a number.

### Always write the braces

Always write the braces, even around a single statement. Without them,
only the first statement belongs to the `if`, whatever the indentation
suggests. The compiler does not read indentation. Here is a program
where the indentation lies, from `exercises/09/06-misleading-indent.cpp`:

```cpp
int age = 30;

if (age < 12)
    std::cout << "Child ticket: 20000\n";
    std::cout << "Children must come with a parent.\n";

std::cout << "Enjoy the show.\n";
```

    Children must come with a parent.
    Enjoy the show.

The age is 30, yet the second line printed. Only the first `std::cout`
belongs to the `if`. The second one is an ordinary statement that runs
every time. With `-Wall`, g++ notices that the indentation does not
match what the code does:

    exercises/09/06-misleading-indent.cpp: In function ‘int main()’:
    exercises/09/06-misleading-indent.cpp:12:5: warning: this ‘if’ clause does not guard... [-Wmisleading-indentation]
       12 |     if (age < 12)
          |     ^~
    exercises/09/06-misleading-indent.cpp:14:9: note: ...this statement, but the latter is misleadingly indented as if it were guarded by the ‘if’
       14 |         std::cout << "Children must come with a parent.\n";
          |         ^~~

The warning and its note read as one sentence: the `if` "does not
guard" the statement on line 14. That line is not protected by the
`if`, even though its indentation says it is. With braces there is no question
about where the block ends, and adding a line later cannot break it.

## Comparing

| Operator | Meaning |
|---|---|
| `==` | equal to |
| `!=` | not equal to |
| `<` `>` | less than, greater than |
| `<=` `>=` | at most, at least |

A comparison gives a `bool`: `true` or `false`. You can store it in a
variable like any other value, and the `if` only looks at whether it is
true. These two are the same:

```cpp
if (age < 12) { ... }

bool child = age < 12;
if (child) { ... }
```

### Comparing text

Comparisons work on strings too, when at least one side is a
`std::string`. `<` then means "comes earlier in a dictionary", checked
one character at a time from the left. From
`exercises/09/08-compare-text.cpp`:

```cpp
std::string fruit = "apple";

std::cout << std::boolalpha;
std::cout << "apple < banana:  " << (fruit < "banana") << "\n";
std::cout << "apple < apricot: " << (fruit < "apricot") << "\n";
std::cout << "apple < Banana:  " << (fruit < "Banana") << "\n";
std::cout << "app < apple:     " << (std::string("app") < fruit) << "\n";
std::cout << "10 < 9 as text:  " << (std::string("10") < "9") << "\n";
std::cout << "'B' < 'a':       " << ('B' < 'a') << "\n";
std::cout << "apple == Apple:  " << (fruit == "Apple") << "\n";
```

    apple < banana:  true
    apple < apricot: true
    apple < Banana:  false
    app < apple:     true
    10 < 9 as text:  true
    'B' < 'a':       true
    apple == Apple:  false

`fruit` is a `std::string`, so the lines with `fruit` compare text. The
`app` and `10` lines have no variable. `std::string("app")` makes a
`std::string` from the literal on the spot: a value without a name,
which is gone at the end of the line. Without it, both sides would be
string literals, and the note below shows why that does not work.

- `apple` and `apricot` share `ap`. At the third character, `p` comes
  before `r`, so `apple` is smaller.
- `app` is the beginning of `apple`. The shorter one comes first.
- `apple < Banana` is false. Characters are compared by their number,
  and all uppercase letters come before all lowercase ones. `'B'` is 66,
  `'a'` is 97.
- `"10" < "9"` is true. As text, `1` comes before `9`, and the rest
  does not matter. To compare numbers, convert them first with
  `std::stoi` (Chapter 7).
- `==` is exact. `apple` and `Apple` differ.

::: warn
*Detail; you can skip this paragraph on a first reading.*
`"apple" < "banana"` with two string literals and no `std::string`
does not compare the text. It compares where the two literals happen to
be stored in memory. g++ warns about it with `-Wall`, and C++20 marks it
as deprecated. Make one side a `std::string`.
:::

Chapter 6 showed why two `double`s should not be compared with `==`:
`0.1 + 0.2` is not exactly `0.3`. `<` and `>` on `double`s are fine.

### One = or two

One `=` is an assignment, two are a comparison. Mixing them up compiles.
From `exercises/09/05-single-equals.cpp`:

```cpp
int score = 0;
if (score = 10) {
    std::cout << "You win with " << score << "\n";
}
```

g++ warns:

    exercises/09/05-single-equals.cpp: In function ‘int main()’:
    exercises/09/05-single-equals.cpp:11:15: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
       11 |     if (score = 10) {
          |         ~~~~~~^~~~

That program prints `You win with 10` when the score was 0: it stored 10
in `score`, and any number except 0 counts as true. The warning is the
only sign, and you only get it with `-Wall`.

*Detail; you can skip this paragraph on a first reading.* The rule
"any number except 0 is true" is older than `bool`, and C++
keeps it. So `if (count)` means `if (count != 0)`. It is legal, but the
long form says what you mean.

## Combining conditions

From `exercises/09/02-logic.cpp`:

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

Giving a long condition a name, as with `old_enough`, makes the `if`
read like a sentence. Here it reads "old enough and not banned".

All four combinations for `&&` and `||`:

| `a` | `b` | `a && b` | `a \|\| b` |
|---|---|---|---|
| false | false | false | false |
| false | true | false | true |
| true | false | false | true |
| true | true | true | true |

### Which part is done first

`&&` is done before `||`, just as `*` is done before `+`. So
`a || b && c` means `a || (b && c)`. The program above would work
without the parentheses, but writes them anyway. Do the same: when you mix `&&` and
`||`, add parentheses. g++ warns when you leave them out, and the
solutions page of this chapter shows that warning.

`!` is done before everything else, so `!banned && old_enough` means
`(!banned) && old_enough`. To negate a whole comparison, write
`!(age < 12)`, or better, turn the comparison around: `age >= 12`.

### Stopping early

The right side is skipped when the left side already decides. If the
left side of `&&` is false, the answer is false whatever the right side
is, so C++ does not look at it. The same holds for `||` with a true left
side. This is called **short-circuit evaluation**, and it lets the left
side protect the right side. From `exercises/09/09-short-circuit.cpp`:

```cpp
if (count != 0 && total / count > 5) {
    std::cout << "The average is above 5.\n";
} else if (count == 0) {
    std::cout << "No items, so no average.\n";
} else {
    std::cout << "The average is 5 or less.\n";
}
```

Input:

```text
30 0
```

Output:

    Total and count: 30 0
    No items, so no average.

Input:

```text
30 4
```

Output:

    Total and count: 30 4
    The average is above 5.

With a count of 0, `count != 0` is false, so `total / count` is never
calculated. Swap the two sides and the program divides a whole number
by zero. C++ does not define what happens then: on Linux the program
usually stops with `Floating point exception`, but the compiler may also
produce code that does something else. The order of the two sides
matters.

### Ranges

A range needs two comparisons. `0 <= x <= 10` looks right, compiles,
and does not do what it says. From `exercises/09/07-chained-range.cpp`:

```cpp
int x = 50;

if (0 <= x <= 10) {
    std::cout << x << " is from 0 to 10\n";
} else {
    std::cout << x << " is outside 0 to 10\n";
}
```

    50 is from 0 to 10

C++ reads it as `(0 <= x) <= 10`. The first part gives `true`, which
counts as 1, and 1 is less than 10. Any `x` passes. g++ explains both
steps:

    exercises/09/07-chained-range.cpp: In function ‘int main()’:
    exercises/09/07-chained-range.cpp:12:16: warning: comparison of constant ‘10’ with boolean expression is always true [-Wbool-compare]
       12 |     if (0 <= x <= 10) {
          |         ~~~~~~~^~~~~
    exercises/09/07-chained-range.cpp:12:11: warning: comparisons like ‘X<=Y<=Z’ do not have their mathematical meaning [-Wparentheses]
       12 |     if (0 <= x <= 10) {
          |         ~~^~~~

Write `0 <= x && x <= 10`. Putting the smallest value on the left, as
here, makes it look like the number line: 0, then `x`, then 10.

## A variable inside the if

Chapter 7 promised a check for `npos`, the value `find` gives when it
finds nothing. The plain way is to store the position in a variable
first and then test it:

```cpp
auto at_sign = email.find('@');
if (at_sign != std::string::npos) {
    std::cout << "user: " << email.substr(0, at_sign) << "\n";
} else {
    std::cout << "there is no @ in it\n";
}
```

This works, but `at_sign` stays around after the `if`, where it holds a
position that may be `npos` and is easy to use by mistake. C++ can also
create the variable in the `if` itself. Then it only exists inside the
`if` and its `else`. This is the form in
`exercises/09/04-find-checked.cpp`:

```cpp
if (auto at_sign = email.find('@'); at_sign != std::string::npos) {
    std::cout << "user: " << email.substr(0, at_sign) << "\n";
} else {
    std::cout << "there is no @ in it\n";
}
```

Input:

```text
budi.example.com
```

Output:

    Email: budi.example.com
    there is no @ in it

Input:

```text
budi@example.com
```

Output:

    Email: budi@example.com
    user: budi

The part before the `;` creates `at_sign`, and the part after it is the
condition. Both versions print the same. The second one ends the life
of `at_sign` at the closing brace of the `else`. Keeping a variable's life
short is a good habit.

## switch

When one value is compared with a list of fixed values, `switch` is
easier to read than many `else if`s. From `exercises/09/03-switch.cpp`:

```cpp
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

Input:

```text
a
```

Output:

    Move (w/a/s/d): a
    sideways

Input:

```text
x
```

Output:

    Move (w/a/s/d): x
    unknown key

- Each `case` is one value. `default` runs when none matches.
- `break` leaves the `switch`. Without it, the program continues into
  the next case. Here that is used on purpose: `'a'` has no code of its
  own and shares the code of `'d'`.
- It works with whole numbers, `char` and enumerations (Chapter 17), not
  with strings.

A `case` is a jump target. `switch` looks at the value and jumps to the
matching label. From there, the code runs downwards until a `break` or
the end of the `switch`. The labels themselves do not stop anything.

### A missing break

Here is the same program with every `break` taken out. From
`exercises/09/10-fallthrough.cpp`:

```cpp
switch (key) {
case 'w':
    std::cout << "up\n";
case 's':
    std::cout << "down\n";
case 'a':
case 'd':
    std::cout << "sideways\n";
default:
    std::cout << "unknown key\n";
}
```

Input:

```text
w
```

Output:

    Move (w/a/s/d): w
    up
    down
    sideways
    unknown key

The jump went to `case 'w'`, and then everything below it ran. This is
called **fall-through**. It is useful only when several cases have no
code of their own, like `'a'` above. `-Wextra` turns on a warning for
the other kind (shortened):

    exercises/09/10-fallthrough.cpp: In function ‘int main()’:
    exercises/09/10-fallthrough.cpp:16:22: warning: this statement may fall through [-Wimplicit-fallthrough=]
       16 |         std::cout << "up\n";
          |                      ^~~~~~

The warning comes once for each case that falls through into the next
one, three times here, so the full message is longer. The
line number points at the last statement before the next `case`, which
is where the `break` is missing.

### What switch cannot do

`switch` only works on values that are whole numbers inside. A
`std::string` is not:

    exercises/09/11-switch-string.cpp: In function ‘int main()’:
    exercises/09/11-switch-string.cpp:13:13: error: switch quantity not an integer
       13 |     switch (command) {
          |             ^~~~~~~

For strings, use a chain of `if` and `else if` with `==`.

### A variable inside a case

*Detail; you can skip this section on a first reading.*

A variable created in a `case` is a second trap. The case labels are
jump targets, and jumping past the line that gives a variable its
starting value is not allowed. From
`exercises/09/12-case-variable.cpp`:

```cpp
switch (level) {
case 1:
    int bonus = 10;
    std::cout << "bonus " << bonus << "\n";
    break;
case 2:
    std::cout << "no bonus\n";
    break;
}
```

    exercises/09/12-case-variable.cpp: In function ‘int main()’:
    exercises/09/12-case-variable.cpp:17:10: error: jump to case label
       17 |     case 2:
          |          ^
    exercises/09/12-case-variable.cpp:14:13: note:   crosses initialization of ‘int bonus’
       14 |         int bonus = 10;
          |             ^~~~~

The error points at `case 2`, and the note below it says why: the jump
to that label crosses the line that initializes `bonus`. At `case 2`,
`bonus` would still exist, but it was never given its value. The fix is
to give the case its own block with braces, so that `bonus` ends at the
closing brace. From `exercises/09/13-case-braces.cpp`:

```cpp
case 1: {
    int bonus = 10;
    std::cout << "bonus " << bonus << "\n";
    break;
}
```

### switch or if

| Situation | Use |
|---|---|
| One `int`, `char` or enumeration, compared with fixed values | `switch` |
| Ranges, such as `age < 12` | `if` / `else if` |
| Strings | `if` / `else if` |
| Conditions on several variables | `if` / `else if` |

## The conditional operator

For choosing between two values there is a short form:

```cpp
std::string label = score >= 50 ? "pass" : "fail";
```

Read it as "if the score is at least 50 then pass, else fail". The part
before `?` is the condition. The value between `?` and `:` is used when
it is true, the value after `:` when it is false. It is called the
**conditional operator**, or the ternary operator because it has three
parts.

The difference with `if` is that it gives a value, so it can stand
where a value is expected. From `exercises/09/14-plural.cpp`:

```cpp
std::string word = apples == 1 ? "apple" : "apples";
std::cout << "You have " << apples << " " << word << ".\n";

std::cout << "That is " << (apples > 10 ? "a lot" : "not many") << ".\n";
```

Input:

```text
1
```

Output:

    Apples: 1
    You have 1 apple.
    That is not many.

Inside a `std::cout` line, put the whole thing in parentheses, as in the
last line. Without them, C++ does the `<<` before the `?`, and the
line either does not compile or does not mean what you want.

Use it for small choices only. Both values should be of the same kind,
such as two numbers or two pieces of text, and neither should do
anything except be a value. When there is more to
do than pick a value, write an `if`.

::: try-this
Add a senior ticket to `exercises/09/01-ticket.cpp`: 30000 from age 60.
Keep the style of the chain, where each `else if` tests an upper limit
with `<`: add `else if (age < 60)` for the adult ticket, and let the
`else` print the senior ticket. Test 11, 12, 59 and 60. Then move the
`age < 60` branch to the wrong place, directly after `if (age < 0)`, and
test again. Which ages now get the wrong ticket?
:::

::: try-this
In `exercises/09/03-switch.cpp`, the keys only work in lowercase. Make
`W`, `A`, `S` and `D` work too, without copying any `std::cout` line.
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
zero and an unknown operation. Use a `switch` on the operation.

### Challenge — Tic-tac-toe line

Open `exercises/09/homework/04-tic-tac-toe-line.cpp`. It reads one line
of a board, such as `X.X`. Print `X wins` or `O wins` for three equal
marks, `still open` if there is a `.` left, and `nobody` otherwise.
For input that is not three characters of `X`, `O` or `.`, print
`not a valid line`.

`line.find_first_not_of("XO.")` finds the first character that is none
of these three.
:::

Stuck or finished? Open the
[homework solutions page](09-decisions-solutions.html).
