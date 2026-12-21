# 24. Finding bugs — Homework solutions

The solution files are in `exercises/24/homework/solutions/`.

## Problem 1 — Grid

**How to think about it.** The program prints only part of the grid and
then stops. Whatever the message looks like, the question is the same:
which line of `main` was running? gdb answers it with `bt`. In the list
it prints, skip the frames from the C library and from
`stl_vector.h`, and find the first one with your file.

With g++ 13 and 14, AddressSanitizer names the line with `widths[i]`. With
g++ 15 and later, the library stops the program first, and its message
names only `stl_vector.h`. Then `bt` in gdb lists the functions that
were running, and the line of `main` is the one with `widths[i]`. With
g++ 15:

```bash
g++ -std=c++20 -g -fsanitize=address,undefined -o grid exercises/24/homework/01-grid.cpp
gdb -q -batch -ex run -ex bt ./grid 2>&1 | grep '^#'
```

Output:

    #0  __pthread_kill_implementation (threadid=<optimized out>, signo=6, no_tid=0) at ./nptl/pthread_kill.c:44
    #1  __pthread_kill_internal (threadid=<optimized out>, signo=6) at ./nptl/pthread_kill.c:89
    #2  __GI___pthread_kill (threadid=<optimized out>, signo=signo@entry=6) at ./nptl/pthread_kill.c:100
    #3  0x00007ffff6845b7e in __GI_raise (sig=sig@entry=6) at ../sysdeps/posix/raise.c:26
    #4  0x00007ffff68288ec in __GI_abort () at ./stdlib/abort.c:77
    #5  0x00007ffff74ae716 in std::__glibcxx_assert_fail(char const*, int, char const*, char const*) () from /usr/lib/x86_64-linux-gnu/libstdc++.so.6
    #6  0x000055555555fec8 in std::vector<int, std::allocator<int> >::operator[] (this=0x7bfff48f0040, __n=3) at /usr/include/c++/15/bits/stl_vector.h:1263
    #7  0x000055555555d697 in main () at exercises/24/homework/01-grid.cpp:14

`#6` is `operator[]` with `__n=3`: someone asked for position 3. `#7` is
line 14 of the homework file, `widths[i]`, and the vector has three
elements, at positions 0, 1 and 2.

The loop goes from 1 to 3, but the positions are 0 to 2. It skips the
first row and reads one that does not exist.

| `i` | `widths[i]` | Row printed |
|---|---|---|
| 1 | 4 | `....` |
| 2 | 4 | `....` |
| 3 | does not exist | stops here, or prints garbage |

Starting at 0 with `<` is a correct fix. Better is a loop that has no
position at all:

```cpp
std::vector<int> widths = {4, 4, 4};
for (int width : widths) {
    std::cout << std::string(width, '.') << "\n";
}
```

    ....
    ....
    ....

A range-based `for` visits each element once, and there is no number
that could be one too high.

::: note
The homework uses a vector of `int` for the widths on purpose. If the
loop read past the end of a `std::string` with `[]`, the read could
happen inside the library's own compiled code, which is not built with
`-fsanitize=address`, and AddressSanitizer may miss it. With a vector
of `int`, the read happens in code compiled from your file, where the
sanitizer sees it.
:::

**Common mistakes.**

- Changing `<=` to `<` and keeping the start at 1. The program then
  runs cleanly and prints two rows. No tool complains, because nothing
  is out of bounds any more. Only the output shows the bug.
- Reading only the first line of the message, which names
  `stl_vector.h`, and looking for the bug there. The bug is never in the
  library. Find your own file in the list.

## Problem 2 — Remove the even numbers

It prints:

    1 3 4 5

**How to think about it.** Trace it at the two 4s. When `i` is 2, the
vector is 1 3 4 4 5. The first 4 is erased, everything after it moves
one place forward, and the second 4 is now at position 2. Then `i`
becomes 3 and skips it.

The full trace:

| `i` | Vector before | `numbers[i]` | Action |
|---|---|---|---|
| 0 | 1 2 3 4 4 5 | 1 | keep |
| 1 | 1 2 3 4 4 5 | 2 | erase |
| 2 | 1 3 4 4 5 | 4 | erase |
| 3 | 1 3 4 5 | 5 | keep |
| 4 | 1 3 4 5 | | `i` is not below 4, the loop ends |

Every erase skips the element right after it. The 2 is followed by 3,
which is odd, so skipping it did no harm. The first 4 is followed by
another 4, which is skipped and stays. The program is wrong for any
input with two even numbers in a row. No sanitizer complains, because
every access is inside the vector.

You could increase `i` only when nothing was erased:

```cpp
std::size_t i = 0;
while (i < numbers.size()) {
    if (numbers[i] % 2 == 0) {
        numbers.erase(numbers.begin() + static_cast<std::ptrdiff_t>(i));
    } else {
        ++i;  // only move on when nothing was erased
    }
}
```

    1 3 5

The library does it for you:

```cpp
std::erase_if(numbers, [](int number) { return number % 2 == 0; });
```

    1 3 5

`std::erase_if`, new in C++20, removes every element for which the
lambda returns `true`. It is also faster. Each `erase` in the loop moves
all later elements one place, so a long vector with many even numbers
moves the same elements again and again. `std::erase_if` moves each
kept element only once.

**Common mistakes.**

- Walking backwards with
  `for (std::size_t i = numbers.size() - 1; i >= 0; --i)`. Going
  backwards is a good idea, because an erase only moves elements that
  were already checked. But a `std::size_t` cannot be negative, so
  `i >= 0` is always true, and `-Wextra` says so: `comparison of
  unsigned expression in ‘>= 0’ is always true`. After 0, `--i` wraps
  around to a huge number, and `numbers[i]` reads far outside the
  vector.
- A range-based `for` that erases. Erasing invalidates the iterators
  that the loop uses, which is undefined behaviour.

## Problem 3 — Leak

The end of the report says how much was lost. `tail -1` is the
opposite of `head -1`: it shows only the last line.

```bash
g++ -std=c++20 -g -fsanitize=address,undefined -o leak exercises/24/homework/03-leak.cpp
./leak 2>&1 | tail -1
```

Output:

    SUMMARY: AddressSanitizer: 189 byte(s) leaked in 6 allocation(s).

Further up, it says where the lost memory came from:

```bash
./leak 2>&1 | grep -E "leak of|in main"
```

Output:

    Direct leak of 96 byte(s) in 3 object(s) allocated from:
        #2 0x5581c0de in main exercises/24/homework/03-leak.cpp:17
    Indirect leak of 93 byte(s) in 3 object(s) allocated from:
        #12 0x5581c0de in main exercises/24/homework/03-leak.cpp:17

The leak is found when the program ends. LeakSanitizer then looks for
heap memory that is still taken and that no pointer leads to any more.
**Direct** leaks are the three `std::string` objects created with
`new`, 32 bytes each. **Indirect** leaks are memory that only a leaked
object pointed to: the characters of each string, which are too long to
fit inside the string object itself. Both lists point at line 17, the
call to `make_name` in `main`. Fix the direct leaks, and the indirect
ones go with them.

**How to think about it.** `make_name` creates a string with `new` and
nobody ever deletes it. Who should own it? The simplest answer is the
caller, as a normal value:

```cpp
std::string make_name(int number) {
    return "a fairly long name, number " + std::to_string(number);
}

int main() {
    std::size_t total = 0;
    for (int i = 0; i < 3; ++i) {
        total += make_name(i).size();
    }
    std::cout << total << "\n";
```

    84

Returning a `std::string` by value does not copy it. The result is a
temporary, and `.size()` reads it before it ends at the semicolon.

**Common mistakes.**

- Returning a `std::unique_ptr<std::string>`. It is correct, but a
  string already manages its own memory.
- Keeping `new` and adding `delete` after the loop. The loop does not
  keep the pointers, so there is nothing to delete by then.

## Challenge — Binary search

**How to think about it.** Look at the range in gdb, or print `low` and
`high` in each round. While looking for 4, the range becomes `low` = 0,
`high` = 2, then `low` = 1, `high` = 2. The middle is 1, `sorted[1]` is
3, which is too small, so `low = middle`, which is 1 again. Nothing
changes any more.

| Round | `low` | `high` | `middle` | `sorted[middle]` | Then |
|---|---|---|---|---|---|
| 1 | 0 | 4 | 2 | 5 | too big, `high = 2` |
| 2 | 0 | 2 | 1 | 3 | too small, `low = 1` |
| 3 | 1 | 2 | 1 | 3 | too small, `low = 1`, the same as before |

From round 3 on, every round is the same. The loop never ends.

- **Progress.** The middle has been checked, so leave it out:
  `low = middle + 1` and `high = middle - 1`.
- **The last element.** With `low < high`, a range of one element is
  never checked. Use `low <= high`.

### Half a fix

With only the first change, the program no longer hangs, but one
search is still wrong:

```cpp
while (low < high) {  // still the old condition
    int middle = (low + high) / 2;
    if (sorted[middle] == wanted) {
        return middle;
    }
    if (sorted[middle] < wanted) {
        low = middle + 1;
    } else {
        high = middle - 1;
    }
}
```

    5: 2
    1: 0
    4: -1
    9: -1

`9: -1` is wrong. Looking for 9, the range shrinks to `low` = 4 and
`high` = 4: one element, the 9 itself. `low < high` is false, so the
loop ends before it looks at it. This is why the task said there is
more than one mistake. Test the first and the last element, and a value
that is not there, after every change.

The complete fix:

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

int main() {
    std::vector<int> numbers = {1, 3, 5, 7, 9};
    for (int wanted : {5, 1, 4, 9}) {
        std::cout << wanted << ": " << position_of(numbers, wanted) << "\n";
    }
```

    5: 2
    1: 0
    4: -1
    9: 4

`low + (high - low) / 2` is the same middle, but cannot overflow with
very large positions.

With both fixes, each round makes the range at least one smaller, so the
loop must end. It ends when `low` passes `high`, which means that the
range is empty and the number is not there. Each round also halves the
range, so a sorted vector of a million numbers needs about 20 rounds.

**Common mistakes.**

- Testing only values that are found in the middle. The bugs are at
  the edges: the first element, the last, and values that are missing.
- Fixing the hang by limiting the number of rounds. That hides the bug.

The library has `std::ranges::binary_search` and
`std::ranges::lower_bound`.
