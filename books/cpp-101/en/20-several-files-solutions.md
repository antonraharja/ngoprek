# 20. Several files — Homework solutions

The solution folders are in `exercises/20/homework/solutions/`.

## Problem 1 — Split it

**How to think about it.** The first line of each function, ended with a
semicolon, is its declaration. That goes in the header. The complete
functions move to the source file.

```cpp
#pragma once

#include <string>

std::string repeat(const std::string& text, int times);
std::string framed(const std::string& text);
```

`main.cpp` now includes `text.h` and no longer needs `<string>` itself.
Compile both source files:

    $ cd exercises/20/homework/solutions/01-split
    $ g++ -std=c++20 -Wall -Wextra -pedantic -o split main.cpp text.cpp
    $ ./split
    +----------+
    | Split me |
    +----------+

**Common mistakes.**

- Forgetting `#include "text.h"` in `text.cpp`. The file needs `<string>`
  from it, and the include also lets the compiler compare the
  declarations with the definitions.
- Putting `text.h` on the command line.

## Problem 2 — Linker error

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

**Common mistakes.**

- `void add(...)` in the source file without `Playlist::`. That is a new
  function that has nothing to do with the class, and it does not know
  `songs_`.
- Forgetting `const` after `current()` in one of the two places.

## Challenge — Your own library

Check yourself with these questions:

- Does the header start with `#pragma once` and include everything it
  uses?
- Can someone use the functions after reading only the header?
- Is there anything in the header that only `input.cpp` needs? Move it.
