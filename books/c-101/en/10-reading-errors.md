# 10. Reading compiler errors and warnings

When a program is wrong, GCC does not stay silent. It prints an **error
message** and refuses to build the program. Beginners see that text as
scary noise and start changing things at random. But it is not noise: GCC
tells you which line to look at, quotes that line, points at the spot,
and often suggests the fix. This chapter teaches you to read it.

## Compiling comes before running

GCC checks your code while **compiling**, before any of it runs. If it
finds an error, it does not create the `.exe` at all. That is why a
program with one mistake on its last line prints nothing, not even the
output of the lines above it: there is no new program to run.

::: warn
If an older `hello.exe` from an earlier successful compile is still in
the folder, `.\hello.exe` runs that old version. After a failed compile,
do not run the program. Fix the error, compile again, and run only when
GCC finishes without errors.
:::

## The shape of a message

For each example in this chapter, imagine the file is `hello.c`, compiled
with:

    gcc -std=c17 -Wall -Wextra -pedantic -o hello hello.c

Here is `hello.c` with the semicolon missing after the `printf` line:

```c
#include <stdio.h>

int main(void) {
    printf("Hello, World!\n")
    return 0;
}
```

GCC prints:

    hello.c: In function 'main':
    hello.c:4:30: error: expected ';' before 'return'
        4 |     printf("Hello, World!\n")
          |                              ^
          |                              ;
        5 |     return 0;
          |     ~~~~~~

Read it from the top:

1. **`hello.c: In function 'main':`** says which function the problem
   is in. All your code is in `main` for now, so this line tells you
   little yet.
2. **`hello.c:4:30:`** is the file, the **line** and the **column**:
   line 4, 30 characters from the left. Look there first. Always.
3. **`error:`** is the kind of message. It is `error`, `warning` or
   `note`; the next section explains the difference.
4. **`expected ';' before 'return'`** is the description of the problem.
5. **The quoted code.** Unlike some compilers, GCC copies the line into
   the message, with its line number on the left. The `^` below it
   points at the column. `~~~~~~` underlines a related piece of code.
6. **A fix-it hint.** When GCC knows the fix, it prints it under the
   caret. Here the `;` under the `^` says "insert a `;` here".

In a terminal, GCC prints these messages in colour: errors in red,
warnings in purple, notes in cyan. The text is the same.

::: note
GCC prints the file name the way you typed it in the compile command.
The `// Compile:` line at the top of each exercise file compiles it from
your `c-work` folder, with a path such as `exercises/10/01-three-bugs.c`, so
the messages for exercise files start with that path:
`exercises/10/01-three-bugs.c:13:24: error: ...`.
:::

## Errors, warnings and notes

- An **error** means GCC cannot build the program. No `.exe` is created.
- A **warning** means the code is valid C, so GCC builds the program, but
  it looks like a mistake. The `.exe` is created, and it may print wrong
  values or stop.
- A **note** adds detail to the error or warning just above it, such as
  where a missing piece should go. It is never a problem on its own.

The options in the compile command decide how much GCC checks:

- `-Wall` turns on the common warnings. Despite the name, not all of
  them.
- `-Wextra` adds more warnings that `-Wall` leaves out.
- `-pedantic` warns about code that is not standard C, together with
  `-std=c17`, which picks the 2017 version of the standard.

Without these options, GCC says nothing about many real bugs and the
program just runs wrong. With them, it points at the line before you
ever run it. This book treats a warning the same as an error: every
example compiles with **zero** warnings, and your programs should too.

## Seven messages you will actually see

These cover most early mistakes. Learn to recognise them by sight.

### expected ';' before ...

You forgot a semicolon. That is the example above. GCC only notices the
missing `;` when it reaches the next thing, here `return` on line 5. The
message names that next thing, `before 'return'`, but points at the end
of line 4, where the `;` belongs. Fix: add the `;` at the end of line 4.

### missing terminating " character

You forgot a closing quote.

```c
#include <stdio.h>

int main(void) {
    printf("Hello, World!\n);
    return 0;
}
```

    hello.c: In function 'main':
    hello.c:4:12: warning: missing terminating " character
        4 |     printf("Hello, World!\n);
          |            ^
    hello.c:4:12: error: missing terminating " character
        4 |     printf("Hello, World!\n);
          |            ^~~~~~~~~~~~~~~~~~
    hello.c:5:5: error: expected expression before 'return'
        5 |     return 0;
          |     ^~~~~~
    hello.c:5:14: error: expected ';' before '}' token
        5 |     return 0;
          |              ^
          |              ;
        6 | }
          | ~

Four messages, one mistake. GCC found an opening `"` at column 12 and
reached the end of the line without finding the closing one; the `~~~`
underlines everything it tried to read as the string. The `)` and `;`
were swallowed into that broken string, so the messages about line 5 are
GCC's confusion afterwards. Fix the first one, adding `"` before the `)`,
and the others disappear.

### implicit declaration of function '...'

You misspelled a function name.

```c
#include <stdio.h>

int main(void) {
    prinft("Hello, World!\n");
    return 0;
}
```

    hello.c: In function 'main':
    hello.c:4:5: error: implicit declaration of function 'prinft'; did you mean 'printf'? [-Wimplicit-function-declaration]
        4 |     prinft("Hello, World!\n");
          |     ^~~~~~
          |     printf

GCC is saying: *you called a function named `prinft`, and nothing told me
it exists.* The name in quotes is the misspelled word, and GCC suggests
the closest real name, both in the message and as a fix-it under the
caret. Fix: spell `printf`.

The `[-Wimplicit-function-declaration]` at the end is the name of the
check that produced the message. Older C allowed calling an unknown
function, so this started out as a warning; GCC 14 and newer treat it as
an error.

::: note
With GCC 13 or older, the same mistake prints a `warning:` instead,
and then fails at the link step (see the last message in this section)
with ``undefined reference to `prinft'``. Either way, the fix is the
spelling.
:::

### implicit declaration of function 'printf'

You left out `#include <stdio.h>`.

```c
int main(void) {
    printf("Hello, World!\n");
    return 0;
}
```

    hello.c: In function 'main':
    hello.c:2:5: error: implicit declaration of function 'printf' [-Wimplicit-function-declaration]
        2 |     printf("Hello, World!\n");
          |     ^~~~~~
    hello.c:1:1: note: include '<stdio.h>' or provide a declaration of 'printf'
      +++ |+#include <stdio.h>
        1 | int main(void) {
    hello.c:2:5: warning: incompatible implicit declaration of built-in function 'printf' [-Wbuiltin-declaration-mismatch]
        2 |     printf("Hello, World!\n");
          |     ^~~~~~
    hello.c:2:5: note: include '<stdio.h>' or provide a declaration of 'printf'

The same error as a typo, but now the name is spelled correctly. If the
name is right and GCC still does not know it, the `#include` line that
introduces it is missing. The note says so directly, and its `+++ |+`
line shows the line to add at the top of the file. `printf` and `puts`
come from `<stdio.h>`; later chapters add other headers.

### expected declaration or statement at end of input

A closing brace is missing.

```c
#include <stdio.h>

int main(void) {
    printf("Hello, World!\n");
    return 0;
```

    hello.c: In function 'main':
    hello.c:5:5: error: expected declaration or statement at end of input
        5 |     return 0;
          |     ^~~~~~

"End of input" means the end of the file. GCC reached it while `main`
was still open, waiting for its `}`. The line it names is simply the last
one in the file, not the place of a mistake. Fix: add the missing `}`.

One brace too many gives a different message:

```c
#include <stdio.h>

int main(void) {
    printf("Hello, World!\n");
    return 0;
}
}
```

    hello.c:7:1: error: expected identifier or '(' before '}' token
        7 | }
          | ^

After the first `}` closes `main`, GCC expects something new to start,
and a lone `}` cannot start anything. Fix: delete the extra brace. In
both cases, count the `{` and the `}`: there must be the same number.

### format '%d' expects argument of type 'int', but ...

The placeholder does not match the value. This one is a **warning**:

```c
#include <stdio.h>

int main(void) {
    printf("Level %d\n", "7");
    return 0;
}
```

    hello.c: In function 'main':
    hello.c:4:20: warning: format '%d' expects argument of type 'int', but argument 2 has type 'char *' [-Wformat=]
        4 |     printf("Level %d\n", "7");
          |                   ~^     ~~~
          |                    |     |
          |                    int   char *
          |                   %s

`%d` wants a whole number (`int`), but the value is the string `"7"`
(`char *` is how GCC writes "string" here; Part 6 explains why). The
drawing under the code labels each side with its type, and the `%s` at
the bottom is GCC's suggestion. Because it is only a warning, the `.exe`
is built, and running it prints a meaningless number in place of `7`.
Fix: either use `%s`, or pass the number `7` without quotes.

The same check, `-Wformat`, catches a placeholder that has no value. In
`printf("100% done\n")` from Chapter 09, `% d` is read as a placeholder:

    hello.c:4:18: warning: format '%d' expects a matching 'int' argument [-Wformat=]

### undefined reference to WinMain

You misspelled `main`.

```c
#include <stdio.h>

int mian(void) {
    printf("Hello, World!\n");
    return 0;
}
```

On Windows with MSYS2, GCC prints (the long folder paths at the start of
the first two lines are shortened to `...` here):

    ...ld.exe: ...libmingw32.a(lib64_libmingw32_a-crtexewin.o): in function `main':
    ...crtexewin.c:66:(.text.startup+0xb3): undefined reference to `WinMain'
    collect2.exe: error: ld returned 1 exit status

This message looks different because it comes from a different step.
Building a program has two steps: **compiling** turns your code into
machine code, then **linking** joins it with the C library into one
`.exe`. The `gcc` command runs both. The **linker**, `ld`, needs a
function called `main` to start the program. `mian` compiles fine, but
there is no `main`, so linking fails.

On Windows the message names `WinMain`, the start function of Windows
graphical programs, which the linker looks for when `main` is missing.
On Linux the same mistake says ``undefined reference to `main'``. In both
cases there is no line number pointing into your file, because the linker
does not read your source code. The words to look for are `undefined
reference to`, followed by the name it could not find. Fix: spell `main`.

## The edit–compile–fix loop

The right way to deal with errors is not to spot them all by eye, but to
run a tight loop:

1. Compile the file.
2. Read the **first** error: line number, then column, then message.
3. Fix that one thing.
4. Compile again.

Repeat until GCC finishes with no errors and no warnings. Then run the
program. Do not fix three things at once: one "fix" might be wrong, and
then you cannot tell which change helped.

Always start with the first message. One mistake often produces several
messages, as the missing quote above did, and the later ones are GCC's
confusion about what came after. Fixing the first one often removes the
rest. New errors can also appear after a fix: while GCC is lost in a
broken line, it skips over the code that follows, and only checks it
properly once the first mistake is gone. That is progress, not a step
back.

::: warn
The line GCC names is where it **noticed** the problem, which is not
always where the mistake is. A missing `;` is reported against the next
statement, and a missing `}` at the very end of the file. If the named
line looks fine, check the line just above it.
:::

::: note
The messages in this book were copied from GCC 15.2. A newer GCC may word
some of them a little differently, but the `file:line:column: kind:
message` shape is the same, and you read it the same way.
:::

::: try-this
Open `exercises/10/01-three-bugs.c`. It does not compile. The first
compile prints:

    exercises/10/01-three-bugs.c: In function 'main':
    exercises/10/01-three-bugs.c:13:24: error: expected ';' before 'prinft'
       13 |     puts("Checking...")
          |                        ^
          |                        ;
       14 |     prinft("All fixed!\n");
          |     ~~~~~~
    exercises/10/01-three-bugs.c:15:5: error: expected declaration or statement at end of input
       15 |     return 0;
          |     ^~~~~~

Use the edit–compile–fix loop: read the first error, fix only that,
compile again. Keep going until it compiles with no messages and prints
`Checking...` and `All fixed!`. There are three bugs, and the third does
not appear until the first one is fixed.
:::

## Errors are not failure

Every programmer reads compiler messages every day. They are not a sign
that you are bad at this; they are the normal back-and-forth of writing
code. Reading them calmly just means you have read a few thousand of
them. You are on your way.

## Homework

Homework files are in `exercises/10/homework/`. Every starter here fails
to compile, or compiles with warnings, until you fix it.

::: homework
### Problem 1 — Name the error

Open `exercises/10/homework/01-name-the-error.c`. Compile it and read the
first error. In a comment at the bottom of the file, write which of the
messages from this chapter it is and what caused it. Then fix it so it
greets Keiko.

### Problem 2 — Fix the quote

Open `exercises/10/homework/02-fix-the-quote.c`. It has an unfinished
string. Fix it so the program prints the quote on one line.

### Problem 3 — Fix the typo

Open `exercises/10/homework/03-fix-the-typo.c`. A function name is
misspelled, giving an `implicit declaration` error. Fix it.

### Problem 4 — Fix the warnings

Open `exercises/10/homework/04-fix-the-warnings.c`. It compiles, but GCC
prints two warnings. Fix both, so that it compiles with no messages and
prints:

    Keiko has 95 HP
    Accuracy: 90%

### Challenge — Three in a row

Open `exercises/10/homework/05-three-in-a-row.c`. It has three separate
mistakes: a missing semicolon, an unfinished string, and a misspelled
`main`. Fix them one at a time, compiling after each fix, until the
program prints:

    Starting up
    Working
    done
:::

Stuck or finished? Open the
[homework solutions page](10-reading-errors-solutions.html).
