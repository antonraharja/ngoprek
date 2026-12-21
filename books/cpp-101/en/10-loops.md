# 10. Loops

A loop repeats a block of code. C++ has two main kinds: `while`, when
you do not know how often, and `for`, when you do.

## while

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

Something inside the loop must move towards the end. Without `--count`,
the condition stays true and the loop never stops. That is an **infinite
loop**. Press **Ctrl + C** in the terminal to stop the program.

## for

Counting loops have a start, a condition and a step. `for` puts all
three on one line:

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

The third form, `for (char letter : word)`, is the **range-based for**.
It goes through every element of something, here every character of a
string. Read the colon as "in". Use it whenever you do not need the
position.

::: note
Programmers often count from 0: `for (int i = 0; i < 5; ++i)`. That is
also five rounds, with `i` from 0 to 4, which matches the positions in a
string. Use `<` with the count, or `<=` with the last value.
:::

## break and continue

- `break` leaves the loop immediately.
- `continue` skips the rest of this round and goes to the next.

Both make a loop harder to follow when overused. One `break` in a
`while (true)` loop is normal.

There is also `do { ... } while (condition);`, which checks the
condition after each round, so the block runs at least once.

## Reading until the input ends

`std::cin >> number` can be used as a condition. It is true when the
read worked:

```cpp
int sum = 0;
int number = 0;

std::cout << "Numbers, then Ctrl+D:\n";
while (std::cin >> number) {
    sum += number;
}
std::cout << "Sum: " << sum << "\n";
```

    Numbers, then Ctrl+D:
    4
    10
    6
    Sum: 20

**Ctrl + D** on an empty line tells the program there is no more input.
The loop also ends at the first text that is not a number.

## Asking again

This solves the problem from Chapter 8, where one wrong answer broke all
later reads:

```cpp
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
```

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

You do not need to memorise this. Copy it when you need it. In Chapter
12 it becomes a function.

::: try-this
In `exercises/10/02-for.cpp`, make the first loop print only the odd
numbers from 1 to 15. Change only the `for` line.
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

    Start: 6
    6 3 10 5 16 8 4 2 1
    8 steps, highest 16

Nobody has proved that this always reaches 1, and nobody has found a
number where it does not.
:::

Stuck or finished? Open the
[homework solutions page](10-loops-solutions.html).
