# 11. Loop patterns — Homework solutions

The solution files are in `exercises/11/homework/solutions/`. The wrong
attempts shown on this page are in `exercises/11/`, numbered from 13.

## Problem 1 — Count vowels

**How to think about it.** The count pattern with a condition. Comparing
with ten letters is long. Instead, search for the letter in a string
that holds all the vowels.

Name the pattern first: "how many" is a count. So there is a counter
before the loop, a range-based `for` over the text, and an `if` that
decides whether this character counts. The only real question is how
to write "is a vowel".

```cpp
const std::string vowels = "aeiouAEIOU";
int count = 0;
for (char letter : text) {
    if (vowels.find(letter) != std::string::npos) {
        ++count;
    }
}
```

Input:

```text
Programming In C++
```

Output:

    Text: Programming In C++
    4 vowels

`vowels.find(letter)` turns the question around. Instead of asking
"is the letter one of these ten", it asks "where is this letter in the
list of vowels". If the answer is `npos`, it is not in the list. The
input is read with `std::getline`, so spaces are part of the text and
are checked too. They are not vowels, so they are not counted.

**A wrong attempt: an or-chain.**

```cpp
for (char letter : text) {
    if (letter == 'a' || 'e' || 'i' || 'o' || 'u') {
        ++count;
    }
}
```

    6 vowels in rhythm

"rhythm" has no vowel from the list, yet the count is 6, one for every
letter. Only `letter == 'a'` is a comparison. `'e'` on its own is a
character, its code is 101, and any number except 0 counts as true. So
the whole condition is always true. g++ gives no warning for this,
because `'e'` as a condition is legal. The correct long form repeats the
comparison every time: `letter == 'a' || letter == 'e' || ...`.

**Common mistakes.**

- `letter == 'a' || 'e' || 'i'`. Only the first part is a comparison.
  `'e'` alone counts as true, so every letter is a vowel.
- Forgetting the uppercase vowels. `"In"` then has 0 vowels.
- `std::cin >> text` instead of `std::getline`. Only the first word is
  read.

## Problem 2 — Chessboard

**How to think about it.** Number the rows and columns from 0 and look
at the first corner. (0,0) is `#`, (0,1) is `.`, (1,0) is `.`, (1,1) is
`#`. The square is `#` when row plus column is even.

Two nested loops give every (row, column) pair, as in the grid example.
The only thing left is a rule that says which character goes on a
square. Writing down a few squares and looking for what they share is
how you find such a rule:

| row | column | row + column | square |
|---|---|---|---|
| 0 | 0 | 0 | `#` |
| 0 | 1 | 1 | `.` |
| 1 | 0 | 1 | `.` |
| 1 | 1 | 2 | `#` |
| 2 | 3 | 5 | `.` |

```cpp
constexpr int size = 8;
for (int row = 0; row < size; ++row) {
    for (int column = 0; column < size; ++column) {
        if ((row + column) % 2 == 0) {
            std::cout << "#";
        } else {
            std::cout << ".";
        }
    }
    std::cout << "\n";
}
```

Moving one square right or one square down changes `row + column` by 1,
so it switches between even and odd. That is exactly what a chessboard
does: neighbours always have different colours.

**A wrong attempt: only the column decides.**

```cpp
        if (column % 2 == 0) {
            std::cout << "#";
        } else {
            std::cout << ".";
        }
    }
    std::cout << "\n";
}
```

    #.#.#.#.
    #.#.#.#.
    #.#.#.#.
    #.#.#.#.
    #.#.#.#.
    #.#.#.#.
    #.#.#.#.
    #.#.#.#.

Every row is the same, because the row number is not used. That gives
stripes. When the output of a nested loop has identical rows, the
inner loop probably ignores the outer variable.

**Common mistakes.**

- Using only `column % 2`. Every row is then the same.
- The newline inside the inner loop. Then every square is on a line of
  its own.

## Problem 3 — Primes

**How to think about it.** For one number, this is the search pattern:
look for a divisor. Assume it is prime until you find one. Then put a
loop around that for all numbers.

Solve the small problem first: is 49 a prime? Try 2, 3, 4, 5, 6, 7. 7
divides 49, so it is not. Is 47 a prime? No number from 2 to 6 divides
it, so it is. Writing that as code gives the inner loop. The outer loop
only repeats the question for every number up to 50.

```cpp
for (int number = 2; number <= 50; ++number) {
    bool is_prime = true;
    for (int divisor = 2; divisor * divisor <= number; ++divisor) {
        if (number % divisor == 0) {
            is_prime = false;
            break;
        }
    }
    if (is_prime) {
        std::cout << number << " ";
    }
}
```

    2 3 5 7 11 13 17 19 23 29 31 37 41 43 47

It is enough to try divisors up to the square root. If 48 can be divided
by 8, it can also be divided by 6, which was tried earlier. `divisor *
divisor <= number` says this without calculating a square root.

Divisors come in pairs: 48 is 6 x 8, 4 x 12, 3 x 16, 2 x 24. In each
pair, one number is at most the square root of 48, about 6.9. So if
there is any divisor, there is one of at most 6, and the loop can stop
there. For 47, that is 5 tries instead of 45.

The `break` leaves only the inner loop, which is what is needed here:
the outer loop goes on with the next number. `is_prime` is created
inside the outer loop, so each number starts with a fresh `true`.

**A wrong attempt: the flag outside.**

```cpp
bool is_prime = true;
for (int number = 2; number <= 50; ++number) {
    for (int divisor = 2; divisor * divisor <= number; ++divisor) {
        if (number % divisor == 0) {
            is_prime = false;
            break;
        }
    }
    if (is_prime) {
        std::cout << number << " ";
    }
}
```

    2 3

4 is the first number with a divisor, so `is_prime` becomes false at 4.
Nothing sets it back to true, so every later number counts as not
prime. A variable that belongs to one round of the outer loop must be
created inside it.

**Common mistakes.**

- Creating `is_prime` before the outer loop. After the first non-prime
  it stays `false` for all later numbers.
- Starting the divisors at 1. Every number can be divided by 1, so
  nothing is a prime.
- Starting the numbers at 1. 1 is not a prime, but the inner loop does
  not run for it, so `is_prime` stays true and 1 is printed.

## Challenge — Dice statistics

**How to think about it.** Count with a condition, then turn the count
into a percentage. Use `100.0` so the division keeps its decimals.

Each throw is two calls to `die(generator)`, one per die. Their sum is
compared with 7 straight away, so the throws do not need to be stored.
After the loop, the count is turned into a percentage.

```cpp
int sevens = 0;
for (int i = 0; i < throws; ++i) {
    if (die(generator) + die(generator) == 7) {
        ++sevens;
    }
}
std::cout << std::format("{:.1f}%\n", 100.0 * sevens / throws);
```

One run printed:

    16.7%

On paper: two dice have 36 combinations, and six of them give 7 (1+6,
2+5, 3+4, 4+3, 5+2, 6+1). 6 / 36 is about 16.7%. The simulation lands
close to that.

The more throws, the closer the result gets to 16.7%. With 100 throws
it may well be 12% or 21%. With 100000 it is usually within a few
tenths of a percent. Run it several times to see how much it varies.

**Wrong attempts: one die from 2 to 12, and whole-number division.**

```cpp
std::uniform_int_distribution<int> two_to_twelve(2, 12);

int sevens = 0;
for (int i = 0; i < throws; ++i) {
    if (two_to_twelve(generator) == 7) {
        ++sevens;
    }
}
std::cout << "one die from 2 to 12: " << 100 * sevens / throws << "%\n";
```

One run printed:

    one die from 2 to 12: 9%

Two mistakes at once. First, one number from 2 to 12 makes every sum
equally likely, 1 in 11, about 9.1%. Two real dice give 7 in 6 ways
but 2 in only one way (1+1), so 7 is much more common. Second,
`100 * sevens / throws` has only `int`s in it, so the division drops
the decimals, and about 9.1 prints as 9.

**Common mistakes.**

- `std::uniform_int_distribution<int> die(2, 12)`. With that, every sum
  is equally likely, which is not how two dice behave.
- `100 * sevens / throws`. Only whole numbers, so the decimals are gone.
- `2 * die(generator)` for two dice. That is one die thrown once and
  doubled, so the sum is always even and 7 never comes up.
