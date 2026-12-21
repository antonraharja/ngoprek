# 29. CMake and testing

Two habits separate a program you wrote once from one you can keep
working on: building it with one command, and checking automatically
that it still works.

## Why a build tool

Typing all source files and options is tiresome, and compiling
everything again after each small change takes longer as the program
grows. **CMake** is the most widely used build tool for C++. You describe
the program in a file called `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.22)
project(hello_cmake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(hello main.cpp greeting.cpp)
target_compile_options(hello PRIVATE -Wall -Wextra -pedantic)
```

| Line | Meaning |
|---|---|
| `cmake_minimum_required` | the oldest CMake version that works |
| `project` | a name, and the language: `CXX` is C++ |
| `set(CMAKE_CXX_STANDARD 20)` and the next two | `-std=c++20` |
| `add_executable` | the program `hello`, and its source files |
| `target_compile_options` | the warnings |

Then there are two commands:

    $ cd exercises/29/hello-cmake
    $ cmake -S . -B build
    $ cmake --build build
    $ ./build/hello
    Hello, CMake

1. `cmake -S . -B build` reads the description here (`.`) and prepares
   the folder `build`. You need it once, and CMake repeats it by itself
   when the file changes.
2. `cmake --build build` compiles what has changed and links.

Everything that is generated ends up in `build/`. You can delete that
folder at any time. If you use Git, do not add it.

## Testing

You test by running the program and looking at the output. After every
change, you would have to do that again for everything. Nobody does. A
**test** is a program that does the looking for you.

The example in `exercises/29/tested/` has a function `split`:

```cpp
#pragma once

#include <string>
#include <string_view>
#include <vector>

// Splits a text at each separator. "a,,b" has an empty part.
std::vector<std::string> split(std::string_view text, char separator);
```

The test calls it with known input and compares the result with the
answer you worked out yourself:

```cpp
#include <string>
#include <vector>

using Parts = std::vector<std::string>;

int main() {
    check(split("a,b,c", ',') == Parts{"a", "b", "c"});
    check(split("one", ',') == Parts{"one"});
    check(split("a,,b", ',') == Parts{"a", "", "b"});
    check(split("", ',') == Parts{""});
    check(split("a,", ',') == Parts{"a", ""});
    return failures == 0 ? 0 : 1;
}
```

`check` comes from a small header:

```cpp
#include <iostream>
#include <source_location>

inline int failures = 0;

inline void check(bool condition,
                  std::source_location where = std::source_location::current()) {
    if (!condition) {
        ++failures;
        std::cerr << where.file_name() << ":" << where.line() << ": check failed\n";
    }
}
```

If the condition is false, it counts a failure and prints where.
`std::source_location` from C++20 provides the file and line of the
call. `inline` allows this code to be in a header, despite the rule in
Chapter 20.

The exit status of the test program says whether all went well. CMake
brings a tool, **CTest**, that looks at it:

```cpp
add_library(text text.cpp)

enable_testing()
add_executable(text_test text_test.cpp)
target_link_libraries(text_test PRIVATE text)
add_test(NAME text COMMAND text_test)
```

`add_library` collects the code that the program and the tests share.
`target_link_libraries` adds it to the test.

    $ cmake -S . -B build
    $ cmake --build build
    $ ctest --test-dir build --output-on-failure
    Test project /home/budi/cpp-work/exercises/29/tested/build
        Start 1: text
    1/1 Test #1: text .............................   Passed    0.00 sec

    100% tests passed, 0 tests failed out of 1

    Total Test time (real) =   0.00 sec

(The output of the two `cmake` commands is left out here.)

## What to test

- A **normal** case.
- The **edges**: empty, one element, the first, the last, zero.
- **Wrong** input, if the function should handle it.
- Every **bug you fix**. First write a test that fails, then repair the
  code. The bug cannot come back unnoticed.

Look at the tests of `split`. Four of the five are about edges.

Functions that return a result are easy to test. Functions that read and
print are not. That is the practical reason to keep the two apart, as
you have done since Chapter 12.

::: note
Larger projects use a testing library such as GoogleTest or Catch2. They
offer more, but the idea is the one shown here.
:::

## Writing the test first

Try it once: write the checks before the function. You have to decide
what the function should do, with an empty text for example, before you
think about how. The compiler and the tests then tell you when you are
done.

::: try-this
Break `split` on purpose: change `end - start` to `end`. Build and run
the tests, and see which checks notice it. Then change it back.
:::

## Homework

::: homework
### Problem 1 — Your first CMakeLists.txt

`exercises/29/homework/01-cmake/` has a program in two source files and
no `CMakeLists.txt`. Write one and build the program.

### Problem 2 — Find the bug

`exercises/29/homework/02-find-the-bug/` has a function `median` and a
test that passes. The function is wrong all the same. Read the comment
in `median.h`, add checks until one fails, then fix `median.cpp`.

### Problem 3 — Test something of yours

Take `is_palindrome` from Chapter 12 or `trim` from Chapter 13. Make a
folder with a header, a source file, a test and a `CMakeLists.txt`.

### Challenge — Test first

Write tests for a function `std::string to_roman(int number)`, which
turns 4 into `IV` and 2026 into `MMXXVI`. Decide what should happen with
0. Only then write the function. There is no solution code for problems 3
and 4: your tests are the judge.
:::

Stuck or finished? Open the
[homework solutions page](29-cmake-and-testing-solutions.html).
