# 11. Loop patterns

Most loops you will ever write are one of a few patterns. Learn to
recognise them and you will rarely start from nothing.

A pattern is a shape that solves a kind of problem: "how many", "how
much in total", "which is the largest", "is there one". Once you see
which question a problem asks, you know which variables to create
before the loop, what to do inside it, and what to print after it.

## Count, sum, largest, search

From `exercises/11/01-patterns.cpp`:

```cpp
std::string digits = "4092716";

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
std::cout << count << " digits, sum " << sum << ", largest " << largest << "\n";
std::cout << std::boolalpha << "has a 7: " << has_seven << "\n";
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

Why before? A variable created inside the loop is created again in
every round, with its starting value. A sum created inside the loop
would be set back to 0 each time and could never add up anything. And
a variable created inside cannot be used after the loop at all.

`largest` starts as `digits[0]`, the first character. That only works
when the string is not empty: `digits[0]` on an empty string reads a
character that is not part of the text. When the text comes from the
user, check `digits.empty()` first.

In `digit - '0'` a character becomes a number. Characters are stored as
numbers, and those of `'0'` to `'9'` follow each other. So `'7' - '0'`
is 7.

Here is a trace of the first rounds, with the values after each round:

| Round | `digit` | `count` | `sum` | `largest` | `has_seven` |
|---|---|---|---|---|---|
| before | | 0 | 0 | `'4'` | false |
| 1 | `'4'` | 1 | 4 | `'4'` | false |
| 2 | `'0'` | 2 | 4 | `'4'` | false |
| 3 | `'9'` | 3 | 13 | `'9'` | false |
| 4 | `'2'` | 4 | 15 | `'9'` | false |
| 5 | `'7'` | 5 | 22 | `'9'` | true |

The search could stop with `break` as soon as it finds a match. Here it
cannot, because the same loop also counts.

### Where the largest starts

The largest pattern starts with the first value, not with 0. With 0 it
looks fine for most tests, and is wrong when every value is negative. From
`exercises/11/06-largest-from-zero.cpp`:

```cpp
int largest = 0;
int number = 0;

std::cout << "Numbers, then Ctrl+D:\n";
while (std::cin >> number) {
    if (number > largest) {
        largest = number;
    }
}
std::cout << "Largest: " << largest << "\n";
```

Input:

```text
-5 -2 -9
```

Output:

    Numbers, then Ctrl+D:
    -5 -2 -9
    Largest: 0

0 was never typed, yet it is the answer. No number was larger than the
starting value, so it was never replaced. Starting with the first value
avoids that, because the first value is always a real candidate.

When the values are read one by one, there is no first value before
the loop. Then use the count: the first number read is always taken.
From `exercises/11/05-min-max.cpp`:

```cpp
int count = 0;
int sum = 0;
int smallest = 0;
int largest = 0;
int number = 0;

std::cout << "Numbers, then Ctrl+D:\n";
while (std::cin >> number) {
    if (count == 0 || number < smallest) {
        smallest = number;
    }
    if (count == 0 || number > largest) {
        largest = number;
    }
    sum += number;
    ++count;
}

if (count == 0) {
    std::cout << "No numbers.\n";
    return 0;
}
double average = static_cast<double>(sum) / count;
std::cout << std::format("{} numbers, sum {}, smallest {}, largest {}, average {:.2f}\n",
                         count, sum, smallest, largest, average);
```

Input:

```text
-5 -2 -9
```

Output:

    Numbers, then Ctrl+D:
    -5 -2 -9
    3 numbers, sum -16, smallest -9, largest -2, average -5.33

With Ctrl + D pressed at once, before any number:

Output:

    Numbers, then Ctrl+D:
    No numbers.

`count == 0 || number < smallest` is true for the first number, because
`count` is still 0, and after that only for smaller numbers.
Short-circuit evaluation means `smallest` is not even looked at for the
first number. The program also handles empty input: with no numbers
there is no smallest and no average, and dividing by a count of 0 must
not happen.

The average uses `static_cast<double>` from Chapter 6. Without it,
`sum / count` is a whole-number division, and -16 / 3 would give -5.

### Stopping a search early

When a loop does nothing but search, it can stop at the first match.
To use the position afterwards, keep it in a variable created before
the loop. From `exercises/11/07-first-space.cpp`:

```cpp
std::string text;
std::cout << "Text: ";
std::getline(std::cin, text);

bool found = false;
std::size_t position = 0;
for (std::size_t i = 0; i < text.size(); ++i) {
    if (text[i] == ' ') {
        found = true;
        position = i;
        break;
    }
}

if (found) {
    std::cout << "first word: " << text.substr(0, position) << "\n";
} else {
    std::cout << "only one word\n";
}
```

Input:

```text
hello world again
```

Output:

    Text: hello world again
    first word: hello

Input:

```text
hello
```

Output:

    Text: hello
    only one word

`break` saves the rounds after the match, and it also keeps `position`
at the *first* space. Without `break`, the loop would go on and
overwrite `position` with each later space, so you would find the last
one. Whether that is right depends on the question.

`text.find(' ')` from Chapter 7 does the same in one line. The loop
shows what `find` does inside, and it works for conditions that `find`
cannot express, such as "the first digit" or "the first letter after a
space".

## Building a string

A string can grow inside a loop, one character at a time. This is the
sum pattern with text: start with an empty string, add with `+=`. From
`exercises/11/08-build-string.cpp`:

```cpp
std::string text = "Hello, World 2024";
std::string digits;
std::string shout;
for (char letter : text) {
    if (letter >= '0' && letter <= '9') {
        digits += letter;
    }
    if (letter >= 'a' && letter <= 'z') {
        shout += static_cast<char>(letter - 'a' + 'A');
    } else {
        shout += letter;
    }
}
std::cout << "digits: " << digits << "\n";
std::cout << "shout:  " << shout << "\n";
```

    digits: 2024
    shout:  HELLO, WORLD 2024

`letter >= 'a' && letter <= 'z'` is a range check on characters. It
works because the codes of `'a'` to `'z'` follow each other, like the
digits. `letter - 'a'` is the position in the alphabet, 0 for `a`, and
adding `'A'` gives the uppercase letter at that position. The result of
the sum is an `int`, so `static_cast<char>` turns it back into a
character.

## Separators

Printing a list with a comma between the values looks simple, but the
obvious loop leaves a comma after the last value. From
`exercises/11/09-separators.cpp`:

```cpp
for (int i = 1; i <= 5; ++i) {
    std::cout << i << ", ";
}
std::cout << "\n";

for (int i = 1; i <= 5; ++i) {
    if (i > 1) {
        std::cout << ", ";
    }
    std::cout << i;
}
std::cout << "\n";
```

    1, 2, 3, 4, 5,
    1, 2, 3, 4, 5

The second loop prints the separator *before* each value except the
first. There is always one separator fewer than there are values, and
the first round is the easiest one to recognise. The same idea works
with any separator: a space, ` | `, or a newline.

## A loop inside a loop

A table has rows and columns. One loop handles the rows, and inside it
another handles the columns. From `exercises/11/02-grid.cpp`:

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

The order in which the variables change:

| `row` | `column` goes through | Printed |
|---|---|---|
| 1 | 1 2 3 4 5 | 1 2 3 4 5, newline |
| 2 | 1 2 3 4 5 | 2 4 6 8 10, newline |
| 3 | 1 2 3 4 5 | 3 6 9 12 15, newline |
| 4 | 1 2 3 4 5 | 4 8 12 16 20, newline |

The inner variable changes fastest, like the last digit of a counter.
`{:>4}` from Chapter 8 makes every number four characters wide, so the
columns line up.

The inner loop may use the outer variable in its condition. From
`exercises/11/03-triangle.cpp`:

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

Row 1 has 1 star, row 2 has 2, and so on: 1 + 2 + 3 + 4 is 10 stars
for 4 rows. For 100 rows it is 5050 stars, about half of a full 100 by
100 grid with its 10000. Half is still a lot: double the rows and the
stars become about four times as many, as in a square grid. Nested
loops multiply, which is worth remembering when the numbers get large.

### Leaving both loops

`break` inside nested loops leaves only the innermost one. The outer
loop then simply continues with its next round. To stop both, let the
outer condition check a flag. From `exercises/11/10-leave-both.cpp`:

```cpp
bool found = false;
for (int row = 1; row <= 9 && !found; ++row) {
    for (int column = 1; column <= 9; ++column) {
        if (row * column == 24) {
            std::cout << row << " x " << column << " = 24\n";
            found = true;
            break;
        }
    }
}
```

    3 x 8 = 24

The `break` ends the inner loop. Then the outer loop runs `++row` and
checks its condition, `!found` is false, and it stops too. Without
`&& !found`, the program would also print `4 x 6`, `6 x 4` and `8 x 3`.
In Chapter 12 you will see that `return` leaves a function at once,
from any depth of loops. With the loops in a function, that is a second
way to stop both.

## Random numbers

Games need numbers that nobody can predict. The `<random>` header splits
the job into three parts. Treat the first three lines below as a recipe:
copy them as they are, and change only the name `die` and the range.
This is `exercises/11/04-dice.cpp`:

```cpp
std::random_device device;
std::mt19937 generator(device());
std::uniform_int_distribution<int> die(1, 6);

for (int i = 0; i < 5; ++i) {
    std::cout << die(generator) << " ";
}
```

One possible output:

    1 2 2 4 2

- `std::random_device device;` creates a variable `device` that can ask
  the operating system for a starting value, the **seed**. `device()`,
  with empty parentheses, asks for one.
- `std::mt19937 generator(device());` creates the generator. The value
  in parentheses after the name is what it starts from, here the seed
  from `device()`. It turns the seed into a long series of numbers.
  Create it **once**, not inside the loop.
- `std::uniform_int_distribution<int> die(1, 6);` creates `die`, which
  turns those numbers into values from 1 to 6, each equally likely.
  Both ends are included. `<int>` says which type of number it gives,
  with the same angle brackets as `static_cast<double>` in Chapter 6.

`die(generator)` gives one throw. `device`, `die` and `generator` are
variables, yet `device()` and `die(generator)` are written like function
calls. These types are made to be used that way: each call gives the
next value. Creating a variable with values in parentheses after its
name is explained with constructors in Chapter 18, and the angle
brackets with templates in Chapter 26. Until then, the recipe is
enough.

The generator does not produce random numbers in the true sense. It
calculates them, and the same seed always gives the same series. They
only look random, which is why they are called **pseudo-random**. The
seed from `std::random_device` is what makes each run different. The
name `mt19937` comes from the method, the Mersenne Twister, and its
series only repeats after 2 to the power 19937, minus 1, numbers.

### A fixed seed

With a fixed seed, such as `std::mt19937 generator(42);`, you get the
same numbers on every run. That is useful while looking for a bug:

```cpp
std::mt19937 generator(42);
std::uniform_int_distribution<int> die(1, 6);

for (int i = 0; i < 10; ++i) {
    std::cout << die(generator) << " ";
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o fixed-seed exercises/11/11-fixed-seed.cpp
./fixed-seed
```

Output:

    3 5 6 2 5 5 4 4 1 3

```bash
./fixed-seed
```

Output:

    3 5 6 2 5 5 4 4 1 3

The series of `mt19937` is the same everywhere. The way
`uniform_int_distribution` turns it into 1 to 6 is up to the standard
library, so another compiler may print other numbers for the same seed,
still the same on every run.

### Creating the generator in the loop

Here the generator is created inside the loop, with a fixed seed. From
`exercises/11/12-generator-in-loop.cpp`:

```cpp
for (int i = 0; i < 10; ++i) {
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> die(1, 6);
    std::cout << die(generator) << " ";
}
```

    3 3 3 3 3 3 3 3 3 3

Each round starts a new generator at the beginning of the same series,
and takes its first number. With `std::random_device` as the seed, the
numbers would differ, but asking the operating system for a seed in
every round is slow, and the generator is made to be created once and
then used many times.

::: note
Older code uses `rand() % 6 + 1`. It works, but the numbers are of lower
quality, and it is easy to forget the seed.
:::

::: try-this
Make `exercises/11/03-triangle.cpp` print the triangle upside down: 4
stars first, then 3, 2, 1. Change only one `for` line.
:::

::: try-this
Change `exercises/11/02-grid.cpp` so that it prints the full table from
1 x 1 to 10 x 10. Is `{:>4}` still wide enough for the largest
value, 100? Why?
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
to 50. A prime is a number from 2 up that can only be divided evenly,
with no remainder, by 1 and itself.

### Challenge — Dice statistics

Open `exercises/11/homework/04-dice-statistics.cpp`. Throw two dice
100000 times. Print how often the sum is 7, as a percentage with one
decimal. Work out the exact answer on paper and compare.
:::

Stuck or finished? Open the
[homework solutions page](11-loop-patterns-solutions.html).
