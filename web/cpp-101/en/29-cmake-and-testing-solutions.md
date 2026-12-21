# 29. CMake and testing — Homework solutions

The solution folders are in `exercises/29/homework/solutions/`.

## Problem 1 — Your first CMakeLists.txt

**How to think about it.** Copy the one from the chapter. Two things
change: the name, and the list of source files.

Look at the folder first: `main.cpp`, `temperature.cpp` and
`temperature.h`. Only the `.cpp` files go into `add_executable`. The
header is found through the `#include` in each `.cpp` file, so it does
not have to be listed.

```cmake
cmake_minimum_required(VERSION 3.22)
project(temperature LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(temperature main.cpp temperature.cpp)
target_compile_options(temperature PRIVATE -Wall -Wextra -pedantic)
```

The target is called `temperature`, so `target_compile_options` must
name `temperature` too. The name in `project` may differ from the name
of the program. It names the whole project, which can have several
targets.

```bash
cd exercises/29/homework/solutions/01-cmake
cmake -S . -B build
cmake --build build
```

The output of the first command is left out:

Output:

    [ 33%] Building CXX object CMakeFiles/temperature.dir/main.cpp.o
    [ 66%] Building CXX object CMakeFiles/temperature.dir/temperature.cpp.o
    [100%] Linking CXX executable temperature
    [100%] Built target temperature

```bash
./build/temperature
```

Output:

    212

```bash
cd ../../../../..
```

100 degrees Celsius is 212 degrees Fahrenheit, so the program works.

**Common mistakes.**

- Forgetting `temperature.cpp`. That gives the `undefined reference` of
  Chapter 20.
- Typing `cmake` without `-B build`. The generated files then land
  between your source files.
- Running `cmake -S . -B build` in the wrong folder.

Here is the first mistake. Say the `CMakeLists.txt` you wrote in the
homework folder is the one above, but with
`add_executable(temperature main.cpp)`. The output below is from a new
`build` folder. If one is left from an earlier build, `main.cpp` is
already compiled and the first line is missing; delete the folder
with `rm -r build` to see the same lines. Configure and build:

```bash
cd exercises/29/homework/01-cmake
cmake -S . -B build
cmake --build build
```

The build fails (the output of the first command is left out):

Output:

    [ 50%] Building CXX object CMakeFiles/temperature.dir/main.cpp.o
    [100%] Linking CXX executable temperature
    /usr/bin/x86_64-linux-gnu-ld.bfd: CMakeFiles/temperature.dir/main.cpp.o: in function `main':
    main.cpp:(.text+0x15): undefined reference to `to_fahrenheit(double)'
    collect2: error: ld returned 1 exit status
    gmake[2]: *** [CMakeFiles/temperature.dir/build.make:101: temperature] Error 1
    gmake[1]: *** [CMakeFiles/Makefile2:87: CMakeFiles/temperature.dir/all] Error 2
    gmake: *** [Makefile:91: all] Error 2

```bash
cd ../../../..
```

The compiler step works: `main.cpp` compiles, because the header
declares `to_fahrenheit`. The link fails, because no object file
contains the function. The lines that start with `gmake` come from
`make`, which reports that the step failed. On some systems they start
with `make` in place of `gmake`. Read the linker message
above them, as in Chapter 20.

And the third mistake, in `exercises/29`, which has no
`CMakeLists.txt`:

```bash
cd exercises/29
cmake -S . -B build
```

Output:

    CMake Error: The source directory "/home/budi/Workspace/cpp/exercises/29" does not appear to contain CMakeLists.txt.
    Specify --help for usage, or press the help button on the CMake GUI.

```bash
cd ../..
```

CMake says where it looked. Go to the folder that holds the
`CMakeLists.txt` and try again.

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
sorts nor averages. Add the three new checks below the first one in
`exercises/29/homework/02-find-the-bug/median_test.cpp`, so that they
are lines 8 to 10, and leave `median.cpp` as it is. Then configure,
build and test:

```bash
cd exercises/29/homework/02-find-the-bug
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The output of the two `cmake` commands is left out:

Output:

    Test project /home/budi/Workspace/cpp/exercises/29/homework/02-find-the-bug/build
        Start 1: median
    1/1 Test #1: median ...........................***Failed    0.00 sec
    /home/budi/Workspace/cpp/exercises/29/homework/02-find-the-bug/median_test.cpp:8: check failed
    /home/budi/Workspace/cpp/exercises/29/homework/02-find-the-bug/median_test.cpp:9: check failed


    0% tests passed, 1 tests failed out of 1

    Total Test time (real) =   0.00 sec

    The following tests FAILED:
    	  1 - median (Failed)
    Errors while running CTest

```bash
cd ../../../..
```

Trace the original, which returns the element at position
`size / 2` without sorting:

| Check | Values | `size / 2` | Returned | Expected |
|---|---|---|---|---|
| line 7 | `{1, 2, 3}` | 1 | 2 | 2 |
| line 8 | `{3, 1, 2}` | 1 | 1 | 2 |
| line 9 | `{4, 1, 3, 2}` | 2 | 3 | 2.5 |
| line 10 | `{7}` | 0 | 7 | 7 |

The first check passes by luck: the values were already sorted and
odd in number. The repaired version:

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

For `{4, 1, 3, 2}`, sorting gives `{1, 2, 3, 4}`. `middle` is 2, the
size is even, so the result is the average of positions 1 and 2:
`(2 + 3) / 2 = 2.5`. 2.5 is exact in a `double`, so the `==` in the
test is safe here, unlike `0.1 + 0.2` in the chapter.

A test that passes proves only what it checks.

**Common mistakes.**

- Fixing only the sorting. Then the check for `{4, 1, 3, 2}` still
  fails, and `check` names its line.
- `values[middle - 1]` for an odd size. The middle element of 3 values
  is at position 1, which is `3 / 2`, not `3 / 2 - 1`.
- `(values[middle - 1] + values[middle]) / 2` written with `int`s. For
  `double`, the division keeps the fraction. With whole numbers, the
  same line would give 2.

## Problem 3 — Test something of yours

Useful checks for `is_palindrome`: the empty text, one letter, an even
and an odd length, and a word in which only the middle pair differs. For
`trim`: no spaces, spaces only, spaces inside the text, and an empty
text.

**How to think about it.** The folder has the same shape as
`exercises/29/tested/`: a header with the declaration, a source file
with the body, `check.h`, a test file with a `main` full of checks, and
a `CMakeLists.txt` with `add_library`, `add_executable`,
`target_link_libraries` and `add_test`. Copy that `CMakeLists.txt` and
change the names.

Then go through the edges one by one and write down the answer before
you write the check. For `trim`, decide: is `"  "` trimmed to `""`? Is
a tab a space? Whatever you decide, a check records it.

A useful exercise: before running the tests, break the function on
purpose in one way, such as starting a loop at 1 in place of 0, and
see whether one of your checks notices. If none does, a check is
missing.

## Challenge — Test first

Good cases are 1, 4, 9, 14, 40, 90, 400, 1994 (`MCMXCIV`) and 2026. One
way to write the function: keep a list of values and symbols from large
to small, including 900, 400, 90, 40, 9 and 4. While the number is at
least as large as the value, add the symbol and subtract the value.

**How to think about it.** Each case on the list tests one rule: 1 the
simplest symbol, 4 and 9 the subtraction rule, 14 a subtraction pair after a
symbol, 40 and 90 the subtraction rule for tens, 400 for
hundreds, 1994 almost every rule at once, and 2026 a normal year.

Follow the method for 1994, with the list 1000, 900, 500, 400, 100, 90,
50, 40, 10, 9, 5, 4, 1:

| Number left | Largest value that fits | Symbol added | Text so far |
|---|---|---|---|
| 1994 | 1000 | `M` | `M` |
| 994 | 900 | `CM` | `MCM` |
| 94 | 90 | `XC` | `MCMXC` |
| 4 | 4 | `IV` | `MCMXCIV` |
| 0 | | | done |

For 0 there is no Roman number. Returning an empty text, throwing
`std::invalid_argument` and returning a `std::optional` are all
defensible. What counts is that a test records your decision.

The same goes for negative numbers and for very large ones. Romans had
no symbol above `M` in everyday use, so 4000 would be `MMMM`. You may
allow it, or refuse everything above 3999. Decide, and write a check.

One possible answer is in `exercises/29/homework/solutions/04-to-roman/`.
Look at it only after your own tests run. It refuses 0, negative
numbers and everything above 3999 with `std::invalid_argument`, and
tests that with `refuses`, the pattern from `exercises/29/test-first/`.
The checks, one or more for each rule above:

```cpp
int main() {
    check(to_roman(1) == "I");  // the simplest symbol
    check(to_roman(4) == "IV");  // subtraction
    check(to_roman(9) == "IX");
    check(to_roman(14) == "XIV");  // X, then a subtraction pair
    check(to_roman(40) == "XL");  // tens
    check(to_roman(90) == "XC");
    check(to_roman(400) == "CD");  // hundreds
    check(to_roman(1994) == "MCMXCIV");  // almost every rule
    check(to_roman(2026) == "MMXXVI");  // a normal year
    check(to_roman(3999) == "MMMCMXCIX");  // the largest
    check(refuses(0));  // wrong input
    check(refuses(-5));
    check(refuses(4000));
    return failures == 0 ? 0 : 1;
}
```

```bash
cd exercises/29/homework/solutions/04-to-roman
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The test passes (the output of the two `cmake` commands is left out):

Output:

    Test project /home/budi/Workspace/cpp/exercises/29/homework/solutions/04-to-roman/build
        Start 1: roman
    1/1 Test #1: roman ............................   Passed    0.00 sec

    100% tests passed, 0 tests failed out of 1

    Total Test time (real) =   0.00 sec

```bash
cd ../../../../..
```

If your tests decide differently for 0 or 4000, they are not wrong.
They record another decision.
