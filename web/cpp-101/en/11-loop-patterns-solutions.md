# 11. Loop patterns — Homework solutions

The solution files are in `exercises/11/homework/solutions/`.

## Problem 1 — Count vowels

**How to think about it.** The count pattern with a condition. Comparing
with ten letters is long. Instead, search for the letter in a string
that holds all the vowels.

```cpp
const std::string vowels = "aeiouAEIOU";
int count = 0;
for (char letter : text) {
    if (vowels.find(letter) != std::string::npos) {
        ++count;
    }
}
```

**Common mistakes.**

- `letter == 'a' || 'e' || 'i'`. Only the first part is a comparison.
  `'e'` alone counts as true, so every letter is a vowel.

## Problem 2 — Chessboard

**How to think about it.** Number the rows and columns from 0 and look
at the first corner. (0,0) is `#`, (0,1) is `.`, (1,0) is `.`, (1,1) is
`#`. The square is `#` when row plus column is even.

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

## Problem 3 — Primes

**How to think about it.** For one number, this is the search pattern:
look for a divisor. Assume it is prime until you find one. Then put a
loop around that for all numbers.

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

**Common mistakes.**

- Creating `is_prime` before the outer loop. After the first non-prime
  it stays `false` for all later numbers.

## Challenge — Dice statistics

**How to think about it.** Count with a condition, then turn the count
into a percentage. Use `100.0` so the division keeps its decimals.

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

    16.9%

On paper: two dice have 36 combinations, and six of them give 7 (1+6,
2+5, 3+4, 4+3, 5+2, 6+1). 6 / 36 is about 16.7%. The simulation lands
close to that.

**Common mistakes.**

- `std::uniform_int_distribution<int> die(2, 12)`. With that, every sum
  is equally likely, which is not how two dice behave.
