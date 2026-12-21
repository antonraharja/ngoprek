# 11. Loop patterns

Most loops you will ever write are one of a few patterns. Learn to
recognise them and you will rarely start from nothing.

## Count, sum, largest, search

```cpp
int count = 0;
int sum = 0;
char largest = digits[0];
bool has_seven = false;

for (char digit : digits) {
    ++count;
    sum += digit - '0';
    if (digit > largest) {
        largest = digit;
    }
    if (digit == '7') {
        has_seven = true;
    }
}
```

    7 digits, sum 29, largest 9
    has a 7: true

| Pattern | Before the loop | Inside the loop |
|---|---|---|
| Count | `count = 0` | add 1, perhaps after an `if` |
| Sum | `sum = 0` | add the value |
| Largest | start with the first value | replace it if the new one is larger |
| Search | `found = false` | set it to `true` on a match |

The shape is always the same: create a variable **before** the loop,
update it **inside**, use it **after**.

In `digit - '0'` a character becomes a number. Characters are stored as
numbers, and those of `'0'` to `'9'` follow each other. So `'7' - '0'`
is 7.

The search could stop with `break` as soon as it finds a match. Here it
cannot, because the same loop also counts.

## A loop inside a loop

A table has rows and columns. One loop handles the rows, and inside it
another handles the columns:

```cpp
for (int row = 1; row <= 4; ++row) {
    for (int column = 1; column <= 5; ++column) {
        std::cout << std::format("{:>4}", row * column);
    }
    std::cout << "\n";
}
```

       1   2   3   4   5
       2   4   6   8  10
       3   6   9  12  15
       4   8  12  16  20

For **each** round of the outer loop, the inner loop runs completely.
That is 4 times 5, or 20 prints. The newline belongs to the outer loop,
because it is needed once per row.

The inner loop may use the outer variable in its condition:

```cpp
for (int row = 1; row <= 4; ++row) {
    for (int star = 0; star < row; ++star) {
        std::cout << "*";
    }
    std::cout << "\n";
}
```

    *
    **
    ***
    ****

`break` inside nested loops leaves only the innermost one.

## Random numbers

Games need numbers that nobody can predict. The `<random>` header splits
the job into three parts:

```cpp
std::random_device seed;
std::mt19937 generator(seed());
std::uniform_int_distribution<int> die(1, 6);

for (int i = 0; i < 5; ++i) {
    std::cout << die(generator) << " ";
}
```

One possible output:

    1 1 1 6 5

- `std::random_device` gives a starting value, the **seed**, from the
  operating system.
- `std::mt19937` is the generator. It turns the seed into a long series
  of numbers. Create it **once**, not inside the loop.
- `std::uniform_int_distribution<int> die(1, 6)` turns those numbers
  into values from 1 to 6, each equally likely. Both ends are included.

With a fixed seed, such as `std::mt19937 generator(42);`, you get the
same numbers on every run. That is useful while looking for a bug.

::: note
Older code uses `rand() % 6 + 1`. It works, but the numbers are of lower
quality, and it is easy to forget the seed.
:::

::: try-this
Make `exercises/11/03-triangle.cpp` print the triangle upside down: 4
stars first, then 3, 2, 1. Change only one `for` line.
:::

## Homework

::: homework
### Problem 1 — Count vowels

Open `exercises/11/homework/01-count-vowels.cpp`. Read a line and count
the vowels `a e i o u`, in uppercase and lowercase.

### Problem 2 — Chessboard

Open `exercises/11/homework/02-chessboard.cpp`. Print an 8 by 8 board:

    #.#.#.#.
    .#.#.#.#
    #.#.#.#.
    .#.#.#.#
    #.#.#.#.
    .#.#.#.#
    #.#.#.#.
    .#.#.#.#

### Problem 3 — Primes

Open `exercises/11/homework/03-primes.cpp`. Print all prime numbers up
to 50. A prime is a number from 2 up that can only be divided by 1 and
itself.

### Challenge — Dice statistics

Open `exercises/11/homework/04-dice-statistics.cpp`. Throw two dice
100000 times. Print how often the sum is 7, as a percentage with one
decimal. Work out the exact answer on paper and compare.
:::

Stuck or finished? Open the
[homework solutions page](11-loop-patterns-solutions.html).
