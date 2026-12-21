# 04. Reading compiler errors

Everyone who writes C++ gets compiler errors every day. The skill to
learn is not avoiding them but reading them. The files in
`exercises/04/` are broken on purpose.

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

Your version of g++ may word a message slightly differently or print
more notes below it. The file, line and first sentence are what you
need.

::: try-this
Compile `exercises/04/02-misspelled.cpp` yourself, go to the line it
names, fix the word, and compile again.
:::

## Error or warning

- An **error** means no program was made. If an older program with the
  same name exists, `./name` runs that old one.
- A **warning** means a program was made, but something looks wrong.

`exercises/04/04-warning.cpp` creates a value called `lives` and never
uses it:

    exercises/04/04-warning.cpp: In function ‘int main()’:
    exercises/04/04-warning.cpp:9:9: warning: unused variable ‘lives’ [-Wunused-variable]
        9 |     int lives = 3;
          |         ^~~~~

The name in square brackets is the warning's option, useful as a search
term. Treat warnings as errors to fix. They are usually right.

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

## A missing include

`exercises/04/03-missing-include.cpp` has no `#include <iostream>`:

    exercises/04/03-missing-include.cpp: In function ‘int main()’:
    exercises/04/03-missing-include.cpp:8:10: error: ‘cout’ is not a member of ‘std’
        8 |     std::cout << "Ready.\n";
          |          ^~~~
    exercises/04/03-missing-include.cpp:1:1: note: ‘std::cout’ is defined in header ‘<iostream>’; this is probably fixable by adding ‘#include <iostream>’
      +++ |+#include <iostream>
        1 | // Chapter 04 example: a missing #include. This file does not compile,

The note tells you which line to add. Remember this message. You will
see it whenever you use a library tool and forget its header.

## A method that works

1. **Scroll up to the first error.** One mistake can cause many
   messages. The later ones are often side effects.
2. **Read the file, line and message.** Go to that line.
3. **Fix that one thing and compile again.**
4. Repeat.

If you cannot see the mistake, search the web for the message without
your file name and your own variable names.

| Message contains | Usual cause |
|---|---|
| `expected ';'` | a missing semicolon |
| `was not declared in this scope` | a misspelled name, or it was not created before this line |
| `is not a member of 'std'` | a misspelling, or a missing `#include` |
| `missing terminating " character` | a string without its closing quote |
| `expected '}' at end of input` | a missing closing brace |

## When it compiles and is still wrong

The compiler checks that the code follows the rules of C++. It cannot
know what you wanted. A program that compiles and gives a wrong answer
has a **logic error**, or **bug**. For those, use tracing from Chapter
1, or print values along the way to see where they go wrong.

## Homework

::: homework
### Problem 1 — Fix one

Compile `exercises/04/homework/01-fix-one.cpp`. It has one mistake. Read
the first error, fix it, and run the program.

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
