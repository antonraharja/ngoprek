# 20. Several files — Homework solutions

The solution folders are in `exercises/20/homework/solutions/`.

## Problem 1 — Split it

**How to think about it.** The first line of each function, ended with a
semicolon, is its declaration. That goes in the header. The complete
functions move to the source file.

Work in small steps, and compile after each one:

1. Create `text.h` with `#pragma once`, `#include <string>`, and the two
   declarations.
2. Create `text.cpp`. It includes `"text.h"`, and the two functions move
   there unchanged.
3. In `main.cpp`, delete the two functions and include `"text.h"`.
4. Compile with both source files on the command line.

```cpp
#pragma once

#include <string>

std::string repeat(const std::string& text, int times);
std::string framed(const std::string& text);
```

```cpp
#include "text.h"

std::string repeat(const std::string& text, int times) {
    std::string result;
    for (int i = 0; i < times; ++i) {
        result += text;
    }
    return result;
}

std::string framed(const std::string& text) {
    std::string line = "+" + repeat("-", static_cast<int>(text.size()) + 2) + "+\n";
    return line + "| " + text + " |\n" + line;
}
```

`framed` calls `repeat`. Both are in `text.cpp`, but the call would
also work if `repeat` were in a third file, because `text.h` declares
it.

`main.cpp` now includes `text.h` and no longer needs `<string>` itself.
Compile both source files:

```bash
cd exercises/20/homework/solutions/01-split
g++ -std=c++20 -Wall -Wextra -pedantic -o split main.cpp text.cpp
./split
```

Output:

    +----------+
    | Split me |
    +----------+

The header includes `<string>` because its declarations use
`std::string`. A header must compile on its own, whatever was included
before it. If `text.h` relied on `main.cpp` including `<string>` first,
it would break as soon as someone included it in a different order.

**Common mistakes.**

- Forgetting `#include "text.h"` in `text.cpp`. The file needs `<string>`
  from it, and with the include the compiler catches some mismatches
  between declarations and definitions, such as a different return
  type. Problem 2 shows a mismatch it does not catch.
- Putting `text.h` on the command line. g++ 15 accepts it without a
  message, but it is not needed: the header is already part of every
  `.cpp` file that includes it. Name only the `.cpp` files.
- Forgetting `text.cpp` on the command line. Every file compiles, and
  the linker reports `undefined reference` for `framed`.
- Leaving the old functions in `main.cpp` as well. Then both
  `main.cpp` and `text.cpp` define them, and the linker reports a
  `multiple definition`.

## Problem 2 — Linker error

**How to think about it.** A linker error has no line number, so first
find out what the linker was looking for, then look for it yourself.

This is what the build prints:

```bash
cd ../../02-linker-error
g++ -std=c++20 -Wall -Wextra -pedantic -o linker main.cpp area.cpp
```

Output:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/cccN6WB7.o: in function `main':
    main.cpp:(.text+0x15): undefined reference to `circle_area(double)'
    collect2: error: ld returned 1 exit status

The message says `undefined reference to 'circle_area(double)'`, yet
there is a `circle_area` in `area.cpp`. Compare the two lines closely:

```cpp
double circle_area(double radius);   // area.h
double circle_area(int radius) {     // area.cpp
```

The parameter types differ. For C++ these are two different overloads.
The one in the header has no definition. Make the parameter in
`area.cpp` a `double`.

The message shows the parameter types for exactly this reason. Read them
too, not only the name.

Why did `area.cpp` compile without a complaint? It includes `area.h`,
so the compiler saw both lines. But two functions with the same name
and different parameters are allowed: they are overloads, as in
Chapter 12. The compiler had no reason to think that one was meant to
be the other. Only the linker, which sees all the files, notices that
one is missing.

**Common mistakes.**

- Changing the header to `int radius` in place of fixing the source
  file. It links, but `circle_area(2.5)` then calculates with 2.
- Reading only the function name in the message, and looking for a
  missing file. The file is there. The parameter type is the clue.

### Looking inside the object files

*Detail; you can skip this section on a first reading.*

You can ask each object file what it has and what it needs. Run these
commands before you fix `area.cpp`. `nm` lists the names in an object
file, and `-C` shows them as C++ names:

```bash
g++ -std=c++20 -c area.cpp main.cpp
nm -C area.o
```

Output:

    0000000000000000 T circle_area(int)

```bash
nm -C main.o | grep circle
```

Output:

                     U circle_area(double)

`T` means "defined here": `area.o` has a `circle_area(int)`. `U` means
"needed, but not here": `main.o` needs a `circle_area(double)`. The two
names do not match, so the linker cannot connect them. The number in
front of the `T` is the position in the object file; it does not
matter here.

## Problem 3 — Class in two files

**How to think about it.** In the header, replace each body with a
semicolon. In the source file, write each function with `Playlist::` in
front.

```cpp
#pragma once

#include <string>
#include <vector>

class Playlist {
public:
    void add(const std::string& song);
    void next();
    std::string current() const;

private:
    std::vector<std::string> songs_;
    std::size_t position_ = 0;
};
```

```cpp
#include "playlist.h"

void Playlist::add(const std::string& song) {
    songs_.push_back(song);
}

void Playlist::next() {
    if (!songs_.empty()) {
        position_ = (position_ + 1) % songs_.size();
    }
}

std::string Playlist::current() const {
    return songs_.empty() ? "(empty)" : songs_[position_];
}
```

The header still includes `<string>` and `<vector>`, because the
private members use them, even though the function bodies moved away.
`playlist.cpp` needs nothing new: it gets both through `playlist.h`.

`main.cpp` does not change at all, except for the `#include`. That is
the point of a header: code that uses the class depends only on what is
declared there.

**Common mistakes.**

- `void add(...)` in the source file without `Playlist::`. That is a new
  function that has nothing to do with the class, and it does not know
  `songs_`.
- Forgetting `const` after `current()` in one of the two places.

Both mistakes give errors that are worth reading once. Here is the
first, with `current` written without `Playlist::`:

```cpp
std::string current() const {
    return songs_.empty() ? "(empty)" : songs_[position_];
}
```

```bash
cd ../solutions/03-playlist
g++ -std=c++20 -Wall -Wextra -pedantic -c playlist.cpp
```

Output:

    playlist.cpp:13:23: error: non-member function ‘std::string current()’ cannot have cv-qualifier
       13 | std::string current() const {
          |                       ^~~~~
    playlist.cpp: In function ‘std::string current()’:
    playlist.cpp:14:12: error: ‘songs_’ was not declared in this scope
       14 |     return songs_.empty() ? "(empty)" : songs_[position_];
          |            ^~~~~~
    playlist.cpp:14:48: error: ‘position_’ was not declared in this scope
       14 |     return songs_.empty() ? "(empty)" : songs_[position_];
          |                                                ^~~~~~~~~

The compiler sees a normal function named `current`. A normal function
cannot be `const`, because there is no object to keep unchanged, so the
first error is about the `const` ("cv-qualifier" is the compiler's word
for `const`). Then it does not know `songs_` and
`position_`, because outside the class these names do not exist.

And the second, with `Playlist::` but without `const`:

```cpp
std::string Playlist::current() {
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -c playlist.cpp
```

Output:

    playlist.cpp:13:13: error: no declaration matches ‘std::string Playlist::current()’
       13 | std::string Playlist::current() {
          |             ^~~~~~~~
    In file included from playlist.cpp:1:
    playlist.h:10:17: note: candidate is: ‘std::string Playlist::current() const’
       10 |     std::string current() const;
          |                 ^~~~~~~
    playlist.h:6:7: note: ‘class Playlist’ defined here
        6 | class Playlist {
          |       ^~~~~~~~

"No declaration matches" means that the class has no function with
exactly this form. The `note:` shows the one it does have, with
`const`. For the compiler, `current()` and `current() const` are two
different functions, so the `const` must be the same in both files.

Both errors come from changing the solution file `playlist.cpp`. Undo
the change afterwards, so that the solution compiles again.

## Challenge — Your own library

Check yourself with these questions:

- Does the header start with `#pragma once` and include everything it
  uses?
- Can someone use the functions after reading only the header?
- Is there anything in the header that only `input.cpp` needs? Move it.

A few more checks that catch common problems:

- Include `input.h` as the first `#include` in `input.cpp`. If the
  header forgot an include of its own, this is where it fails, while
  you still remember what the header needs.
- Put a short comment above each declaration: what the function does,
  and what it returns when the input is not valid. The header is the
  only part most users read.
- Compile a second, small program that uses only one function from the
  library. If it needs anything besides `input.h` and `input.cpp`, the
  library is not yet complete on its own.
