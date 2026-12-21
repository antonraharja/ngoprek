# 04. Reading compiler errors — Homework solutions

The solution files are in `exercises/04/homework/solutions/`. The files
whose names contain `after` or `break-it` are the in-between states
described below, so you can compile them and compare the messages with
yours. Most of them do not compile, on purpose. Two do:
`04-break-it-no-int.cpp` compiles with a warning and makes a program,
and `04-break-it-capital-main.cpp` compiles but fails at the link step,
so no program is made.

## Problem 1 — Fix one

**How to think about it.** Only the first message counts at first. It
names a line and says what is wrong on it. Look at that line for a
character that is missing or extra.

The first message is:

    exercises/04/homework/01-fix-one.cpp:10:18: warning: missing terminating " character
       10 |     std::cout << "Level 1\n;
          |                  ^

The string starts with `"` and the line ends before another `"` appears.
Add it before the semicolon:

```cpp
#include <iostream>

int main() {
    std::cout << "Level 1\n";
    return 0;
}
```

The other messages were side effects and disappear with the first.

Here is the whole list g++ prints for the broken file:

    exercises/04/homework/01-fix-one.cpp:10:18: warning: missing terminating " character
       10 |     std::cout << "Level 1\n;
          |                  ^
    exercises/04/homework/01-fix-one.cpp:10:18: error: missing terminating " character
       10 |     std::cout << "Level 1\n;
          |                  ^~~~~~~~~~~
    exercises/04/homework/01-fix-one.cpp: In function ‘int main()’:
    exercises/04/homework/01-fix-one.cpp:11:5: error: expected primary-expression before ‘return’
       11 |     return 0;
          |     ^~~~~~

The last error, `expected primary-expression before 'return'`, names
line 11, although nothing is wrong on line 11. Because the string never closed, the `;`
became part of the text, and the statement on line 10 never ended. The
compiler then found `return` where it expected the rest of the
`std::cout` statement. This is why you start with the first message:
the last one points at a line with nothing wrong on it.

**Common mistakes.**

- Putting the quote after the semicolon: `"Level 1\n;"`. The `;` is
  now part of the text, so the statement has no end, and g++ reports
  `expected ';' before 'return'`. If you add another `;` after the
  quote, it compiles, and prints a `;` on the line after `Level 1`.

## Problem 2 — Fix three

**How to think about it.** Fix the first error only, then compile again.

1. The line printing `Level 1` has no `;` at its end.
2. `std:cout` has one colon. It needs two.
3. The closing `}` of `main` is missing at the end of the file.

Compiling the original file gives errors for all three mistakes, plus
two notes and a warning:

    exercises/04/homework/02-fix-three.cpp: In function ‘int main()’:
    exercises/04/homework/02-fix-three.cpp:10:29: error: expected ‘;’ before ‘std’
       10 |     std::cout << "Level 1\n"
          |                             ^
          |                             ;
       11 |     std::cout << "Level 2\n";
          |     ~~~
    exercises/04/homework/02-fix-three.cpp:12:9: error: ‘cout’ was not declared in this scope; did you mean ‘std::cout’?
       12 |     std:cout << "Level 3\n";
          |         ^~~~
          |         std::cout
    In file included from exercises/04/homework/02-fix-three.cpp:7:
    /usr/include/c++/15/iostream:65:18: note: ‘std::cout’ declared here
       65 |   extern ostream cout;          ///< Linked to standard output
          |                  ^~~~
    exercises/04/homework/02-fix-three.cpp:13:14: error: expected ‘}’ at end of input
       13 |     return 0;
          |              ^
    exercises/04/homework/02-fix-three.cpp:9:12: note: to match this ‘{’
        9 | int main() {
          |            ^
    exercises/04/homework/02-fix-three.cpp:12:5: warning: label ‘std’ defined but not used [-Wunused-label]
       12 |     std:cout << "Level 3\n";
          |     ^~~

After the first fix, the missing `;`, the file is
`exercises/04/homework/solutions/02-fix-three-after-1.cpp`, and the
first message is about `cout`. The list below is shortened to that
message; g++ still prints the note about `<iostream>`, the brace error
with its note and the label warning after it:

    exercises/04/homework/solutions/02-fix-three-after-1.cpp: In function ‘int main()’:
    exercises/04/homework/solutions/02-fix-three-after-1.cpp:12:9: error: ‘cout’ was not declared in this scope; did you mean ‘std::cout’?
       12 |     std:cout << "Level 3\n";
          |         ^~~~
          |         std::cout

The suggestion `did you mean 'std::cout'?` shows what is wrong. With one
colon, `std:` is not part of the name. The compiler reads `cout` alone
as a name, and there is no `cout` outside `std`. The last message of
the full list explains the rest: `std:` followed by a single colon is
the way C++ marks a **label**, a name for a position in the code, and
g++ warns that this label is never used. You will not need labels in
this book. When you see a warning about one, look for a missing colon.

After the second fix, `exercises/04/homework/solutions/02-fix-three-after-2.cpp`,
only the brace is left:

    exercises/04/homework/solutions/02-fix-three-after-2.cpp: In function ‘int main()’:
    exercises/04/homework/solutions/02-fix-three-after-2.cpp:13:14: error: expected ‘}’ at end of input
       13 |     return 0;
          |              ^
    exercises/04/homework/solutions/02-fix-three-after-2.cpp:9:12: note: to match this ‘{’
        9 | int main() {
          |            ^

The note shows the `{` on line 9 that was never closed. Add `}` at the
end of the file:

```cpp
#include <iostream>

int main() {
    std::cout << "Level 1\n";
    std::cout << "Level 2\n";
    std::cout << "Level 3\n";
    return 0;
}
```

With three small mistakes, you could have fixed all of them at once from
the first list. With more, or with mistakes that cause each other, a
fix-one-and-compile loop is faster, because each compile shows the
current state of the file and not a list of old side effects.

**Common mistakes.**

- Looking for the missing `}` on the line g++ names. It names the end of
  the file, where it stopped looking.
- Ignoring the warning about the label. It is the clue to the
  single-colon mistake.

## Problem 3 — Wrong output

**How to think about it.** Compare what the program prints with what it
should print, and find the line that makes the difference. Then read
that line as the computer does, one `<<` at a time.

It prints:

    Apples: 4
    Pears: 5
    Total: 45

`<< 4 << 5` prints 4, then 5 right next to it. Nothing was added. Use
`+`:

```cpp
std::cout << "Total: " << 4 + 5 << "\n";
```

The compiler gave no warning because printing two numbers is perfectly
legal. Only a person can see that this is not what was wanted.

Read piece by piece, the wrong line sends three things to the output:
the text `"Total: "`, the number 4 and the number 5. Each `<<` prints
the next piece right after the previous one. To print one number, the
sum, there must be one piece, `4 + 5`, between two `<<`.

**Common mistakes.**

- Writing `"Total: 9"`. It prints the right line, but the program no
  longer adds anything. If the apples change to 6, it is wrong again.

## Challenge — Break it

**How to think about it.** Change one thing, compile, write down the
first message, then undo the change before the next one. Two changes
at once give messages that are hard to match to either change.

### Without `int`

`exercises/04/homework/solutions/04-break-it-no-int.cpp`:

    exercises/04/homework/solutions/04-break-it-no-int.cpp:9:1: warning: ISO C++ forbids declaration of ‘main’ with no type [-Wpedantic]
        9 | main() {
          | ^~~~

C++ requires a type in front of every function name. For `main`, g++
only warns: `ISO C++ forbids declaration of 'main' with no type`. A
program is made, and it runs. Do not rely on that: "ISO C++ forbids"
means the code is not valid C++. g++ accepts it with a warning, but
another compiler may refuse it.

### Without the first `{`

`exercises/04/homework/solutions/04-break-it-no-brace.cpp`:

    exercises/04/homework/solutions/04-break-it-no-brace.cpp:10:5: error: expected initializer before ‘std’
       10 |     std::cout << "All systems go.\n";
          |     ^~~
    exercises/04/homework/solutions/04-break-it-no-brace.cpp:11:5: error: expected unqualified-id before ‘return’
       11 |     return 0;
          |     ^~~~~~
    exercises/04/homework/solutions/04-break-it-no-brace.cpp:12:1: error: expected declaration before ‘}’ token
       12 | }
          | ^

g++ expects the body of `main` and reports an error at the next line,
not at the line where you removed it. Without `{`, the line
`int main()` is not the start of a function body, and the compiler
tries to read what follows as something else. The later errors come
from the same cause: `return` and `}` are not allowed outside a
function.

An **initializer** is a starting value written after a new name, such
as the `= 3` in `int lives = 3;` from the chapter's warning example;
Chapter 5 explains it. Without the `{`, `int main()` is only the start
of a declaration, and g++ expects what can come next in one: an
initializer, a `;`, or the `{` of a body. It finds `std` instead, and
the message names the first thing on that list.

### `Main`

`exercises/04/homework/solutions/04-break-it-capital-main.cpp`:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /usr/lib/gcc/x86_64-linux-gnu/15/../../../x86_64-linux-gnu/Scrt1.o: in function `_start':
    (.text+0x1b): undefined reference to `main'
    collect2: error: ld returned 1 exit status

The first line depends on the system. On Ubuntu 24.04 it starts with
`/usr/bin/ld:` and the path has `13`, the g++ version, in place of
`15`. The other two lines are the same.

The file compiles, but the last step, **linking**, fails with
`undefined reference to 'main'`. C++ treats uppercase and lowercase as
different, so there is now no `main`. Linker messages have no line
number, which is how you recognise them.

The **linker** is the part of the build that runs after the compiler.
It joins your compiled code with the code of the standard library into
one program, and it adds the start-up code that calls `main`. The
start-up code needs a function called `main`, and there is none, only
a `Main`. Nothing on any line of your file is wrong by the rules of
C++, which is why there is no line number. `collect2: error: ld
returned 1 exit status` only says that the linker, `ld`, failed.

### Without `std::`

`exercises/04/homework/solutions/04-break-it-no-std.cpp`:

    exercises/04/homework/solutions/04-break-it-no-std.cpp: In function ‘int main()’:
    exercises/04/homework/solutions/04-break-it-no-std.cpp:10:5: error: ‘cout’ was not declared in this scope; did you mean ‘std::cout’?
       10 |     cout << "All systems go.\n";
          |     ^~~~
          |     std::cout
    In file included from exercises/04/homework/solutions/04-break-it-no-std.cpp:7:
    /usr/include/c++/15/iostream:65:18: note: ‘std::cout’ declared here
       65 |   extern ostream cout;          ///< Linked to standard output
          |                  ^~~~

`'cout' was not declared in this scope`, with a suggestion to write
`std::cout`. The `#include` is still there, so `std::cout` exists. Only
its full name is missing.

You can now recognise these four when they happen by accident.

| Change | Kind | First message |
|---|---|---|
| remove `int` | warning | `ISO C++ forbids declaration of 'main' with no type` |
| remove `{` | error | `expected initializer before 'std'` |
| `Main` | linker error | `undefined reference to 'main'` |
| remove `std::` | error | `'cout' was not declared in this scope` |
