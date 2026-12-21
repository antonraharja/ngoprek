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

The three `set` lines belong together. `CMAKE_CXX_STANDARD 20` asks for
C++20. `CMAKE_CXX_STANDARD_REQUIRED ON` makes CMake stop with an error
if the compiler cannot do C++20, in place of quietly using an older
standard. `CMAKE_CXX_EXTENSIONS OFF` asks for standard C++ without the
extras of g++, so CMake passes `-std=c++20` and not `-std=gnu++20`.

`target_compile_options(hello PRIVATE ...)` gives the options to the
target `hello`. A **target** is something CMake builds: a program, or,
later in this chapter, a library. `PRIVATE` means: for building this
target only.

`VERSION 3.22` is a minimum, not the version you must have. Ubuntu
24.04 installs CMake 3.28, and newer versions work too. Run
`cmake --version` to see yours.

Then there are two commands:

```bash
cd exercises/29/hello-cmake
cmake -S . -B build
```

Output:

    -- The CXX compiler identification is GNU 15.2.0
    -- Detecting CXX compiler ABI info
    -- Detecting CXX compiler ABI info - done
    -- Check for working CXX compiler: /usr/bin/c++ - skipped
    -- Detecting CXX compile features
    -- Detecting CXX compile features - done
    -- Configuring done (0.1s)
    -- Generating done (0.0s)
    -- Build files have been written to: /home/budi/Workspace/cpp/exercises/29/hello-cmake/build

```bash
cmake --build build
```

Output:

    [ 33%] Building CXX object CMakeFiles/hello.dir/main.cpp.o
    [ 66%] Building CXX object CMakeFiles/hello.dir/greeting.cpp.o
    [100%] Linking CXX executable hello
    [100%] Built target hello

```bash
./build/hello
```

Output:

    Hello, CMake

1. `cmake -S . -B build` reads the description here (`.`) and prepares
   the folder `build`. You need it once, and CMake repeats it by itself
   when the file changes.
2. `cmake --build build` compiles what has changed and links.

Everything that is generated ends up in `build/`. You can delete that
folder at any time. If you use Git, do not add it.

The first command is the slow one. CMake looks for a C++ compiler,
tests what it can do, and writes the instructions for the build into
`build/`. The lines that start with `--` report those steps. The exact
lines depend on the version of CMake and of the compiler.

### Only what changed

Chapter 20 showed the two steps behind every build: each `.cpp` file is
compiled into an object file, and the linker joins the object files
into a program. CMake keeps the object files in `build/`, so it can
skip the files that did not change. `touch` marks a file as changed
without changing its contents:

```bash
touch greeting.cpp
cmake --build build
```

Output:

    [ 33%] Building CXX object CMakeFiles/hello.dir/greeting.cpp.o
    [ 66%] Linking CXX executable hello
    [100%] Built target hello

```bash
cmake --build build
```

Output:

    [100%] Built target hello

```bash
touch greeting.h
cmake --build build
```

Output:

    [ 33%] Building CXX object CMakeFiles/hello.dir/greeting.cpp.o
    [ 66%] Building CXX object CMakeFiles/hello.dir/main.cpp.o
    [100%] Linking CXX executable hello
    [100%] Built target hello

| Changed | Compiled again | Linked again |
|---|---|---|
| `greeting.cpp` | `greeting.cpp` | yes |
| nothing | nothing | no |
| `greeting.h` | `main.cpp` and `greeting.cpp`, which both include it | yes |

CMake remembers which headers every `.cpp` file includes. A change in a
header recompiles every file that includes it, which is one more reason
to keep headers small. The more source files a program has, the more
time this saves: a change in one `.cpp` file always costs one compile
and one link, however large the program is.

### What CMake runs

`cmake --build build` does not compile anything itself. It runs `make`,
which runs the compiler. `--verbose` shows the commands. With nothing
changed there is nothing to run, so `touch` marks `greeting.cpp` as
changed first. Here only the two lines with the compiler are shown:

```bash
touch greeting.cpp
cmake --build build --verbose
```

Output:

    /usr/bin/c++   -std=c++20 -Wall -Wextra -pedantic -MD -MT CMakeFiles/hello.dir/greeting.cpp.o -MF CMakeFiles/hello.dir/greeting.cpp.o.d -o CMakeFiles/hello.dir/greeting.cpp.o -c /home/budi/Workspace/cpp/exercises/29/hello-cmake/greeting.cpp
    /usr/bin/c++ -Wl,--dependency-file=CMakeFiles/hello.dir/link.d CMakeFiles/hello.dir/main.cpp.o CMakeFiles/hello.dir/greeting.cpp.o -o hello

```bash
ls build
```

Output:

    CMakeCache.txt
    CMakeFiles
    Makefile
    cmake_install.cmake
    hello

```bash
cd ../../..
```

The first line compiles `greeting.cpp` into `greeting.cpp.o`, with
`-std=c++20` and the warnings from `CMakeLists.txt`. `-c` means
"compile only, do not link", as in Chapter 20. The second line links
the two object files into `hello`. `/usr/bin/c++` is another name for
`g++` on Ubuntu. These are the commands you used to type yourself.

In `build/`, `Makefile` is the file that CMake wrote for `make`, and
`CMakeCache.txt` stores the answers of the first step. The program
`hello` is there too, which is why it runs as `./build/hello`.

::: note
CMake can also build an optimised version. `cmake -S . -B release
-DCMAKE_BUILD_TYPE=Release` prepares a second folder, `release`, whose
build adds `-O3 -DNDEBUG`: faster code, and `assert` from Chapter 24
switched off. The `build` folder keeps its own settings, so both can
exist side by side.
:::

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
#include "check.h"
#include "text.h"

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

Each `check` line has the same form: call the function with input you
chose, and compare with `==` against the result you know is right.
`Parts{"a", "b", "c"}` builds the expected vector in place. Two vectors
are equal when they have the same length and the same elements in the
same order.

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
call. `inline` allows this code to be in a header, as Chapter 20
explains.

How does `check` know the line of the call, and not its own line? The
trick is the default argument. A default argument is filled in at the
place of the call, so `std::source_location::current()` is evaluated
in `text_test.cpp`, on the line of each `check`. Inside `check`,
`where.line()` then gives that line. This is why a failure points at
the check that failed, which is the line you want to look at.

`failures` is a global variable, also `inline`, so that it exists once
even if several test files include `check.h`. It counts, and does not
stop at the first failure. One run then lists everything that is
broken.

The exit status of the test program says whether all went well. CMake
brings a tool, **CTest**, that looks at it:

```cmake
add_library(text text.cpp)

enable_testing()
add_executable(text_test text_test.cpp)
target_link_libraries(text_test PRIVATE text)
add_test(NAME text COMMAND text_test)
```

`add_library` collects the code that the program and the tests share.
`target_link_libraries` adds it to the test.

| Command | Meaning |
|---|---|
| `add_library(text text.cpp)` | compile `text.cpp` once, into a library called `text` |
| `enable_testing()` | this project has tests |
| `add_executable(text_test text_test.cpp)` | the test is a program of its own, with its own `main` |
| `target_link_libraries(text_test PRIVATE text)` | link the library into the test |
| `add_test(NAME text COMMAND text_test)` | CTest runs `text_test` and calls the test `text` |

Above these lines, the `CMakeLists.txt` in `exercises/29/tested/` has
the same first lines as the one for `hello`, with one change for the
warnings: `add_compile_options(-Wall -Wextra -pedantic)`, in place of
`target_compile_options`. It gives the options to every target that
follows in the file, here the library and the test, so they need no
line each. Every `CMakeLists.txt` with tests, in this chapter and in
the final project, does the same.

A program and its tests both need `split`, but each needs its own
`main`. The library holds everything except `main`, and is compiled
only once. A real program would get a second `add_executable` with its
own `main.cpp`, linked to the same library. The final project is built
exactly like that.

The example is in its own folder, so change to it first:

```bash
cd exercises/29/tested
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The output of the two `cmake` commands is left out here; this is what
`ctest` prints.

Output:

    Test project /home/budi/Workspace/cpp/exercises/29/tested/build
        Start 1: text
    1/1 Test #1: text .............................   Passed    0.00 sec

    100% tests passed, 0 tests failed out of 1

    Total Test time (real) =   0.00 sec

Go back to `~/Workspace/cpp` afterwards:

```bash
cd ../../..
```

`--test-dir build` tells CTest where the build is.
`--output-on-failure` shows what a failing test printed, which is where
the messages of `check` appear. A passing test prints nothing, and
CTest only reports `Passed`.

## What to test

- A **normal** case.
- The **edges**: empty, one element, the first, the last, zero.
- **Wrong** input, if the function should handle it.
- Every **bug you fix**. First write a test that fails, then repair the
  code. The bug cannot come back unnoticed.

Look at the tests of `split`. Four of the five are about edges.

| Check | Kind | What could go wrong |
|---|---|---|
| `"a,b,c"` | normal | the basic loop |
| `"one"` | edge: no separator | the loop must still return one part |
| `"a,,b"` | edge: two separators in a row | the empty part in the middle could be lost |
| `""` | edge: empty text | the result must be one empty part, not none |
| `"a,"` | edge: separator at the end | the empty last part could be lost |

The header promises that `"a,,b"` has an empty part. The tests turn
that promise into something the computer checks. Bugs live at the
edges, because the normal case is the one you thought about while
writing the code.

Functions that return a result are easy to test. Functions that read and
print are not. That is the practical reason to keep the two apart, as
you have done since Chapter 12.

### Comparing doubles

`==` is fine for whole numbers and strings. For a `double` it is a
trap, because most decimal fractions cannot be stored exactly.
`exercises/29/01-float-compare.cpp`:

```cpp
bool close_to(double a, double b) {
    return std::abs(a - b) < 1e-9;
}

int main() {
    double sum = 0.1 + 0.2;
    std::cout << std::boolalpha;
    std::cout << "0.1 + 0.2 == 0.3:         " << (sum == 0.3) << "\n";
    std::cout << "close_to(0.1 + 0.2, 0.3): " << close_to(sum, 0.3) << "\n";
    std::cout.precision(17);
    std::cout << "0.1 + 0.2 is " << sum << "\n";
```

    0.1 + 0.2 == 0.3:         false
    close_to(0.1 + 0.2, 0.3): true
    0.1 + 0.2 is 0.30000000000000004

A `double` stores numbers in base 2, and 0.1 in base 2 has endless
digits, like 1/3 in base 10. The sum is a tiny bit off. Test results of
calculations with a tolerance, as `close_to` does. Values such as 2.5,
which are exact in base 2, can be compared with `==`, as the homework
does.

::: note
Larger projects use a testing library such as GoogleTest or Catch2. They
offer more, but the idea is the one shown here.
:::

## Writing the test first

Try it once: write the checks before the function. You have to decide
what the function should do, with an empty text for example, before you
think about how. The compiler and the tests then tell you when you are
done.

`exercises/29/test-first/` does this for a function that reads a score
from 0 to 100. The header comes first. It is the decision of what the
function does:

```cpp
#pragma once

#include <string_view>

// Reads a score from 0 to 100. Throws std::invalid_argument for anything
// else: no number, more than a number, or a number outside 0 to 100.
int parse_score(std::string_view text);
```

Then the tests, one or more for each promise of the header:

```cpp
bool refuses(std::string_view text) {
    try {
        parse_score(text);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}
```

`refuses` is the pattern for testing an exception: call the function in
a `try`, return `true` from the `catch`, and `false` if no exception
came. The result of `parse_score` is thrown away on purpose: only
whether it throws matters.

The first version of the function only has to compile, so that the
tests can run:

```cpp
int parse_score(std::string_view) {
    return 0;
}
```

This stub is `score-stub.cpp`. The folder's `CMakeLists.txt` builds
`score.cpp`, so keep a copy of the finished `score.cpp` under another
name, copy the stub over it, then build and run the tests:

```bash
cd exercises/29/test-first
cp score.cpp score-done.cpp
cp score-stub.cpp score.cpp
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The tests run and fail (the output of the two `cmake` commands is left
out):

Output:

    Test project /home/budi/Workspace/cpp/exercises/29/test-first/build
        Start 1: score
    1/1 Test #1: score ............................***Failed    0.00 sec
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:19: check failed
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:21: check failed
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:22: check failed
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:23: check failed
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:24: check failed
    /home/budi/Workspace/cpp/exercises/29/test-first/score_test.cpp:25: check failed


    0% tests passed, 1 tests failed out of 1

    Total Test time (real) =   0.00 sec

    The following tests FAILED:
    	  1 - score (Failed)
    Errors while running CTest

Six of the seven checks fail. Line 19 is the first check in `main`, the
one for `"88"`. Line 20 is missing: the check for `"0"` passes by
accident,
because the stub returns 0 for everything. That is normal: a test can
only prove that something is wrong, never that everything is right.
The line numbers lead to the checks, and each one says what still has
to be written. The real version:

```cpp
#include "score.h"

#include <charconv>
#include <stdexcept>
#include <string>

int parse_score(std::string_view text) {
    int value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end || value < 0 || value > 100) {
        throw std::invalid_argument("not a score: " + std::string(text));
    }
    return value;
}
```

That is the version in `score-done.cpp`. Put it back, build again and
run the tests (the build output is left out):

```bash
cp score-done.cpp score.cpp
cmake --build build
ctest --test-dir build --output-on-failure
```

Output:

    Test project /home/budi/Workspace/cpp/exercises/29/test-first/build
        Start 1: score
    1/1 Test #1: score ............................   Passed    0.00 sec

    100% tests passed, 0 tests failed out of 1

    Total Test time (real) =   0.00 sec

```bash
cd ../../..
```

The order of the work was: decide, test, write, until all checks pass.
When you later change `parse_score`, for example to accept a space at
the end, the old checks guard everything that already worked.

::: try-this
Break `split` on purpose: change `end - start` to `end`. Build and run
the tests, and see which checks notice it. Then change it back.
:::

::: try-this
Copy `score-stub.cpp` over `score.cpp` in `exercises/29/test-first/`
again; `score-done.cpp` keeps the finished version. Then make the checks pass one at a time: first `"88"`, then the edges,
then the ones that must be refused. Build and run `ctest` after each
step.
:::

::: try-this
In `exercises/29/hello-cmake/`, add a line with a mistake to
`greeting.cpp`, such as a missing `;`, and run `cmake --build build`.
The compiler message is the same as without CMake. Then fix it.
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
0. Only then write the function. There is no solution code for problem
3: your tests are the judge. For the Challenge, the solutions page shows
one possible answer.
:::

Stuck or finished? Open the
[homework solutions page](29-cmake-and-testing-solutions.html).
