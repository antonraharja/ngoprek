# 10. Loops

A loop repeats a block of code. C++ has two main kinds: `while`, when
you do not know how often, and `for`, when you do.

Without loops, printing the numbers from 1 to 100 takes 100 lines, and a
program that should keep asking until the answer is valid cannot be
written at all. With a loop, a few lines do the work, and the number of
rounds can depend on the data.

## while

From `exercises/10/01-while.cpp`:

```cpp
int count = 3;
while (count > 0) {
    std::cout << count << "\n";
    --count;
}
std::cout << "Lift off\n";
```

    3
    2
    1
    Lift off

The condition is checked before each round. When it is false, the
program continues after the closing brace. If it is false at the start,
the block never runs.

It helps to follow a loop by hand once, writing down the variables
before each check. Such a table is called a **trace**:

| Check | `count` | `count > 0` | What happens |
|---|---|---|---|
| 1 | 3 | true | print 3, `count` becomes 2 |
| 2 | 2 | true | print 2, `count` becomes 1 |
| 3 | 1 | true | print 1, `count` becomes 0 |
| 4 | 0 | false | leave the loop, print `Lift off` |

The condition is checked four times for three rounds. The last check is
the one that ends the loop.

Something inside the loop must move towards the end. Without `--count`,
the condition stays true and the loop never stops. That is an **infinite
loop**. Press **Ctrl + C** in the terminal to stop the program.

::: note
An infinite loop that prints fills the terminal quickly. One that does
not print just seems to hang: the cursor waits and nothing happens. If
a program that should finish in a moment does neither, suspect a loop
whose condition never becomes false, and press Ctrl + C.
:::

## for

Counting loops have a start, a condition and a step. `for` puts all
three on one line. From `exercises/10/02-for.cpp`:

```cpp
for (int i = 1; i <= 5; ++i) {
    std::cout << i << " ";
}
std::cout << "\n";

for (int i = 10; i >= 0; i -= 5) {
    std::cout << i << " ";
}
std::cout << "\n";

std::string word = "code";
for (char letter : word) {
    std::cout << letter << "-";
}
std::cout << "\n";
```

    1 2 3 4 5
    10 5 0
    c-o-d-e-

`for (int i = 1; i <= 5; ++i)` means: start with `i` at 1; before each
round check `i <= 5`; after each round run `++i`. The variable `i`
exists only inside the loop.

A `for` loop is a `while` loop with its three parts collected in one
place. These two do the same:

```cpp
for (int i = 1; i <= 5; ++i) {
    std::cout << i << " ";
}

int i = 1;
while (i <= 5) {
    std::cout << i << " ";
    ++i;
}
```

In the `while` form, the start, the check and the step are spread over
three lines, and the step at the bottom is easy to forget. In the `for`
form you see at once how many rounds there are. The second loop in the
example counts down in steps of 5. Any step works, as long as it moves
towards the end.

The third form, `for (char letter : word)`, is the **range-based for**.
It goes through every element of something, here every character of a
string. Read the colon as "in". Use it whenever you do not need the
position.

::: note
Programmers often count from 0: `for (int i = 0; i < 5; ++i)`. That is
also five rounds, with `i` from 0 to 4, which matches the positions in a
string. Use `<` with the count, or `<=` with the last value.
:::

### The loop variable is gone afterwards

Because `i` is created in the `for` line, it ends with the loop. From
`exercises/10/11-loop-scope.cpp`:

```cpp
for (int i = 0; i < 5; ++i) {
    std::cout << i << " ";
}
std::cout << "\nlast was " << i << "\n";
```

    exercises/10/11-loop-scope.cpp: In function ‘int main()’:
    exercises/10/11-loop-scope.cpp:13:35: error: ‘i’ was not declared in this scope
       13 |     std::cout << "\nlast was " << i << "\n";
          |                                   ^

If you need the value after the loop, create the variable before it and
use the `while` form, or keep a copy in a variable that lives outside.

### A semicolon too many

A `;` directly after the `for (...)` is an empty statement. It becomes
the whole body of the loop, and the block below runs once, after the
loop has finished:

```cpp
int sum = 0;
for (int i = 1; i <= 5; ++i);
{
    sum += 1;
}
std::cout << "sum " << sum << "\n";
```

    sum 1

The loop ran five times and did nothing each time. The sum is 1, not 5.
g++ recognises the pattern from the indentation:

    exercises/10/12-stray-semicolon.cpp: In function ‘int main()’:
    exercises/10/12-stray-semicolon.cpp:11:5: warning: this ‘for’ clause does not guard... [-Wmisleading-indentation]
       11 |     for (int i = 1; i <= 5; ++i);
          |     ^~~
    exercises/10/12-stray-semicolon.cpp:12:5: note: ...this statement, but the latter is misleadingly indented as if it were guarded by the ‘for’
       12 |     {
          |     ^

The same mistake after `while (...)` is worse: the condition never
changes, because the step is in the block that never runs, so the
program hangs.

## Positions in a string

The range-based `for` gives you each character, but not its position.
When you need the position, count it yourself:

```cpp
std::string word = "loop";
for (std::size_t i = 0; i < word.size(); ++i) {
    std::cout << i << ": " << word[i] << "\n";
}
```

    0: l
    1: o
    2: o
    3: p

`word.size()` does not return an `int`. It returns `std::size_t`, the
position type from Chapter 7, which cannot be negative. The loop uses it
for `i` as well. It comes from the header `<cstddef>`, which
`exercises/10/07-positions.cpp` includes. Comparing an `int` with it
gives a warning. From `exercises/10/08-sign-compare.cpp`:

```cpp
for (int i = 0; i < word.size(); ++i) {
    std::cout << word[i];
}
```

    exercises/10/08-sign-compare.cpp: In function ‘int main()’:
    exercises/10/08-sign-compare.cpp:13:23: warning: comparison of integer expressions of different signedness: ‘int’ and ‘std::__cxx11::basic_string<char>::size_type’ {aka ‘long unsigned int’} [-Wsign-compare]
       13 |     for (int i = 0; i < word.size(); ++i) {
          |                     ~~^~~~~~~~~~~~~

The message names the type of `word.size()` the way the library spells
it, `size_type`, and after `aka` ("also known as") the plain type it
stands for, `long unsigned int`. On this system that is what
`std::size_t` is. "signedness" is whether a type can hold negative
numbers. `int` can,
`std::size_t` cannot. Comparing the two is usually harmless for small
positive values, but with a negative `int` it gives the wrong answer,
because the negative value is converted to a huge positive one. Use
`std::size_t` for positions, and the warning goes away.

### Counting down

Going through a string from the back is where `std::size_t` bites. The
obvious loop is wrong. From `exercises/10/09-backwards-wrong.cpp`:

```cpp
for (std::size_t i = word.size() - 1; i >= 0; --i) {
    std::cout << word[i];
}
```

    exercises/10/09-backwards-wrong.cpp: In function ‘int main()’:
    exercises/10/09-backwards-wrong.cpp:14:45: warning: comparison of unsigned expression in ‘>= 0’ is always true [-Wtype-limits]
       14 |     for (std::size_t i = word.size() - 1; i >= 0; --i) {
          |                                           ~~^~~~

A `std::size_t` cannot be below 0, so `i >= 0` is always true. When `i`
is 0 and `--i` runs, it does not become -1. It wraps around to the
largest value the type can hold, about 18 billion billion, and the loop
goes on with a position far outside the string. Do not run this one.

The fix is to let `i` run from the size down to 1, and use `i - 1` as
the position. From `exercises/10/10-backwards.cpp`:

```cpp
std::string word = "stressed";
for (std::size_t i = word.size(); i > 0; --i) {
    std::cout << word[i - 1];
}
std::cout << "\n";
```

    desserts

| `i` | `i > 0` | Prints `word[i - 1]` |
|---|---|---|
| 8 | true | `word[7]`, `d` |
| 7 | true | `word[6]`, `e` |
| ... | ... | ... |
| 1 | true | `word[0]`, `s` |
| 0 | false | leaves the loop |

`i` never has to go below 0, so it never wraps around.

## do-while

A `while` loop checks its condition before each round. There is also
`do { ... } while (condition);`, which checks the condition after each
round, so the block runs at least once. From
`exercises/10/05-do-while.cpp`:

```cpp
int count = 0;

std::cout << "while:\n";
while (count > 0) {
    std::cout << "  count is " << count << "\n";
    --count;
}

std::cout << "do-while:\n";
do {
    std::cout << "  count is " << count << "\n";
    --count;
} while (count > 0);

std::cout << "count is now " << count << "\n";
```

    while:
    do-while:
      count is 0
    count is now -1

With `count` at 0, the `while` loop does not run at all. The `do`-`while`
loop runs once, then checks. Note the `;` after the condition: in a
`do`-`while` it is required.

## while or for

| Situation | Use |
|---|---|
| Every character of a string, position not needed | range-based `for` |
| A known number of rounds, or a counter with a fixed step | `for` |
| Until something happens: valid input, a goal reached, the end of input | `while` |
| At least once, then check | `do`-`while` |

When you are not sure, ask: do I know the number of rounds before the
loop starts? If yes, `for`. If no, `while`.

## break and continue

- `break` leaves the loop immediately.
- `continue` skips the rest of this round and goes to the next.

From `exercises/10/06-break-continue.cpp`:

```cpp
for (int i = 1; i <= 20; ++i) {
    if (i % 3 == 0) {
        continue;
    }
    if (i > 10) {
        break;
    }
    std::cout << i << " ";
}
```

    1 2 4 5 7 8 10

The loop is written for 1 to 20, but it stops early. 3, 6 and 9 are
skipped by `continue`: the rest of the round, including the print, does
not run, but `++i` still does. At 11, `break` ends the loop, so 12 to 20
are never reached. 12 would be skipped anyway, but the loop never gets
that far.

Both make a loop harder to follow when overused. One `break` in a
`while (true)` loop is normal. If a loop has several of them, see
whether the condition at the top can say the same thing.

## Reading until the input ends

`std::cin >> number` can be used as a condition. It is true when the
read worked. From `exercises/10/03-sum-input.cpp`:

```cpp
int sum = 0;
int number = 0;

std::cout << "Numbers, then Ctrl+D:\n";
while (std::cin >> number) {
    sum += number;
}
std::cout << "Sum: " << sum << "\n";
```

Input:

```text
4
10
6
```

Output:

    Numbers, then Ctrl+D:
    4
    10
    6
    Sum: 20

**Ctrl + D** on an empty line tells the program there is no more input.
The loop also ends at the first text that is not a number:

Input:

```text
4 x 10
```

Output:

    Numbers, then Ctrl+D:
    4 x 10
    Sum: 4

The 4 is read, then `x` fails, and the loop ends with a sum of 4. The
10 after it is never read. For this program that is acceptable: anything
that is not a number means "done". The next section shows what to do
when it is not acceptable.

One condition does two jobs here: it reads a number and it tests
whether that worked. That is why the read is in the `while (...)`, not
inside the loop. Reading inside the loop would mean testing before the
read, so the round in which the read fails still adds a number. From
`exercises/10/17-read-inside-loop.cpp`, which also counts the rounds:

```cpp
int count = 0;
int sum = 0;
int number = 0;

std::cout << "Numbers, then Ctrl+D:\n";
while (std::cin) {
    std::cin >> number;
    sum += number;
    ++count;
}
std::cout << "Count: " << count << ", sum: " << sum << "\n";
```

Input:

```text
4
10
6
```

Output:

    Numbers, then Ctrl+D:
    4
    10
    6
    Count: 4, sum: 26

After the 6, `std::cin` is still fine, so a fourth round starts. Its
read fails, `number` keeps the 6 from before, and the 6 is added a
second time. The count is 4 for three numbers.

## Asking again

This solves the problem from Chapter 8, where one wrong answer broke all
later reads. From `exercises/10/04-ask-again.cpp`:

```cpp
int level = 0;
while (true) {
    std::cout << "Level (1-5): ";
    if (std::cin >> level && level >= 1 && level <= 5) {
        break;
    }
    if (std::cin.eof()) {
        std::cout << "\nNo more input.\n";
        return 1;
    }
    std::cout << "Please type a number from 1 to 5.\n";
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
std::cout << "Starting level " << level << "\n";
```

Input:

```text
nine
9
3
```

Output:

    Level (1-5): nine
    Please type a number from 1 to 5.
    Level (1-5): 9
    Please type a number from 1 to 5.
    Level (1-5): 3
    Starting level 3

When a read fails, `std::cin` stops working until you repair it:

1. `std::cin.clear()` removes the error state.
2. `std::cin.ignore(...)` throws away the rest of the line, up to the
   newline. The long name in it means "however many characters that
   is", and comes from `<limits>`.

The `eof()` test handles the case where the input has ended. Without it
the loop would ask forever.

Follow the session above round by round:

| Typed | `std::cin >> level` | In range | What happens |
|---|---|---|---|
| `nine` | fails | not checked | clear, ignore the line, ask again |
| `9` | works | no | ask again, nothing to repair |
| `3` | works | yes | `break` |

The condition `std::cin >> level && level >= 1 && level <= 5` relies on
short-circuit evaluation from Chapter 9. When the read fails, the range
is not checked. For `9`, the read worked, so `clear` has nothing to
clear, and `ignore` drops the newline left behind by the read.

Both repairs are needed. Without `clear`, every later read fails at
once. Without `ignore`, the next read sees the same `nine` again, fails
again, and the program prints "Please type a number" forever.

When the input ends, the loop stops too. Here Ctrl + D is pressed at
the first question, with nothing typed:

Output:

    Level (1-5):
    No more input.

You do not need to memorise this. Copy it when you need it. In Chapter
12 it becomes a function.

::: try-this
In `exercises/10/02-for.cpp`, make the first loop print only the odd
numbers from 1 to 15. Change only the `for` line.
:::

::: try-this
In `exercises/10/04-ask-again.cpp`, remove the line with
`std::cin.ignore`, compile, and type `nine`. Press Ctrl + C to stop it.
Then put the line back.
:::

## Homework

::: homework
### Problem 1 — Times table

Open `exercises/10/homework/01-times-table.cpp`. Print the table of 7,
from `7 x 1 = 7` to `7 x 10 = 70`.

### Problem 2 — Off by one

Open `exercises/10/homework/02-off-by-one.cpp`. It should print
`1 2 3 4 5` and the sum 15. Fix the `for` line only.

### Problem 3 — Savings

Open `exercises/10/homework/03-savings.cpp`. You start with 500000. Each
month the balance grows by 1 percent, and then you add 150000. After how
many months do you have at least 2000000?

### Challenge — Collatz

Open `exercises/10/homework/04-collatz.cpp`. Take a number. If it is
even, halve it. If it is odd, multiply by 3 and add 1. Repeat until it
is 1. Print every number, the number of steps and the highest value:

Input:

```text
6
```

Output:

    Start: 6
    6 3 10 5 16 8 4 2 1
    8 steps, highest 16

Nobody has proved that this always reaches 1, and nobody has found a
number where it does not.
:::

Stuck or finished? Open the
[homework solutions page](10-loops-solutions.html).
