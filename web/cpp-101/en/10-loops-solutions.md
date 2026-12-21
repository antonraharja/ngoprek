# 10. Loops — Homework solutions

The solution files are in `exercises/10/homework/solutions/`. The wrong
attempts and the trace shown on this page are in `exercises/10/`,
numbered from 13.

## Problem 1 — Times table

**How to think about it.** Write the first two lines by hand and see
what changes. Only the second number and the result do. That number is
the loop variable.

```text
7 x 1 = 7
7 x 2 = 14
```

The 7 stays the same, so it becomes a constant. The second number goes
from 1 to 10, so it becomes `i` in a `for` loop. The result is not a
third variable: it is calculated from the other two each round.

```cpp
constexpr int table = 7;
for (int i = 1; i <= 10; ++i) {
    std::cout << table << " x " << i << " = " << table * i << "\n";
}
```

    7 x 1 = 7
    7 x 2 = 14
    7 x 3 = 21
    7 x 4 = 28
    7 x 5 = 35
    7 x 6 = 42
    7 x 7 = 49
    7 x 8 = 56
    7 x 9 = 63
    7 x 10 = 70

The name `table` makes the program easy to change. For the table of 9,
only one line changes.

**A wrong attempt: `<` with the last value.**

```cpp
for (int i = 1; i < 10; ++i) {
    std::cout << table << " x " << i << " = " << table * i << "\n";
}
```

    7 x 1 = 7
    7 x 2 = 14
    7 x 3 = 21
    7 x 4 = 28
    7 x 5 = 35
    7 x 6 = 42
    7 x 7 = 49
    7 x 8 = 56
    7 x 9 = 63

`i < 10` stops before 10. Read the condition aloud with the last value:
"is 10 less than 10?" No, so 10 never runs. With the last value, use
`<=`.

**Common mistakes.**

- `i < 10`, which stops at 63.
- Starting at `i = 0`. The first line is then `7 x 0 = 0`.

## Problem 2 — Off by one

**How to think about it.** The program counts 0 1 2 3 4. That is the
right number of rounds with the wrong values. Both ends must move by
one:

```cpp
for (int i = 1; i <= 5; ++i) {
```

    1 2 3 4 5
    sum 15

Compare the three versions:

| `for` line | Values of `i` | Rounds | Sum |
|---|---|---|---|
| `i = 0; i < 5` | 0 1 2 3 4 | 5 | 10 |
| `i = 1; i < 5` | 1 2 3 4 | 4 | 10 |
| `i = 1; i <= 5` | 1 2 3 4 5 | 5 | 15 |

The first two give the same sum for different reasons, which is why
testing only the sum would not tell them apart. Check the printed
values too.

Mistakes of exactly one round are so common that they have a name:
**off-by-one errors**. To avoid them, check the first and the last
round of every loop you write. What is `i` in the first round? What is
it in the last? Is that what the problem asks for?

**Common mistakes.**

- Changing only the start. `i = 1; i < 5` prints 1 to 4.
- Changing the print to `i + 1` and leaving the sum as `sum += i`. The
  output looks right, but the sum is still 10.

## Problem 3 — Savings

**How to think about it.** You do not know the number of rounds, so use
`while`. The condition is the opposite of the goal: continue *while* the
balance is too low.

Inside the loop, do what happens in one month, in the order the problem
gives: growth, then deposit, then one more month on the counter. A
trace of the first months, from `exercises/10/14-savings-trace.cpp`,
shows that the numbers grow as expected:

```cpp
for (int month = 1; month <= 4; ++month) {
    double growth = balance * monthly_rate;
    balance += growth;
    balance += deposit;
    std::cout << std::format("month {}: +{:.0f} growth, balance {:.0f}\n",
                             month, growth, balance);
}
```

    month 1: +5000 growth, balance 655000
    month 2: +6550 growth, balance 811550
    month 3: +8116 growth, balance 969666
    month 4: +9697 growth, balance 1129362

The growth gets larger each month, because it is 1 percent of a larger
balance. That is compound interest. Each month adds a bit more than
150000, so the goal of 2000000 should take about ten months. A rough
estimate like this is a good check on the final answer.

```cpp
constexpr double goal = 2'000'000;
constexpr double deposit = 150'000;
constexpr double monthly_rate = 0.01;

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

The constants have names, so the loop reads like the problem. `2'000'000`
uses `'` to group digits, which C++ ignores, as in Chapter 6.

**A wrong attempt: deposit first.**

```cpp
while (balance < goal) {
    balance += deposit;
    balance += balance * monthly_rate;
    ++months;
}
```

    10 months, balance 2137336

The number of months is the same here, but the balance is wrong: the
deposit earns interest in the month it is paid in. With other numbers,
the months would differ too. A result that looks right is not proof that
the program is right.

**Common mistakes.**

- `while (balance >= goal)`. That is false at the start, so the answer
  is 0 months.
- Adding the deposit first. The order in the problem is growth, then
  deposit.
- `balance * 1` for 1 percent. 1 percent is `0.01`, and the growth is
  `balance * 0.01`.
- An `int` balance. The growth in month 2, 6550, is exact, but later months have
  fractions, and an `int` drops them each month.

## Challenge — Collatz

**How to think about it.** Again an unknown number of rounds. Besides
the number itself, you keep two more values: a counter and the highest
number so far.

Each round does three things: print the current number, work out the
next one, and update the counter and the highest value. The loop ends
when the number is 1, so the condition is `number != 1`. The 1 itself
is printed after the loop, because the loop stops before printing it.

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
std::string unit = steps == 1 ? "step" : "steps";
std::cout << steps << " " << unit << ", highest " << highest << "\n";
```

The conditional operator from Chapter 9 picks `step` when there is
exactly one, so a start of 2 prints `1 step, highest 2`.

Numbers below 1 never reach 1, so the solution rejects them first. 0
stays 0 forever, and negative numbers end up in a cycle of their own.

The trace for 6:

| Round | `number` before | even? | `number` after | `highest` |
|---|---|---|---|---|
| 1 | 6 | yes | 3 | 6 |
| 2 | 3 | no | 10 | 10 |
| 3 | 10 | yes | 5 | 10 |
| 4 | 5 | no | 16 | 16 |
| 5 | 16 | yes | 8 | 16 |
| 6 | 8 | yes | 4 | 16 |
| 7 | 4 | yes | 2 | 16 |
| 8 | 2 | yes | 1 | 16 |

Eight rounds, so eight steps. A small start can still take many steps:

Input:

```text
27
```

Output:

    Start: 27
    27 82 41 124 62 31 94 47 142 71 214 107 322 161 484 242 121 364 182 91 274 137 412 206 103 310 155 466 233 700 350 175 526 263 790 395 1186 593 1780 890 445 1336 668 334 167 502 251 754 377 1132 566 283 850 425 1276 638 319 958 479 1438 719 2158 1079 3238 1619 4858 2429 7288 3644 1822 911 2734 1367 4102 2051 6154 3077 9232 4616 2308 1154 577 1732 866 433 1300 650 325 976 488 244 122 61 184 92 46 23 70 35 106 53 160 80 40 20 10 5 16 8 4 2 1
    111 steps, highest 9232

It climbs to 9232 before it comes down.

Some starts climb much higher. 113383 goes above 2,147,483,647, the
`int` limit from Chapter 6, so `3 * number + 1` overflows. C++ does not
define what happens then. On this machine the number turned negative
and the loop never ended; Ctrl + C stops it. For starts that large, make
`number` and `highest` a `std::int64_t` from `<cstdint>`. Then 113383
gives `247 steps, highest 2482111348`.

**A wrong attempt: two ifs.** With `if` and a second `if` in place of
`else`, both may run in the same round. This version stops after 15
steps, because otherwise it would never end:

```cpp
while (number != 1 && steps < 15) {
    if (number % 2 == 0) {
        number /= 2;
    }
    if (number % 2 != 0) {
        number = 3 * number + 1;
    }
    std::cout << number << " ";
    ++steps;
}
```

    10 16 8 4 2 4 2 4 2 4 2 4 2 4 2
    stopped after 15 steps

6 is halved to 3, and the second `if` sees the new value 3, which is
odd, so it becomes 10 in the same round. Whenever halving gives an odd
number, the same round also does `3 * n + 1`. When 2 is halved to 1, the
second `if` makes 1 into 4. The loop never sees 1, so `number != 1` is never false.

**Common mistakes.**

- Two `if`s in place of `if` and `else`. After an even number is halved,
  the second `if` sees the *new* value and may change it again.
- Starting `highest` at 0 works here, but only because all values are
  positive. Starting at the first value always works.
- Counting one step too many, by starting `steps` at 1 or adding one
  after the loop for the printed 1. A step is one change of the number.
  Test the smallest starts: 1 takes 0 steps, 2 takes 1 (2 becomes 1),
  and 6 takes 8, as in the trace.
