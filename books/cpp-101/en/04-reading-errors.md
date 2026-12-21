# 04. Reading compiler errors

Everyone who writes C++ gets compiler errors every day. The skill to
learn is not avoiding them but reading them. The examples in
`exercises/04/` are broken on purpose. Most of them do not compile; two
compile and are still wrong: `04-warning.cpp` gets a warning, and
`07-logic-error.cpp` prints a wrong answer.

An error message is not a judgement of your work. It is the compiler
reporting the first place where the text stopped making sense to it.
Experienced programmers do not get fewer messages because they make no
mistakes. They get through them faster because they know where to look,
and that is what this chapter teaches.

## The shape of a message

`exercises/04/02-misspelled.cpp` contains a typing mistake:

```cpp
#include <iostream>

int main() {
    std::cuot << "Ready.\n";
    return 0;
}
```

The compiler says:

    exercises/04/02-misspelled.cpp: In function ‘int main()’:
    exercises/04/02-misspelled.cpp:10:10: error: ‘cuot’ is not a member of ‘std’; did you mean ‘cout’?
       10 |     std::cuot << "Ready.\n";
          |          ^~~~
          |          cout

The important line has this shape:

    file:line:column: error: what is wrong

So: line 10 of the file, column 10, and the name `cuot` is unknown. Below
it, g++ shows the line and marks the spot with `^`. Often it also
suggests a fix, as it does here.

Each part of the message has a job:

| Part | Here | Meaning |
|---|---|---|
| `In function 'int main()'` | first line | which function the following messages are in |
| file name | `exercises/04/02-misspelled.cpp` | which file; larger programs have many |
| line number | `10` | the line to open in the editor |
| column | `10` | the character on that line, counting from 1 |
| kind | `error` | `error`, `warning` or `note` |
| text | `'cuot' is not a member of 'std'` | what the compiler could not accept |
| `^~~~` | under `cuot` | the exact spot, and how far the problem goes |
| last line | `cout` | a suggested replacement |

The line numbers count every line of the file, including the comment
at the top of each example. That is why the mistake, which is on the
fourth line of the code shown above, is reported as line 10. In VS
Code, the line number is shown on the left of each line, and **Ctrl +
G** jumps to a line by number.

A **note** is extra information that belongs to the message above it.
It is never a mistake by itself. Notes often point into the standard
library's own files, to show where something is defined. You do not
need to open those files.

Your version of g++ may word a message slightly differently or print
more notes below it. The file, line and first sentence are what you
need.

The quotes around names depend on the terminal's language settings. On
a system set up for UTF-8, as Ubuntu is, g++ prints curly quotes,
‘cuot’; on others it prints plain ones, 'cuot'. The text and tables in
this book use plain quotes.

::: try-this
Compile `exercises/04/02-misspelled.cpp` yourself, go to the line it
names, fix the word, and compile again.
:::

## Error or warning

- An **error** means no program was made. If an older program with the
  same name exists, `./name` runs that old one.
- A **warning** means a program was made, but something looks wrong.

The first point causes real confusion, so here it is happening. A
correct program is compiled as `ready` and run. Then a broken file is
compiled with the same name:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o ready exercises/03/01-hello.cpp
./ready
```

Output:

    Hello, world!

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o ready exercises/04/02-misspelled.cpp
```

Output:

    exercises/04/02-misspelled.cpp: In function ‘int main()’:
    exercises/04/02-misspelled.cpp:10:10: error: ‘cuot’ is not a member of ‘std’; did you mean ‘cout’?
       10 |     std::cuot << "Ready.\n";
          |          ^~~~
          |          cout

```bash
./ready
```

Output:

    Hello, world!

The second `./ready` prints `Hello, world!`. The broken file made no
program, so the old one was still there. If you miss the error
messages, for example because they scrolled away, you test a program
that does not contain your change. Read what the compiler printed
before you run anything.

`exercises/04/04-warning.cpp` creates a value called `lives` and never
uses it:

```cpp
#include <iostream>

int main() {
    int lives = 3;
    std::cout << "Lives: 3\n";
    return 0;
}
```

g++ warns:

    exercises/04/04-warning.cpp: In function ‘int main()’:
    exercises/04/04-warning.cpp:9:9: warning: unused variable ‘lives’ [-Wunused-variable]
        9 |     int lives = 3;
          |         ^~~~~

The name in square brackets is the warning's option, useful as a search
term. Treat warnings as errors to fix. They are usually right.

This time a program was made, and it runs:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o warning exercises/04/04-warning.cpp
```

Output:

    exercises/04/04-warning.cpp: In function ‘int main()’:
    exercises/04/04-warning.cpp:9:9: warning: unused variable ‘lives’ [-Wunused-variable]
        9 |     int lives = 3;
          |         ^~~~~

```bash
./warning
```

Output:

    Lives: 3

The output looks fine. A warning points at code that is legal C++ but
probably not what you meant. Here the program prints the number 3 as
text and ignores `lives`. If the number of lives ever changes, the
output will not. The code works today and is wrong tomorrow, and the
warning shows you where.

### Why the book turns warnings on

Without the options `-Wall -Wextra -pedantic`, g++ prints only a few
warnings. The same file, compiled without them, gives no message at
all:

```bash
g++ -std=c++20 -o warning exercises/04/04-warning.cpp
```

Silence does not mean the code is fine. It means nobody checked. This
is why every compile command in this book has the three options, and
why the VS Code play button, with its own settings, is not used.

The option `-Werror` goes one step further: it turns every warning
into an error, so no program is made until the warnings are fixed.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -Werror -o warning exercises/04/04-warning.cpp
```

Output:

    exercises/04/04-warning.cpp: In function ‘int main()’:
    exercises/04/04-warning.cpp:9:9: error: unused variable ‘lives’ [-Werror=unused-variable]
        9 |     int lives = 3;
          |         ^~~~~
    cc1plus: all warnings being treated as errors

The book does not use `-Werror`, because some examples show a warning
on purpose. You can add it to your own commands to make sure no warning
slips past.

## The mistake can be above the line

`exercises/04/01-missing-semicolon.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "Loading...\n"
    std::cout << "Ready.\n";
    return 0;
}
```

The compiler says:

    exercises/04/01-missing-semicolon.cpp: In function ‘int main()’:
    exercises/04/01-missing-semicolon.cpp:10:32: error: expected ‘;’ before ‘std’
       10 |     std::cout << "Loading...\n"
          |                                ^
          |                                ;
       11 |     std::cout << "Ready.\n";
          |     ~~~

Here g++ points at the end of the line that needs the `;`. Other
mistakes, such as a missing `}`, are only noticed much later, sometimes
at the last line of the file. If the named line looks correct, check the
lines above it.

To see why, remember that the end of a line means nothing to the
compiler. Without the semicolon, it reads the two lines as one long
statement:

    std::cout << "Loading...\n" std::cout << "Ready.\n";

It only knows something is wrong when it reaches the second `std`,
because a name cannot follow a string there. The place where the
compiler notices the problem is often after the place where you made
it. g++ is good at guessing that a `;` is missing, so it points back at
the end of the previous line, but not every mistake can be traced back
like that.

### A missing brace

`exercises/04/06-missing-brace.cpp` is missing the `}` that closes
`main`:

```cpp
#include <iostream>

int main() {
    std::cout << "Loading...\n";
    std::cout << "Ready.\n";
    return 0;
```

The compiler says:

    exercises/04/06-missing-brace.cpp: In function ‘int main()’:
    exercises/04/06-missing-brace.cpp:12:14: error: expected ‘}’ at end of input
       12 |     return 0;
          |              ^
    exercises/04/06-missing-brace.cpp:9:12: note: to match this ‘{’
        9 | int main() {
          |            ^

"At end of input" means the compiler reached the end of the file while
it was still waiting for the `}`. It cannot know where you meant to put
it, so it reports the last line it read. The note under the error helps
more: it shows the `{` that was never closed. Follow that brace down the
file and find where its block should end.

In a long file the missing `}` can be far above the end. Keeping the
code indented by four spaces inside each pair of braces makes this
easy to find: the line where the indentation goes back to the left is
where a `}` should be. VS Code also highlights the matching brace when
the cursor is next to one.

## A missing include

`exercises/04/03-missing-include.cpp` has no `#include <iostream>`:

```cpp
int main() {
    std::cout << "Ready.\n";
    return 0;
}
```

The compiler says:

    exercises/04/03-missing-include.cpp: In function ‘int main()’:
    exercises/04/03-missing-include.cpp:8:10: error: ‘cout’ is not a member of ‘std’
        8 |     std::cout << "Ready.\n";
          |          ^~~~
    exercises/04/03-missing-include.cpp:1:1: note: ‘std::cout’ is defined in header ‘<iostream>’; this is probably fixable by adding ‘#include <iostream>’
      +++ |+#include <iostream>
        1 | // Chapter 04 example: a missing #include. This file does not compile,

The note tells you which line to add. Remember this message. You will
see it whenever you use a library tool and forget its header.

The `+++ |+#include <iostream>` line is a suggested change. The `+`
means "add this line", and the numbered line below it, line 1, shows
where: before the first line of the file. Add the `#include` at the top
of the file, above `int main()`.

## One mistake, many messages

`exercises/04/05-missing-open-quote.cpp` forgets the opening quote of a
string:

```cpp
#include <iostream>

int main() {
    std::cout << Ready.\n";
    return 0;
}
```

The compiler says:

    exercises/04/05-missing-open-quote.cpp:10:24: error: stray ‘\’ in program
       10 |     std::cout << Ready.\n";
          |                        ^
    exercises/04/05-missing-open-quote.cpp:10:26: warning: missing terminating " character
       10 |     std::cout << Ready.\n";
          |                          ^
    exercises/04/05-missing-open-quote.cpp:10:26: error: missing terminating " character
       10 |     std::cout << Ready.\n";
          |                          ^~
    exercises/04/05-missing-open-quote.cpp: In function ‘int main()’:
    exercises/04/05-missing-open-quote.cpp:10:18: error: ‘Ready’ was not declared in this scope
       10 |     std::cout << Ready.\n";
          |                  ^~~~~

There is one mistake and four messages, and none of them says "a quote
is missing at the start of the string". Each message describes one
consequence:

| Message | What the compiler saw |
|---|---|
| `stray '\' in program` | a backslash outside a string, where it means nothing |
| `missing terminating " character` | a `"` that starts a string and no closing `"` on the line |
| `'Ready' was not declared in this scope` | `Ready` outside quotes, so a name, and no such name exists |

All the messages point at line 10. When several messages name the same
line, they usually have one cause. Look at the whole line, find the
mistake, and compile again. Often all of them disappear together.

The messages are not always in the order of the columns either. g++
reads the text of the line before it checks what the names mean, so the
problems with characters (the backslash, the quote) come first, and the
unknown name last.

### Curly quotes

Code copied from a word processor, a chat or a PDF often has curly
quotes, `“` and `”`, in place of the straight `"`. They look almost the
same on screen, but to the compiler they are not quotes at all.
`exercises/04/08-curly-quotes.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << “Ready.\n”;
    return 0;
}
```

The compiler says:

    exercises/04/08-curly-quotes.cpp:10:18: error: extended character “ is not valid in an identifier
       10 |     std::cout << “Ready.\n”;
          |                  ^
    exercises/04/08-curly-quotes.cpp:10:25: error: stray ‘\’ in program
       10 |     std::cout << “Ready.\n”;
          |                         ^
    exercises/04/08-curly-quotes.cpp:10:26: error: extended character ” is not valid in an identifier
       10 |     std::cout << “Ready.\n”;
          |                          ^
    exercises/04/08-curly-quotes.cpp: In function ‘int main()’:
    exercises/04/08-curly-quotes.cpp:10:18: error: ‘“Ready’ was not declared in this scope
       10 |     std::cout << “Ready.\n”;
          |                  ^~~~~~

g++ sees no string here. It takes `“Ready` for a name, which is why the
last message calls it undeclared. The fix is to delete each curly quote
and type `"` again in VS Code. When several lines were copied, search
for `“` and `”` with **Ctrl + F**.

## A method that works

1. **Scroll up to the first error.** One mistake can cause many
   messages. The later ones are often side effects.
2. **Read the file, line and message.** Go to that line.
3. **Fix that one thing and compile again.**
4. Repeat.

If you cannot see the mistake, search the web for the message without
your file name and your own variable names.

For example, for the message about `cuot` at the start of this
chapter, search for `is not a member of std`. The file name, the line
number and the name `cuot` are yours alone, and nobody else's message
contains them. The rest of the message is the same for everyone.

| Message contains | Usual cause |
|---|---|
| `expected ';'` | a missing semicolon |
| `was not declared in this scope` | a misspelled name, or it was not created before this line |
| `is not a member of 'std'` | a misspelling, or a missing `#include` |
| `missing terminating " character` | a string without its closing quote |
| `expected '}' at end of input` | a missing closing brace |
| `stray '\' in program` | a backslash outside a string, often a missing opening quote |
| `expected primary-expression before` | something is missing before the symbol it names, often a value before `<<` |
| `extended character “ is not valid in an identifier` | curly quotes from copied code; type `"` again |
| `undefined reference to` | no line number: the linker could not find a part of the program, such as `main` |

Most early mistakes are one of these. After a few weeks you recognise
the message before you finish reading it.

The last row comes from a different step. Building a program has two
steps, and `g++` runs both. First the **compiler** turns your source
file into machine code; all the other messages in this chapter come from
it, with a file and line number. Then the **linker** joins that machine
code with the standard library's code into one program. A linker
message has no line number of yours and ends with
`collect2: error: ld returned 1 exit status` (`ld` is the linker). The
first one you are likely to meet is `undefined reference to 'main'`:
the file compiled, but it has no function called `main`, for example
because it says `Main`. The Challenge in the homework shows it.
Chapter 20 comes back to the linker when a program has several files.

::: try-this
Take `exercises/03/01-hello.cpp`, make one of the mistakes from the
table on purpose, compile, and check that you get the message the table
predicts. Then undo it.
:::

## When it compiles and is still wrong

The compiler checks that the code follows the rules of C++. It cannot
know what you wanted. A program that compiles and gives a wrong answer
has a **logic error**, or **bug**. For those, use tracing from Chapter
1, or print values along the way to see where they go wrong.

`exercises/04/07-logic-error.cpp` compiles without a warning:

```cpp
#include <iostream>

int main() {
    // A minute has 60 seconds.
    std::cout << "Seconds in 3 minutes: " << 3 + 60 << "\n";
    return 0;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o logic-error exercises/04/07-logic-error.cpp
./logic-error
```

Output:

    Seconds in 3 minutes: 63

Three minutes have 180 seconds, not 63. The comment even says what a
minute has, but the code adds instead of multiplying. C++ writes
multiplication as `*`, so the line should use `3 * 60`. Both `+` and
`*` are correct C++, so the compiler has nothing to report.

You only find a logic error if you know what the right answer is. That
is why you should work out a small example by hand before you run a
program, and compare. "It printed a number" is not a test. "It printed
180, and I expected 180" is.

| | Compiler error | Warning | Logic error |
|---|---|---|---|
| Found by | the compiler | the compiler, with `-Wall -Wextra -pedantic` | you, by checking the output |
| Program made? | no | yes | yes |
| Message | file, line, explanation | file, line, explanation | none |
| How to fix | read the first message | read the message, change the code | trace the program, print values |

## Homework

::: homework
### Problem 1 — Fix one

Compile `exercises/04/homework/01-fix-one.cpp`. It has one mistake. Read
the first message (here a warning, followed by an error with the same
text), fix the mistake, and run the program.

### Problem 2 — Fix three

`exercises/04/homework/02-fix-three.cpp` has three mistakes. Fix one at
a time and compile after each.

### Problem 3 — Wrong output

`exercises/04/homework/03-wrong-output.cpp` compiles without a warning,
but the last line should say `Total: 9`. Run it, explain what it
prints, and fix it.

### Challenge — Break it

`exercises/04/homework/04-break-it.cpp` is correct. Break it in four
different ways, one at a time. For each, write down the first message.
Try: removing `int`, removing the first `{`, writing `Main` instead of
`main`, and removing `std::`.
:::

Stuck or finished? Open the
[homework solutions page](04-reading-errors-solutions.html).
