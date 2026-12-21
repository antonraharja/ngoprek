# 03. Hello, World

This is the first program, `exercises/03/01-hello.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, world!\n";
    return 0;
}
```

Compile it and run it from the `~/Workspace/cpp` folder:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o hello exercises/03/01-hello.cpp
./hello
```

Output:

    Hello, world!

Every example file has its own compile command in the comment at the top,
so you can copy it. The listings in the book leave that comment out, so
a line number in a compiler message is larger than the line's place in
the listing. Chapter 4 shows how to find the line.

Printing one line is a small result, but this program already has the
parts that every C++ program in this book has: an `#include` line, a
`main` function, statements that end in semicolons, and a `return`. This
chapter goes through each of them, and then shows how to print more
than one line and characters that are hard to type.

The chapter has five ideas you need for the rest of the book: the parts
of a program listed above, compiling again after every change, printing
with `<<` and `\n`, escape sequences such as `\"` and `\\`, and
comments. Two
parts only add detail: the section "What the compiler made" and the
paragraph on raw strings that end with characters of your own. Both are
marked; skip them on a first reading if the chapter feels like a lot.
The homework does not need them.

## What the compiler made

*Detail; you can skip this section on a first reading.*

The compile command read one file and wrote another. Compare their
sizes with `wc -c`, which counts the bytes in a file:

```bash
wc -c exercises/03/01-hello.cpp hello
```

Output:

      248 exercises/03/01-hello.cpp
    16120 hello
    16368 total

The source file is a few hundred bytes of text you can read. The
program is much larger, and it is not text. It is machine code, plus
the information Linux needs to load it and to connect it to the
standard library's code. Opening it in an editor shows mostly
unreadable symbols. You never edit the program; you edit the source and
compile again.

## Compile after every change

The program is a copy of what the source said at the moment you
compiled it. Changing the source does not change the program. This
session copies the example, compiles and runs it, then changes the
copy. `cp` copies a file: here `exercises/03/01-hello.cpp` to a new
file `greet.cpp` in the current folder, so the example itself stays as
it is.

```bash
cp exercises/03/01-hello.cpp greet.cpp
g++ -std=c++20 -Wall -Wextra -pedantic -o greet greet.cpp
./greet
```

Output:

    Hello, world!

```bash
sed -i 's/world/Budi/' greet.cpp
./greet
```

Output:

    Hello, world!

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o greet greet.cpp
./greet
```

Output:

    Hello, Budi!

The `sed` command replaces `world` with `Budi` inside `greet.cpp`. It
does the same as opening the file in the editor, changing the word and
saving. The first `./greet` after the change still prints the old
greeting, because the program was not compiled again. Only after the
second `g++` does the new text appear.

When a change seems to have no effect, this is the first thing to
check: did you save the file, and did you compile it again? In the
usual cycle, where you compile, run, and then change the file in the
editor, pressing **Up** twice in the terminal brings back the compile
command, so the habit costs a few key presses.

## Your own file

The examples are files that came in the zip. Your own programs are new
files that you create. Make one in `~/Workspace/cpp`, next to the folders:

```bash
code my-hello.cpp
```

VS Code opens an empty tab named `my-hello.cpp`. The file appears on
disk the first time you save it. **File > New File** or the **New
File** button at the top of the Explorer pane do the same; give the
file a name that ends in `.cpp`.

Type the program from the top of this chapter into the tab, save it
with **Ctrl + S**, and compile it under its own name:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o my-hello my-hello.cpp
./my-hello
```

Output:

    Hello, world!

Type the code rather than copying it from a document, a chat or a PDF.
Those often turn `"` into curly quotes, `“` and `”`, which look almost
the same and which g++ does not accept. Chapter 4 shows the message.

## Line by line

`#include <iostream>` brings in the part of the standard library that
handles input and output. Without it the compiler does not know what
`std::cout` is.

`#include` is handled before the rest of the compiling: it copies the
contents of another file, a **header**, into your file at that spot.
The header `<iostream>` contains the descriptions of `std::cout` and
everything related to it. The angle brackets mean it is one of the
standard library's own headers. Lines that start with `#` are
instructions to this first step, not C++ statements, so they do not end
with a semicolon.

`int main() {` starts the **main function**. Every C++ program has
exactly one `main`, and the program starts there. The braces `{` and `}`
mark where it begins and ends.

- `main` is the name. It must be written exactly like this, in
  lowercase. C++ treats `Main` and `main` as two different names.
- `int` says that `main` gives back a whole number when it finishes.
  The next part of this section shows where that number goes.
- `()` is the list of inputs the function takes. Here it is empty.
  Chapter 12 shows how functions take inputs.

`std::cout << "Hello, world!\n";` prints text:

- `std::cout` is the standard output, normally your terminal. It is
  pronounced "see-out", for *character output*.
- `<<` sends what is on its right to the output on its left.
- Text goes between double quotes and is called a **string**.
- `\n` is a **newline**. It ends the line of output.
- The semicolon `;` ends the statement.

A **statement** is one complete instruction. The semicolon is how the
compiler knows where one statement ends and the next one begins. It is
not the end of the line that matters: a statement can run over several
lines, and the compiler only stops at the `;`.

`return 0;` ends the program and tells the system that it worked. In
`main` you may leave it out, and the result is the same. This book
writes it.

The `std::` in front of a name means it belongs to the **standard
library**, the large set of tools that comes with C++.

More exactly, `std` is a **namespace**: a named group of names, so that
names from different libraries cannot clash. `::` means "the name
inside". `std::cout` is "the `cout` inside `std`". A library for
drawing could have its own `cout` in its own namespace, and the two
would not be confused.

::: note
Many tutorials write `using namespace std;` so they can leave out
`std::`. It pulls in every name from the library, and those names can
clash with yours. This book writes `std::` each time, as most
professional code does.
:::

### The exit code

The number `main` returns is the program's **exit code**. The shell
keeps it after the program ends, and `echo $?` prints the exit code of
the last command. 0 means success, and any other number means that
something went wrong. `exercises/03/04-exit-code.cpp` returns 1:

```cpp
#include <iostream>

int main() {
    std::cout << "Something went wrong.\n";
    return 1;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o exit-code exercises/03/04-exit-code.cpp
./hello; echo $?
```

Output:

    Hello, world!
    0

```bash
./exit-code; echo $?
```

Output:

    Something went wrong.
    1

The `;` between the two commands runs them one after the other on the
same line. `echo $?` must come right after the program, because the
next command replaces the exit code with its own.

A person reading the output does not see the exit code. It is for
other programs. A script that compiles and runs many programs, for
example, checks it to know whether each step worked. `g++` itself
returns a non-zero exit code when the file has errors.

::: try-this
Compile `exercises/03/01-hello.cpp` again, and add `; echo $?` to the
end of the compile command. Then misspell the file name in the same
command and run it again. Which exit codes does g++ give?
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

The difference is between **text** and **a value**. Anything between
quotes is text: the compiler copies its characters to the output and
does not look at what they mean. `10 + 5` without quotes is a
calculation, done when the program runs. The `"Score: "` and the `15`
are then printed one after the other.

The program only moves to a new line where there is a `\n`. Spaces are
not added for you either, which is why `"Score: "` ends with one.

Each `<<` adds one more piece to the same output. The pieces are
printed in order, from left to right, with nothing between them. The
second statement prints `"Same "` and `"line\n"` as one line, because
the first piece has no `\n`. The last statement shows the opposite: one
string can hold several lines, because `\n` may appear anywhere in it.

::: try-this
Remove the first `\n` in this file, then compile and run it again. What
happens to the output? Remember that you must compile after every
change.
:::

### The last newline

If the last thing a program prints does not end with `\n`, the
terminal's prompt appears on the same line, right after the output,
so the last line looks like `Hello, world!` with your
`budi@laptop:~/Workspace/cpp$` stuck to its end. Nothing is broken, but it
is hard to read. End every line of output with `\n`, the last
one too.

::: note
Code found online often ends lines with `std::endl` instead of `\n`,
as in `exercises/03/08-endl.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "With a newline character\n";
    std::cout << "With std::endl" << std::endl;
    return 0;
}
```

Output:

    With a newline character
    With std::endl

The output is the same. `std::endl` writes a newline and then also
**flushes** the output: it makes sure everything printed so far has
been passed on to the terminal immediately, instead of a little later
in a larger batch. For ordinary output that is not needed, and doing it
on every line can make a program that prints a lot slower. This book
uses `\n`.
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

The problem is that the quote has a job in the code. A `"` ends the
string, so a `"` that should be printed needs a different spelling. The
backslash says "the next character is not what it normally is". Once
the backslash has that job, a backslash that should be printed needs a
different spelling too, and that is `\\`.

The escape sequence is two characters in the source and one in the
output. `"\""` is a string with one character in it, a double quote.

When text has many backslashes or quotes, use a **raw string**:
`R"(...)"`. Everything between the parentheses is kept as typed.
`exercises/03/03-escapes.cpp` uses all of them:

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

The tab in `Name:\tKeiko` does not print a fixed number of spaces. It
moves to the next tab stop, which in most terminals is every eight
columns. That is why a tab is useful for lining up a short column of
words, and why it fails when a word fills a whole stop: a word of eight
characters or more pushes the tab on to the stop after.

### A single backslash

Windows writes folder paths with backslashes. Writing one directly in a
string, as in `exercises/03/06-unknown-escape.cpp`, does not do what it
seems to:

```cpp
#include <iostream>

int main() {
    std::cout << "C:\Games\new\n";
    return 0;
}
```

g++ warns. Line 10 of the file is the `std::cout` line; the comment at
the top of the file takes up the lines before it.

    exercises/03/06-unknown-escape.cpp: In function ‘int main()’:
    exercises/03/06-unknown-escape.cpp:10:18: warning: unknown escape sequence: ‘\G’
       10 |     std::cout << "C:\Games\new\n";
          |                  ^~~~~~~~~~~~~~~~

The program still compiles. Run it with `./unknown-escape`.

Output:

    C:Games
    ew

Two things went wrong. `\G` is not an escape sequence that C++ knows,
so g++ warns and keeps only the `G`. `\n` *is* one, so the `n` of `new`
became a line break, and there is no warning for it. The second mistake
is the worse one: nothing tells you about it. Every backslash you want
printed must be written `\\`, or the whole string must be a raw string.

### Raw strings in more detail

A raw string may also contain real line breaks. The text continues on
the next lines of the source until the closing `)"`, and the line
breaks are printed as they are. That makes small pictures easy to write
exactly as they look. `exercises/03/07-raw-lines.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << R"(+------+
| menu |
+------+
)";
    std::cout << R"x(The pattern ")" ends a raw string.)x" << "\n";
    return 0;
}
```

Output:

    +------+
    | menu |
    +------+
    The pattern ")" ends a raw string.

The picture's lines start at the left edge of the file. Any spaces you
put in front of them to indent the code would also be printed.

*Detail; you can skip this paragraph on a first reading.* A raw string
ends at the first `)"`. If the text itself contains `)"`,
put a few characters of your own between the `"` and the `(`, and the
same characters between the `)` and the closing `"`. In the second
statement they are `x`, so the string only ends at `)x"`.

| You want to print | Easiest way |
|---|---|
| ordinary text | a normal string |
| text with one or two quotes or backslashes | a normal string with `\"` and `\\` |
| text with many backslashes, such as a path or a picture | a raw string |
| several lines that look like a picture | a raw string with real line breaks |

## Comments and layout

A **comment** is a note for people. The compiler ignores it:

```cpp
// One line. Everything after the two slashes is ignored.
std::cout << "Go\n";  // It can also follow code.

/* A block comment can
   cover several lines. */
```

A good comment says *why*, not *what*. `// print Go` above that line adds
nothing. `// the race starts when the players see this word` does.

Comments are also useful while you test. Putting `//` in front of a
line, called **commenting it out**, removes it from the program without
deleting it. Remove the `//` and the line is back. In VS Code,
**Ctrl + /** comments out the current line or the selected lines, and
the same keys remove the `//` again.

Each example file in this book starts with a comment that says what the
file shows and how to compile and run it. Comments at the top of a file
are a common way to tell the next reader what the file is for.

The compiler also ignores extra spaces and blank lines. People do not.
Indent the code inside braces by four spaces and put one statement on
each line.

To see how little the layout means to the compiler, here is the first
program again, `exercises/03/05-layout.cpp`:

```cpp
#include <iostream>
int
main(
){std::cout
<<
"Hello, world!\n"
;return 0;}
```

It compiles without a warning and prints the same line.

Output:

    Hello, world!

The compiler reads names, symbols, strings and numbers, and needs space
only where two names would otherwise run together: `intmain` would be
one unknown name, so `int main` needs its space. Everything else about
the layout is for the people who read the code, including you a week
later. A consistent layout makes it easy to see where each brace opens
and closes, and that is where many early errors are.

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
