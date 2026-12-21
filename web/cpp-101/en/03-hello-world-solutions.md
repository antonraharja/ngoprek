# 03. Hello, World — Homework solutions

The solution files are in `exercises/03/homework/solutions/`.

## Problem 1 — Introduce yourself

**How to think about it.** Three lines of output, so three statements,
each ending its line with `\n`.

```cpp
#include <iostream>

int main() {
    std::cout << "My name is Keiko.\n";
    std::cout << "I study at SMA 3 Bandung.\n";
    std::cout << "I want to build a chess game.\n";
    return 0;
}
```

**Common mistakes.**

- Forgetting `\n`. The sentences run together on one line.
- Putting the `\n` outside the quotes. It is part of the text.

## Problem 2 — Print a quote

**How to think about it.** A `"` ends the string. To print one, write
`\"`. The line has two, and the string itself still needs its own pair
around everything.

```cpp
#include <iostream>

int main() {
    std::cout << "\"Slow is smooth,\" said Arif.\n";
    return 0;
}
```

A raw string also works: `R"("Slow is smooth," said Arif.)"`. Then `\n`
must go in a separate normal string, because a raw string would print
the backslash.

## Problem 3 — Receipt

**How to think about it.** Numbers without quotes are calculated. Put
the sum after its own `<<`.

```cpp
#include <iostream>

int main() {
    std::cout << "Noodles\t" << 12000 << "\n";
    std::cout << "Iced tea\t" << 8500 << "\n";
    std::cout << "Total\t" << 12000 + 8500 << "\n";
    return 0;
}
```

Output:

    Noodles	12000
    Iced tea	8500
    Total	20500

The prices do not line up. A tab moves to the next multiple of eight
columns, and `Iced tea` is already eight characters long, so its price
lands one stop further. Chapter 8 shows how to set exact column widths.

**Common mistakes.**

- Writing `"12000 + 8500"` in quotes, which prints the sum as text.

## Challenge — One statement

**How to think about it.** One statement can contain many `<<` and can
continue over several lines. It ends at the semicolon, so there must be
only one. Each `\` in the picture is written `\\`.

```cpp
#include <iostream>

int main() {
    std::cout << "   /\\\n"
              << "  /  \\\n"
              << "  |  |\n"
              << "  |__|\n"
              << "  /\\/\\\n";
    return 0;
}
```

**Common mistakes.**

- A semicolon at the end of every line. The next line then starts with
  `<<` and nothing on its left, which is an error.
- Writing `/\` as `"/\"`. The `\"` is an escaped quote, so the string
  never ends.
