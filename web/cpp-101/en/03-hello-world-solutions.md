# 03. Hello, World — Homework solutions

The solution files are in `exercises/03/homework/solutions/`. Each
problem also has a file ending in `-wrong.cpp`: a typical wrong
attempt, so you can compile it and see the result yourself.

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

**A wrong attempt.** `exercises/03/homework/solutions/01-introduce-yourself-wrong.cpp`
has the same three statements without any `\n`. It compiles without a
warning, and prints:

    My name is Keiko.I study at SMA 3 Bandung.I want to build a chess game.

Three statements do not make three lines. Each statement adds its text
right after the previous one, and only a `\n` starts a new line. The
compiler cannot warn about this, because printing text without a
newline is often exactly what you want, for example in
`std::cout << "Score: " << 15`.

**Common mistakes.**

- Forgetting `\n`. The sentences run together on one line.
- Putting the `\n` outside the quotes. It is part of the text.
- Forgetting the last `\n`. The output looks right, but the prompt
  appears at the end of the third line.

## Problem 2 — Print a quote

**How to think about it.** A `"` ends the string. To print one, write
`\"`. The line has two, and the string itself still needs its own pair
around everything.

Count the quotes before you write the code. The output has two. The
code needs those two, each written `\"`, plus one `"` that opens the
string and one that closes it: four quote characters in all, two of
them with a backslash.

```cpp
#include <iostream>

int main() {
    std::cout << "\"Slow is smooth,\" said Arif.\n";
    return 0;
}
```

**A wrong attempt.** Escaping only the first quote,
`exercises/03/homework/solutions/02-quote-wrong.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "\"Slow is smooth," said Arif.\n";
    return 0;
}
```

    exercises/03/homework/solutions/02-quote-wrong.cpp:11:48: error: stray ‘\’ in program
       11 |     std::cout << "\"Slow is smooth," said Arif.\n";
          |                                                ^
    exercises/03/homework/solutions/02-quote-wrong.cpp:11:50: warning: missing terminating " character
       11 |     std::cout << "\"Slow is smooth," said Arif.\n";
          |                                                  ^
    exercises/03/homework/solutions/02-quote-wrong.cpp:11:50: error: missing terminating " character
       11 |     std::cout << "\"Slow is smooth," said Arif.\n";
          |                                                  ^~
    exercises/03/homework/solutions/02-quote-wrong.cpp: In function ‘int main()’:
    exercises/03/homework/solutions/02-quote-wrong.cpp:11:37: error: expected ‘;’ before ‘said’
       11 |     std::cout << "\"Slow is smooth," said Arif.\n";
          |                                     ^~~~~
          |                                     ;

All four messages point at line 11, so they come from one mistake on
that line. The usual rule, which Chapter 4 explains, is to start with
the first one, but here it only shows a result: the `\` of `\n` is
outside any string. The last
message shows the cause. The quote after `smooth,` was not escaped, so
it ended the string. The compiler then sees the word `said` outside any string, as if it were
code, and expects a `;` before it. The two messages about a
"terminating " character" come from the end of the line, where the
quote before `;` now starts a new string that never ends.

One missing backslash makes four messages. When several messages point
at the same line, look at that line for one mistake, not four.

A raw string also works: `R"("Slow is smooth," said Arif.)"`. Then `\n`
must go in a separate normal string, because a raw string would print
the backslash.

## Problem 3 — Receipt

**How to think about it.** Numbers without quotes are calculated. Put
the sum after its own `<<`.

```cpp
#include <iostream>

int main() {
    std::cout << "Noodles\t\t" << 12000 << "\n";
    std::cout << "Iced tea\t" << 8500 << "\n";
    std::cout << "Total\t\t" << 12000 + 8500 << "\n";
    return 0;
}
```

Output:

    Noodles		12000
    Iced tea	8500
    Total		20500

A tab moves to the next multiple of eight columns. `Iced tea` is
already eight characters long, so its one tab moves on to the second
stop, 16 characters from the left edge. `Noodles` and `Total` are
shorter, and one tab would only take them to the first stop, so they
get a second tab, `"Noodles\t\t"` and `"Total\t\t"`. Now all three
prices start at the second stop.

That works for these three names, and breaks again as soon as one name
is sixteen characters or longer. A tab only lines things up when you
know the length of every word in advance. Chapter 8 shows how to set
exact column widths.

**A wrong attempt.** `exercises/03/homework/solutions/03-receipt-wrong.cpp`
writes the total in quotes:

```cpp
std::cout << "Total\t\t" << "12000 + 8500" << "\n";
```

    Noodles		12000
    Iced tea	8500
    Total		12000 + 8500

The program printed exactly what was between the quotes. Text in
quotes is never calculated. The problem asked for the program to do the
addition so that the total cannot be wrong: if a price changes, you
change one number and the total follows.

**Common mistakes.**

- Writing `"12000 + 8500"` in quotes, which prints the sum as text.
- Adding the numbers yourself and printing `20500`. The output is the
  same, but the program no longer does the work.
- Writing `12.000` for twelve thousand. In C++ the dot is a decimal
  point, so `12.000` is twelve.

## Challenge — One statement

**How to think about it.** One statement can contain many `<<` and can
continue over several lines. It ends at the semicolon, so there must be
only one. Each `\` in the picture is written `\\`.

Draw the picture first and mark every backslash. The rocket has four of
them. In the code each becomes `\\`, and each line still needs its own
`\n`. Writing a line like `  /\/\` as code, character by character,
gives `"  /\\/\\\n"`: two backslashes for each one in the picture, then
`\n`.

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

The `<<` signs are lined up under each other. The compiler does not
care, but it shows a reader at once that all five lines are one
statement.

**A wrong attempt.** Writing it as five lines with a `;` at the end of
each, `exercises/03/homework/solutions/04-one-statement-wrong.cpp`:

    exercises/03/homework/solutions/04-one-statement-wrong.cpp: In function ‘int main()’:
    exercises/03/homework/solutions/04-one-statement-wrong.cpp:11:15: error: expected primary-expression before ‘<<’ token
       11 |               << "  /  \\\n";
          |               ^~

The same error follows for each of the next three lines. The first line
is now a complete statement. The second line starts with `<<`, and a
`<<` needs something on its left to send the text to. "Expected
primary-expression before '<<'" means exactly that: something should
have come before the `<<`, and nothing did.

A raw string with real line breaks is a second correct answer, and
arguably the easier one to read, because the picture is in the code as
it looks.

**Common mistakes.**

- A semicolon at the end of every line. The next line then starts with
  `<<` and nothing on its left, which is an error.
- Writing `/\` as `"/\"`. The `\"` is an escaped quote, so the string
  never ends.
