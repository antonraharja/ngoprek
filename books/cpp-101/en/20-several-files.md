# 20. Several files

Programs grow. In one file of 2000 lines nothing can be found, and every
small change compiles everything again. This chapter splits a program.

## Headers and source files

- A **header**, `.h`, contains **declarations**: what exists and how to
  call it.
- A **source file**, `.cpp`, contains the **definitions**: what it does.

The example is in `exercises/20/temperature/`. First the header,
`temperature.h`:

```cpp
namespace temperature {

double to_fahrenheit(double celsius);
double to_celsius(double fahrenheit);

}  // namespace temperature
```

Then `temperature.cpp`:

```cpp
namespace temperature {

double to_fahrenheit(double celsius) {
    return celsius * 9 / 5 + 32;
}

double to_celsius(double fahrenheit) {
    return (fahrenheit - 32) * 5 / 9;
}

}  // namespace temperature
```

And `main.cpp`, which uses it:

```cpp
#include "temperature.h"

#include <iostream>

int main() {
    std::cout << temperature::to_fahrenheit(100) << "\n";
    std::cout << temperature::to_celsius(50) << "\n";
    return 0;
}
```

`#include "temperature.h"` with quotes looks for your own file, next to
the one that includes it. `<iostream>` with angle brackets is for the
library.

Name all `.cpp` files when you compile, and never the headers:

    $ cd exercises/20/temperature
    $ g++ -std=c++20 -Wall -Wextra -pedantic -o temperature main.cpp temperature.cpp
    $ ./temperature
    212
    10

## What happens when you compile

An `#include` copies the text of the header into the file. Then g++ does
two separate jobs:

1. **Compile.** Each `.cpp` file is translated on its own. While
   translating `main.cpp`, the compiler only knows the declarations, and
   that is enough to check the calls.
2. **Link.** The pieces are joined into one program. Now every function
   that is called must really exist, once.

If a definition is missing, the compile step succeeds and the **linker**
complains. Here `temperature.cpp` was left out:

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o temperature main.cpp
    ...
    main.cpp:(.text+0x15): undefined reference to `temperature::to_fahrenheit(double)'
    ...

The real output is longer. Look for `undefined reference`. It means that
something was declared and used, but its definition was not found. The
usual causes are a forgotten `.cpp` file, or a definition whose
parameters differ from the declaration.

## The rules for headers

- Start every header with `#pragma once`. It prevents the same header
  from being copied twice into one file.
- Include what the header itself needs. If it uses `std::string`, it
  includes `<string>`.
- Never write `using namespace std;` in a header. It would affect every
  file that includes it.
- Do not define normal functions in a header. Two source files would
  then both contain them, and the linker reports a `multiple
  definition`.

## Namespaces

`namespace temperature { ... }` puts the names inside into a group. From
outside you write `temperature::to_celsius`, just like `std::sort`. Two
libraries can then both have a function `to_celsius` without a clash.
Small programs do not need one.

## Splitting a class

The class goes in the header and the longer function bodies in the
source file. From `exercises/20/counter/`:

```cpp
#include <map>
#include <string>

class WordCounter {
public:
    void add(const std::string& word);
    int count(const std::string& word) const;
    bool empty() const { return counts_.empty(); }

private:
    std::map<std::string, int> counts_;
};
```

```cpp
#include "counter.h"

void WordCounter::add(const std::string& word) {
    ++counts_[word];
}

int WordCounter::count(const std::string& word) const {
    return counts_.contains(word) ? counts_.at(word) : 0;
}
```

`WordCounter::add` means "the function `add` of `WordCounter`". `const`
must be repeated. Short functions, such as `empty`, may stay in the
class.

A reader who wants to use the class only needs the header. Think of it
as the instruction sheet.

::: note
C++20 also has **modules**, which are meant to replace headers over
time. Support in compilers and build tools is still uneven, and nearly
all existing code uses headers, so this book does too.
:::

::: try-this
In `exercises/20/temperature/`, add a function `to_kelvin(celsius)`.
First add only the declaration and a call, and look at the error. Then
add the definition.
:::

## Homework

Each problem has its own folder. Go into the folder before you compile.

::: homework
### Problem 1 — Split it

In `exercises/20/homework/01-split/`, everything is in `main.cpp`. Move
the two functions to `text.cpp`, with the declarations in `text.h`.

### Problem 2 — Linker error

The program in `exercises/20/homework/02-linker-error/` compiles but
does not link. Read the message, find the cause, and fix it.

### Problem 3 — Class in two files

Split the `Playlist` class in `exercises/20/homework/03-playlist/` into
`playlist.h` and `playlist.cpp`.

### Challenge — Your own library

Choose functions you have written in earlier chapters and use again,
such as `read_number` from Chapter 12. Put them in `input.h` and
`input.cpp`, and use them in a new program. There is no solution file
for this one.
:::

Stuck or finished? Open the
[homework solutions page](20-several-files-solutions.html).
