# 10. Loops — Homework solutions

The solution files are in `exercises/10/homework/solutions/`.

## Problem 1 — Times table

**How to think about it.** Write the first two lines by hand and see
what changes. Only the second number and the result do. That number is
the loop variable.

```cpp
constexpr int table = 7;
for (int i = 1; i <= 10; ++i) {
    std::cout << table << " x " << i << " = " << table * i << "\n";
}
```

**Common mistakes.**

- `i < 10`, which stops at 63.

## Problem 2 — Off by one

**How to think about it.** The program counts 0 1 2 3 4. That is the
right number of rounds with the wrong values. Both ends must move by
one:

```cpp
for (int i = 1; i <= 5; ++i) {
```

**Common mistakes.**

- Changing only the start. `i = 1; i < 5` prints 1 to 4.

## Problem 3 — Savings

**How to think about it.** You do not know the number of rounds, so use
`while`. The condition is the opposite of the goal: continue *while* the
balance is too low.

```cpp
double balance = 500'000;
int months = 0;
while (balance < goal) {
    balance += balance * monthly_rate;
    balance += deposit;
    ++months;
}
std::cout << std::format("{} months, balance {:.0f}\n", months, balance);
```

    10 months, balance 2121643

**Common mistakes.**

- `while (balance >= goal)`. That is false at the start, so the answer
  is 0 months.
- Adding the deposit first. The order in the problem is growth, then
  deposit.

## Challenge — Collatz

**How to think about it.** Again an unknown number of rounds. Besides
the number itself, you keep two more values: a counter and the highest
number so far.

```cpp
int steps = 0;
int highest = number;
while (number != 1) {
    std::cout << number << " ";
    if (number % 2 == 0) {
        number /= 2;
    } else {
        number = 3 * number + 1;
    }
    if (number > highest) {
        highest = number;
    }
    ++steps;
}
std::cout << "1\n";
std::cout << steps << " steps, highest " << highest << "\n";
```

Numbers below 1 never reach 1, so the solution rejects them first.

**Common mistakes.**

- Two `if`s in place of `if` and `else`. After an even number is halved,
  the second `if` sees the *new* value and may change it again.
- Starting `highest` at 0 works here, but only because all values are
  positive. Starting at the first value always works.
