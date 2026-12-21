# 24. Finding bugs — Homework solutions

The solution files are in `exercises/24/homework/solutions/`.

## Problem 1 — Grid

With g++ 13 and 14, AddressSanitizer names the line with `widths[i]`. With
g++ 15 and later, the library stops the program first. Then `bt` in gdb
lists the functions that were running, and the line of `main` is the one
with `widths[i]`.

The loop goes from 1 to 3, but the positions are 0 to 2. It skips the
first row and reads one that does not exist.

Starting at 0 with `<` is a correct fix. Better is a loop that has no
position at all:

```cpp
std::vector<int> widths = {4, 4, 4};
for (int width : widths) {
    std::cout << std::string(width, '.') << "\n";
}
```

## Problem 2 — Remove the even numbers

It prints:

    1 3 4 5

**How to think about it.** Trace it at the two 4s. When `i` is 2, the
vector is 1 3 4 4 5. The first 4 is erased, everything after it moves
one place forward, and the second 4 is now at position 2. Then `i`
becomes 3 and skips it.

You could increase `i` only when nothing was erased. The library does it
for you:

```cpp
std::erase_if(numbers, [](int number) { return number % 2 == 0; });
```

## Problem 3 — Leak

The end of the report says how much was lost:

    $ g++ -std=c++20 -g -fsanitize=address,undefined -o leak exercises/24/homework/03-leak.cpp
    $ ./leak 2>&1 | tail -1
    SUMMARY: AddressSanitizer: 189 byte(s) leaked in 6 allocation(s).

**How to think about it.** `make_name` creates a string with `new` and
nobody ever deletes it. Who should own it? The simplest answer is the
caller, as a normal value:

```cpp
std::string make_name(int number) {
    return "a fairly long name, number " + std::to_string(number);
}
```

**Common mistakes.**

- Returning a `std::unique_ptr<std::string>`. It is correct, but a
  string already manages its own memory.

## Challenge — Binary search

**How to think about it.** Look at the range in gdb, or print `low` and
`high` in each round. While looking for 4, the range becomes `low` = 0,
`high` = 2, then `low` = 1, `high` = 2. The middle is 1, `sorted[1]` is
3, which is too small, so `low = middle`, which is 1 again. Nothing
changes any more.

- **Progress.** The middle has been checked, so leave it out:
  `low = middle + 1` and `high = middle - 1`.
- **The last element.** With `low < high`, a range of one element is
  never checked. Use `low <= high`.

```cpp
int position_of(const std::vector<int>& sorted, int wanted) {
    int low = 0;
    int high = static_cast<int>(sorted.size()) - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        if (sorted[middle] == wanted) {
            return middle;
        }
        if (sorted[middle] < wanted) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}
```

    5: 2
    1: 0
    4: -1
    9: 4

`low + (high - low) / 2` is the same middle, but cannot overflow with
very large positions.

The library has `std::ranges::binary_search` and
`std::ranges::lower_bound`.
