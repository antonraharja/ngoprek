# 03. Hello, World

This is the first program, `exercises/03/01-hello.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, world!\n";
    return 0;
}
```

Compile it and run it from the `cpp-work` folder:

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o hello exercises/03/01-hello.cpp
    $ ./hello
    Hello, world!

Every example file has its own compile command in the comment at the top,
so you can copy it.

## Line by line

`#include <iostream>` brings in the part of the standard library that
handles input and output. Without it the compiler does not know what
`std::cout` is.

`int main() {` starts the **main function**. Every C++ program has
exactly one `main`, and the program starts there. The braces `{` and `}`
mark where it begins and ends.

`std::cout << "Hello, world!\n";` prints text:

- `std::cout` is the standard output, normally your terminal. It is
  pronounced "see-out", for *character output*.
- `<<` sends what is on its right to the output on its left.
- Text goes between double quotes and is called a **string**.
- `\n` is a **newline**. It ends the line of output.
- The semicolon `;` ends the statement.

`return 0;` ends the program and tells the system that it worked. In
`main` you may leave it out, and the result is the same. This book
writes it.

The `std::` in front of a name means it belongs to the **standard
library**, the large set of tools that comes with C++.

::: note
Many tutorials write `using namespace std;` so they can leave out
`std::`. It pulls in every name from the library, and those names can
clash with yours. This book writes `std::` each time, as most
professional code does.
:::

## More than one thing

Statements run from top to bottom. One statement can also print several
things, with `<<` between them. This is
`exercises/03/02-several-lines.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "First line\n";
    std::cout << "Same " << "line\n";
    std::cout << "Score: " << 10 + 5 << "\n";
    std::cout << "Two\nlines from one string\n";
    return 0;
}
```

Output:

    First line
    Same line
    Score: 15
    Two
    lines from one string

Look at `10 + 5`. It has no quotes, so C++ works it out and prints 15.
With quotes, `"10 + 5"` is just text and would be printed as it is.

The program only moves to a new line where there is a `\n`. Spaces are
not added for you either, which is why `"Score: "` ends with one.

::: try-this
Remove the first `\n` in this file, then compile and run it again. What
happens to the output? Remember that you must compile after every
change.
:::

## Escape sequences

Some characters cannot be typed directly between quotes. A backslash
starts an **escape sequence** for them:

| Write | Get |
|---|---|
| `\n` | a new line |
| `\t` | a tab |
| `\"` | a double quote |
| `\\` | a backslash |

When text has many backslashes or quotes, use a **raw string**:
`R"(...)"`. Everything between the parentheses is kept as typed.

```cpp
std::cout << "She said \"run\".\n";
std::cout << "Name:\tKeiko\n";
std::cout << "C:\\Games\n";
std::cout << R"(Raw strings keep \n and "quotes" as typed.)" << "\n";
```

Output:

    She said "run".
    Name:	Keiko
    C:\Games
    Raw strings keep \n and "quotes" as typed.

## Comments and layout

A **comment** is a note for people. The compiler ignores it:

```cpp
// One line. Everything after the two slashes is ignored.
std::cout << "Go\n";  // It can also follow code.

/* A block comment can
   cover several lines. */
```

A good comment says *why*, not *what*. `// print Go` above that line adds
nothing. `// the judge waits for this word` does.

The compiler also ignores extra spaces and blank lines. People do not.
Indent the code inside braces by four spaces and put one statement on
each line.

## Homework

The starter files are in `exercises/03/homework/`. They compile as they
are and print `TODO`.

::: homework
### Problem 1 — Introduce yourself

Open `exercises/03/homework/01-introduce-yourself.cpp`. Print three
lines: your name, your school, and one thing you want to build.

### Problem 2 — Print a quote

Open `exercises/03/homework/02-quote.cpp`. Print this line, including
the double quotes:

    "Slow is smooth," said Arif.

### Problem 3 — Receipt

Open `exercises/03/homework/03-receipt.cpp`. Print two items with prices
12000 and 8500, and a total. Make the program add the prices. Line up
the prices with tabs as well as you can.

### Challenge — One statement

Open `exercises/03/homework/04-one-statement.cpp`. Print this rocket
with a single `std::cout` statement:

       /\
      /  \
      |  |
      |__|
      /\/\
:::

Stuck or finished? Open the
[homework solutions page](03-hello-world-solutions.html).
