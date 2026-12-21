# 20. Several files

Programs grow. In one file of 2000 lines nothing can be found, and every
small change compiles everything again. This chapter splits a program.

Splitting helps in three ways:

- **Finding things.** A file `inventory.cpp` holds the inventory code.
  You do not scroll past the menu to find it.
- **Compiling less.** Each source file is compiled on its own. After a
  change in one file, only that file has to be compiled again. In a
  large project that is the difference between seconds and minutes.
- **Using code again.** A pair of files with a few useful functions can
  be copied into the next program, and a header tells the next reader
  what they offer.

The chapter has three ideas you need for the rest of the book:

1. Declarations go in a header, definitions in a source file.
2. Each source file is compiled on its own, and then the files are
   linked. A missing or doubled definition is therefore an error from
   the linker.
3. Headers follow a few rules, starting with `#pragma once`.

One part only adds detail: the
section "Seeing the copied text". It is marked; skip it on a first
reading if the chapter feels like a lot. The homework does not need it.

## Headers and source files

- A **header**, `.h`, contains **declarations**: what exists and how to
  call it.
- A **source file**, `.cpp`, contains the **definitions**: what it does.

A **declaration** is the first line of a function, ended with a
semicolon: its name, its parameters and its return type. That is all
the compiler needs to check a call. A **definition** adds the body.
You met the difference in Chapter 12, where a function was declared
before `main` and defined after it.

The example is in `exercises/20/temperature/`. First the header,
`temperature.h`:

```cpp
// Declarations: what the functions are called and what they need.
#pragma once

namespace temperature {

double to_fahrenheit(double celsius);
double to_celsius(double fahrenheit);

}  // namespace temperature
```

`#pragma once` keeps the header from being copied twice into the same
file; "Why #pragma once" below shows what goes wrong without it.
`namespace temperature { ... }` puts the two functions under the name
`temperature`, so a call is written `temperature::to_fahrenheit`, the
way library functions are written `std::...`. "Namespaces" below
explains it.

Then `temperature.cpp`:

```cpp
// Definitions: what the functions do.
#include "temperature.h"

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

`temperature.cpp` includes its own header too. Then the compiler sees
each declaration before its definition, and some mismatches are caught
in this file. A definition with the same parameters but a different
return type, such as `int to_fahrenheit(double celsius)`, is an error
here: `ambiguating new declaration`. A definition with different
parameter types is not: the compiler takes it for an overload
(Chapter 12), and only the linker notices that the declared function
was never defined. Homework 2 shows that case.

Name all `.cpp` files when you compile, and never the headers:

```bash
cd exercises/20/temperature
g++ -std=c++20 -Wall -Wextra -pedantic -o temperature main.cpp temperature.cpp
./temperature
```

Output:

    212
    10

Headers are not compiled on their own. They are only ever read as part
of a `.cpp` file that includes them.

::: warn
The play button of the VS Code extension (Chapter 2) compiles only the
file that is open. For a program in several files, that ends in
`undefined reference`: `main.cpp` was compiled, `temperature.cpp` was
not. Compile in the terminal, and name every `.cpp` file.

Do not work around it with `#include "temperature.cpp"` in `main.cpp`.
That builds as long as no other file includes `temperature.cpp` and it
is never compiled on its own. Once it is, its functions exist twice,
and the linker reports a `multiple definition`, as shown in "Why no
function bodies in a header" below. Include headers, never `.cpp`
files.
:::

## What happens when you compile

An `#include` copies the text of the header into the file. Then g++ does
two separate jobs:

1. **Compile.** Each `.cpp` file is translated on its own. While
   translating `main.cpp`, the compiler only knows the declarations, and
   that is enough to check the calls.
2. **Link.** The pieces are joined into one program. Now every function
   that is called must really exist, once.

### Seeing the copied text

*Detail; you can skip this section on a first reading.*

You can see the copying. `g++ -E` stops after handling the `#`
lines and prints what the compiler proper will read. For
`temperature.cpp`, with the lines that start with `#` filtered out by
`grep -v '^#'` (g++ adds such lines to say where each part came from),
and each run of empty lines squeezed into one by `cat -s`:

```bash
g++ -std=c++20 -E temperature.cpp | grep -v '^#' | cat -s
```

Output:

    namespace temperature {

    double to_fahrenheit(double celsius);
    double to_celsius(double fahrenheit);

    }

    namespace temperature {

    double to_fahrenheit(double celsius) {
        return celsius * 9 / 5 + 32;
    }

    double to_celsius(double fahrenheit) {
        return (fahrenheit - 32) * 5 / 9;
    }

    }

The first block is the text of `temperature.h`, pasted in place of the
`#include` line. The comments are gone, and so is `#pragma once`, which
was an instruction for this step. The output starts with three empty
lines, left out above. For a file that includes
`<iostream>`, the same command prints tens of thousands of lines, which
is why compiling even a small program takes a moment.

### One step at a time

The two jobs can also be run one at a time. `-c` means "compile only,
do not link". It writes an **object file**, `.o`, with the machine code
of one source file:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -c main.cpp
g++ -std=c++20 -Wall -Wextra -pedantic -c temperature.cpp
ls
```

Output:

    main.cpp
    main.o
    temperature
    temperature.cpp
    temperature.h
    temperature.o

```bash
g++ -o temperature main.o temperature.o
./temperature
```

Output:

    212
    10

`main.o` contains the code of `main` and a note saying "I need
`temperature::to_fahrenheit(double)` and `temperature::to_celsius(double)`
from somewhere". `temperature.o` contains those two functions. The last
`g++` line is the link: it joins the two object files and connects
each call to its function.

When you compile all files in one command, g++ does the same steps,
with temporary object files that it deletes afterwards. Build tools,
such as the CMake of Chapter 29, keep the object files. When you
change only `main.cpp`, they compile only `main.cpp` again and link the
new `main.o` with the old `temperature.o`.

If a definition is missing, the compile step succeeds and the **linker**
complains. Here `temperature.o` is left out of the link:

```bash
g++ -o temperature main.o
```

Output:

    /usr/bin/x86_64-linux-gnu-ld.bfd: main.o: in function `main':
    main.cpp:(.text+0x15): undefined reference to `temperature::to_fahrenheit(double)'
    /usr/bin/x86_64-linux-gnu-ld.bfd: main.cpp:(.text+0x54): undefined reference to `temperature::to_celsius(double)'
    collect2: error: ld returned 1 exit status

Read it line by line:

- The first word is the linker, the program that does the link step.
  Its name depends on the system; on yours it may be `/usr/bin/ld`.
- `main.o: in function 'main'` says where the missing function was
  needed: in `main`, in the object file from `main.cpp`.
- `undefined reference to 'temperature::to_fahrenheit(double)'` names
  what is missing, with its namespace and parameter types.
- `main.cpp:(.text+0x15)` is a position in the machine code of
  `main.cpp`, not a line number. The linker works with object files and
  no longer knows the lines of the source.
- `collect2: error: ld returned 1 exit status` only says that the link
  failed. The reason is in the lines above it.

`undefined reference` means that something was declared and used, but
its definition was not found. The usual causes are a forgotten `.cpp`
file, or a definition whose parameters differ from the declaration.

The two kinds of error are easy to tell apart:

| Error from | Looks like | Means |
|---|---|---|
| the compiler | `main.cpp:7:5: error: ...` | something in one file is wrong; there is a line number |
| the linker | `undefined reference`, `multiple definition` | the files do not fit together; no line number |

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

Each rule comes from a real problem. The next two sections show the
first and the last.

### Why #pragma once

A header is often included twice without anyone meaning to. In
`exercises/20/no-guard/`, `line.h` includes `point.h`, because a line
is made of points. `main.cpp` uses both, so it includes both:

```cpp
#include "point.h"

struct Line {
    Point start;
    Point end;
};
```

```cpp
#include "line.h"
#include "point.h"
```

`point.h` has no `#pragma once`. After the copying, `main.cpp` contains
`struct Point` twice:

```bash
cd ../no-guard
g++ -std=c++20 -Wall -Wextra -pedantic -o no-guard main.cpp
```

Output:

    In file included from main.cpp:8:
    point.h:4:8: error: redefinition of ‘struct Point’
        4 | struct Point {
          |        ^~~~~
    In file included from line.h:1,
                     from main.cpp:7:
    point.h:4:8: note: previous definition of ‘struct Point’
        4 | struct Point {
          |        ^~~~~

The note shows the path of the first copy: from `point.h`, included by
`line.h`, included by `main.cpp` at line 7. A type may be defined only
once in each source file. Add `#pragma once` as the first line of
`point.h`, and the second `#include` is skipped.

Older code, and code that must work with every compiler, uses an
**include guard** in place of `#pragma once`:

```cpp
#ifndef POINT_H
#define POINT_H

struct Point {
    int x = 0;
    int y = 0;
};

#endif
```

The first time, `POINT_H` is not defined, so the text is used and
`POINT_H` gets defined. The second time, everything between `#ifndef`
and `#endif` is skipped. The effect is the same. You will see both
forms; this book uses `#pragma once`, which every common compiler
supports.

### Why no function bodies in a header

In `exercises/20/multiple-definition/`, the function `twice` is defined
in a header, and two source files include it:

```cpp
#pragma once

int twice(int x) {
    return 2 * x;
}
```

```bash
cd ../multiple-definition
g++ -std=c++20 -Wall -Wextra -pedantic -o multiple main.cpp report.cpp
```

Output:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccpI0CB7.o: in function `twice(int)':
    report.cpp:(.text+0x0): multiple definition of `twice(int)'; /tmp/cciZ4WMj.o:main.cpp:(.text+0x0): first defined here
    collect2: error: ld returned 1 exit status

Each source file compiled fine. `#pragma once` does not help here,
because it works inside one source file, and these are two. So the
object file of `main.cpp` contains `twice`, and so does the one of
`report.cpp`. The linker finds two functions with the same name and
does not know which to use. The names like `/tmp/cc...o` are the
temporary object files of the one-command build.

There are two fixes:

- Move the body to a source file, `helpers.cpp`, and keep only the
  declaration in the header. This is the normal way.
- Mark the function `inline`: `inline int twice(int x) { ... }`. That
  tells the linker that identical copies are allowed and that it may
  keep one. Use it for very short functions.

Member functions written inside a class body are `inline`
automatically. That is why a class in a header may contain short
function bodies, as in the next section.

What may go in a header, and what may not:

| In a header | Allowed |
|---|---|
| declarations of functions | yes |
| `struct` and `class` definitions | yes, with `#pragma once` |
| short member functions inside the class | yes, they are `inline` |
| `constexpr` constants | yes |
| `#include` of what the header uses | yes |
| normal function bodies | no, unless marked `inline` |
| `using namespace ...;` | no |

## Namespaces

`namespace temperature { ... }` puts the names inside into a group. From
outside you write `temperature::to_celsius`, just like `std::sort`. Two
libraries can then both have a function `to_celsius` without a clash.
Small programs do not need one.

From `exercises/20/01-namespaces.cpp`:

```cpp
namespace metric {

double speed_limit() {
    return 100;  // km/h
}

}  // namespace metric

namespace imperial {

double speed_limit() {
    return 62;  // mph
}

}  // namespace imperial

namespace game::physics {

double gravity() {
    return 9.81;
}

}  // namespace game::physics

int main() {
    std::cout << metric::speed_limit() << " km/h\n";
    std::cout << imperial::speed_limit() << " mph\n";

    using game::physics::gravity;
    std::cout << gravity() << " m/s2\n";
```

    100 km/h
    62 mph
    9.81 m/s2

- `metric::speed_limit` and `imperial::speed_limit` have the same name
  but live in different namespaces, so they do not clash.
- `game::physics` is a namespace inside a namespace. Writing it as
  `namespace game::physics { ... }` is the short form.
- `using game::physics::gravity;` brings one name into the current
  scope, so the code can write `gravity()`. Inside a function or a
  `.cpp` file, that is fine. It is limited to one name, and you can see
  where it comes from.

The comment after the closing brace, `// namespace metric`, is only for
the reader. A namespace can be hundreds of lines long, and the brace
alone does not say what it closes.

A namespace is also part of the full name of a function. That is why
the linker message above said `temperature::to_fahrenheit(double)`. If
the header puts a function in a namespace and the source file forgets
the namespace, they declare two different functions, and the linker
reports an `undefined reference`.

## Splitting a class

The class goes in the header and the longer function bodies in the
source file. From `exercises/20/counter/`:

```cpp
#pragma once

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

Without `WordCounter::` in front, `count` in `counter.cpp` would be a
new, separate function outside the class. The compiler reports two
errors. The first is about the `const` after the parameters, which only
a member function can have ("cv-qualifier" is the compiler's word for
`const`). The second says that the function does not know `counts_`:

    counter.cpp:7:36: error: non-member function ‘int count(const std::string&)’ cannot have cv-qualifier
        7 | int count(const std::string& word) const {
          |                                    ^~~~~
    counter.cpp: In function ‘int count(const std::string&)’:
    counter.cpp:8:12: error: ‘counts_’ was not declared in this scope; did you mean ‘count’?
        8 |     return counts_.contains(word) ? counts_.at(word) : 0;
          |            ^~~~~~~
          |            count

The solutions page of this chapter explains the same two errors for
the homework.

The private members stay in the header. That may look strange, because
users of the class cannot touch them anyway. The reason is that the
compiler must know the size of a `WordCounter` wherever one is created,
and the size depends on the members.

A reader who wants to use the class only needs the header. Think of it
as the instruction sheet. `main.cpp` includes it and uses the class
like any other:

```cpp
#include "counter.h"

#include <iostream>

int main() {
    WordCounter counter;
    counter.add("cat");
    counter.add("dog");
    counter.add("cat");
    std::cout << counter.count("cat") << " " << counter.count("bird") << "\n";
    return 0;
}
```

```bash
cd ../counter
g++ -std=c++20 -Wall -Wextra -pedantic -o counter main.cpp counter.cpp
./counter
```

Output:

    2 0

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

::: try-this
In `exercises/20/no-guard/`, add `#pragma once` to `point.h` and
compile again. Then, in `exercises/20/multiple-definition/`, fix the
build both ways: once with `inline`, once with a new `helpers.cpp`.
Remember to add `helpers.cpp` to the compile command.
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
