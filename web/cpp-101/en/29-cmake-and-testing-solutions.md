# 29. CMake and testing — Homework solutions

The solution folders are in `exercises/29/homework/solutions/`.

## Problem 1 — Your first CMakeLists.txt

**How to think about it.** Copy the one from the chapter. Two things
change: the name, and the list of source files.

```cmake
cmake_minimum_required(VERSION 3.22)
project(temperature LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(temperature main.cpp temperature.cpp)
target_compile_options(temperature PRIVATE -Wall -Wextra -pedantic)
```

**Common mistakes.**

- Forgetting `temperature.cpp`. That gives the `undefined reference` of
  Chapter 20.
- Typing `cmake` without `-B build`. The generated files then land
  between your source files.

## Problem 2 — Find the bug

**How to think about it.** The only test has three values that are
already in order. The comment promises more: it sorts, and it handles an
even number of values. Test both promises:

```cpp
check(median({1, 2, 3}) == 2);
check(median({3, 1, 2}) == 2);     // not sorted
check(median({4, 1, 3, 2}) == 2.5);  // an even number
check(median({7}) == 7);
```

The second and third check fail with the original function. It neither
sorts nor averages. The repaired version:

```cpp
#include "median.h"

#include <algorithm>
#include <cstddef>

double median(std::vector<double> values) {
    std::ranges::sort(values);
    const std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}
```

`values` is a parameter by value, so sorting it does not change the
vector of the caller.

A test that passes proves only what it checks.

## Problem 3 — Test something of yours

Useful checks for `is_palindrome`: the empty text, one letter, an even
and an odd length, and a word in which only the middle pair differs. For
`trim`: no spaces, spaces only, spaces inside the text, and an empty
text.

## Challenge — Test first

Good cases are 1, 4, 9, 14, 40, 90, 400, 1994 (`MCMXCIV`) and 2026. One
way to write the function: keep a list of values and symbols from large
to small, including 900, 400, 90, 40, 9 and 4. While the number is at
least as large as the value, add the symbol and subtract the value.

For 0 there is no Roman number. Returning an empty text, throwing
`std::invalid_argument` and returning a `std::optional` are all
defensible. What counts is that a test records your decision.
