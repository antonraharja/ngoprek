# 10. Reading compiler errors and warnings — Homework solutions

The `.c` solution files are in `exercises/10/homework/solutions/`. These
problems practise the *loop*: compile, read the first message, fix one
thing, compile again.

## Problem 1 — Name the error

**Problem.** Identify the error, then fix it.

**How to think about it.** Compile the file, read the first message, and
match it to one of the messages in the chapter. The starter is:

```c
// Homework 10, problem 1.
// Compile it, read the first error, and write which error from this
// chapter it is in a comment at the bottom. Then fix it so it greets
// Keiko.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o name exercises/10/homework/01-name-the-error.c
// Run:     .\name.exe

int main(void) {
    printf("Hello, %s!\n", "Keiko");
    return 0;
}
```

Compiling it prints:

    exercises/10/homework/01-name-the-error.c: In function 'main':
    exercises/10/homework/01-name-the-error.c:10:5: error: implicit declaration of function 'printf' [-Wimplicit-function-declaration]
       10 |     printf("Hello, %s!\n", "Keiko");
          |     ^~~~~~
    exercises/10/homework/01-name-the-error.c:1:1: note: include '<stdio.h>' or provide a declaration of 'printf'
      +++ |+#include <stdio.h>
        1 | // Homework 10, problem 1.
    exercises/10/homework/01-name-the-error.c:10:5: warning: incompatible implicit declaration of built-in function 'printf' [-Wbuiltin-declaration-mismatch]
       10 |     printf("Hello, %s!\n", "Keiko");
          |     ^~~~~~
    exercises/10/homework/01-name-the-error.c:10:5: note: include '<stdio.h>' or provide a declaration of 'printf'

`printf` is spelled correctly, so this is not a typo. A correctly spelled
name that GCC does not know means the `#include` that introduces it is
missing, and the note says which one. A fix:

```c
// Homework 10, problem 1 -- solution.
//
// Fix: added #include <stdio.h>.

#include <stdio.h>

int main(void) {
    printf("Hello, %s!\n", "Keiko");
    return 0;
}

// error: implicit declaration of function 'printf'
// Cause: #include <stdio.h> was missing.
```

Output:

    Hello, Keiko!

**Common mistakes.**

- Reading the `warning:` and the second `note:` as separate problems.
  They are about the same line and the same cause. One `#include` line
  removes all four messages.
- Putting the `#include` inside `main`. It goes at the top of the file,
  before `int main(void)`.

## Problem 2 — Fix the quote

**Problem.** Repair an unfinished string. GCC reports:

    exercises/10/homework/02-fix-the-quote.c: In function 'main':
    exercises/10/homework/02-fix-the-quote.c:9:10: warning: missing terminating " character
        9 |     puts("A wizard is never late.);
          |          ^
    exercises/10/homework/02-fix-the-quote.c:9:10: error: missing terminating " character
        9 |     puts("A wizard is never late.);
          |          ^~~~~~~~~~~~~~~~~~~~~~~~~~
    exercises/10/homework/02-fix-the-quote.c:10:5: error: expected expression before 'return'
       10 |     return 0;
          |     ^~~~~~
    exercises/10/homework/02-fix-the-quote.c:10:14: error: expected ';' before '}' token
       10 |     return 0;
          |              ^
          |              ;
       11 | }
          | ~

**How to think about it.** Only the first message matters. The other two
are about line 10, which is fine; GCC is confused because the `);` on
line 9 became part of the broken string.

**Worked solution.**

```c
// Homework 10, problem 2 -- solution.
//
// Fix: closing " added before the ).

#include <stdio.h>

int main(void) {
    puts("A wizard is never late.");
    return 0;
}
```

The only change is the missing closing `"` before the `)`.

**Common mistakes.**

- Adding the quote after the `)` or the `;`. The closing quote goes at
  the end of the *text*, before the closing parenthesis. Otherwise the
  `)` or `;` becomes part of the string, and GCC still reports errors.
- Trying to fix line 10 because two of the errors name it. Fix the first
  message, compile again, and see what is left.

## Problem 3 — Fix the typo

**Problem.** A misspelled function name causes an `implicit declaration`
error.

**Worked solution.** The starter has `pritnf("Fixed!\n");`. The message
names the culprit and suggests the fix:

    exercises/10/homework/03-fix-the-typo.c: In function 'main':
    exercises/10/homework/03-fix-the-typo.c:9:5: error: implicit declaration of function 'pritnf'; did you mean 'printf'? [-Wimplicit-function-declaration]
        9 |     pritnf("Fixed!\n");
          |     ^~~~~~
          |     printf

Fix the spelling:

```c
// Homework 10, problem 3 -- solution.
//
// Fix: pritnf corrected to printf.

#include <stdio.h>

int main(void) {
    printf("Fixed!\n");
    return 0;
}
```

**Common mistakes.**

- Adding another `#include` to make the error go away. The header is
  already there. When GCC suggests `did you mean 'printf'?`, the fix is
  almost always the real function spelled correctly.

## Problem 4 — Fix the warnings

**Problem.** The file compiles, but with two warnings. The starter is:

```c
// Homework 10, problem 4. This file compiles, but with two warnings.
// Fix both, so that it compiles with no warnings and prints:
//   Keiko has 95 HP
//   Accuracy: 90%
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o warnings exercises/10/homework/04-fix-the-warnings.c
// Run:     .\warnings.exe

#include <stdio.h>

int main(void) {
    printf("%s has %d HP\n", "Keiko", "95");
    printf("Accuracy: %d%\n", 90);
    return 0;
}
```

GCC prints:

    exercises/10/homework/04-fix-the-warnings.c: In function 'main':
    exercises/10/homework/04-fix-the-warnings.c:12:21: warning: format '%d' expects argument of type 'int', but argument 3 has type 'char *' [-Wformat=]
       12 |     printf("%s has %d HP\n", "Keiko", "95");
          |                    ~^                 ~~~~
          |                     |                 |
          |                     int               char *
          |                    %s
    exercises/10/homework/04-fix-the-warnings.c:13:26: warning: unknown conversion type character '\x0a' in format [-Wformat=]
       13 |     printf("Accuracy: %d%\n", 90);
          |                          ^~

**How to think about it.** Take them one at a time.

- The first warning: `%d` wants a number, but `"95"` is a string. The
  sentence talks about a number of HP, so remove the quotes.
- The second warning: the `%` after `%d` starts a new placeholder, and
  the character after it is the new line, which GCC writes as `'\x0a'`.
  A new line is not a placeholder letter. To print a percent sign, write
  `%%`.

**Worked solution.**

```c
// Homework 10, problem 4 -- solution.
//
// Fixes:
//   1. "95" changed to 95, a number for %d.
//   2. The lone % before \n changed to %%.

#include <stdio.h>

int main(void) {
    printf("%s has %d HP\n", "Keiko", 95);
    printf("Accuracy: %d%%\n", 90);
    return 0;
}
```

Output:

    Keiko has 95 HP
    Accuracy: 90%

**Common mistakes.**

- Running the program after the warnings and calling it done. The
  starter does build, but the first line prints a meaningless number
  instead of `95`, and what the second line does depends on the C
  library. A warning is a bug report, not a suggestion.
- Fixing the first warning by changing `%d` to `%s`. It removes the
  warning and prints the right text, but the value is a number, and
  numbers go with `%d`.

## Challenge — Three in a row

**Problem.** Three mistakes, fixed one at a time.

**How to think about it.** Compile, fix the first error, compile again.
The starter is:

```c
// Homework 10, challenge. Three bugs: a missing semicolon, an
// unfinished string, and a misspelled main. Fix them one at a time,
// compiling after each fix, until the program prints:
//   Starting up
//   Working
//   done
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o three exercises/10/homework/05-three-in-a-row.c
// Run:     .\three.exe

#include <stdio.h>

int mian(void) {
    puts("Starting up")
    puts("Working");
    puts("done);
    return 0;
}
```

The first compile:

    exercises/10/homework/05-three-in-a-row.c: In function 'mian':
    exercises/10/homework/05-three-in-a-row.c:14:24: error: expected ';' before 'puts'
       14 |     puts("Starting up")
          |                        ^
          |                        ;
       15 |     puts("Working");
          |     ~~~~
    exercises/10/homework/05-three-in-a-row.c:16:10: warning: missing terminating " character
       16 |     puts("done);
          |          ^
    exercises/10/homework/05-three-in-a-row.c:16:10: error: missing terminating " character
       16 |     puts("done);
          |          ^~~~~~~
    exercises/10/homework/05-three-in-a-row.c:17:5: error: expected expression before 'return'
       17 |     return 0;
          |     ^~~~~~
    exercises/10/homework/05-three-in-a-row.c:17:14: error: expected ';' before '}' token
       17 |     return 0;
          |              ^
          |              ;
       18 | }
          | ~
    exercises/10/homework/05-three-in-a-row.c:18:1: warning: control reaches end of non-void function [-Wreturn-type]
       18 | }
          | ^

The first message is the missing `;` on line 14. Add it and compile
again. The `;` was added at the end of a line, so the line numbers do not
change, and the rest of the list is the same as before: the unfinished
string on line 16 and what follows from it. The last warning, `control
reaches end of non-void function`, also follows from it: GCC lost the
`return 0;` inside the broken string.

Add the closing `"` and compile again. Now there is no `In function`
line and no line number in your file:

    ...ld.exe: ...libmingw32.a(lib64_libmingw32_a-crtexewin.o): in function `main':
    ...crtexewin.c:66:(.text.startup+0xb3): undefined reference to `WinMain'
    collect2.exe: error: ld returned 1 exit status

The code compiles; the linker cannot find `main`. Rename `mian` to `main`
for the last pass. The loop, working as intended.

**Worked solution.**

```c
// Homework 10, challenge -- solution.
//
// Fixes:
//   1. Missing ; added after the first puts call.
//   2. Closing " added to "done".
//   3. mian corrected to main.

#include <stdio.h>

int main(void) {
    puts("Starting up");
    puts("Working");
    puts("done");
    return 0;
}
```

Output:

    Starting up
    Working
    done

**Common mistakes.**

- Fixing everything at once and losing track of which change did what.
  One error, one fix, compile again, even when you think you see them
  all.
- Missing the misspelled `main` while reading the code by eye. `mian`
  is easy to read past. GCC does not miss it, but it only reports it
  once the other errors are gone.

## Done?

That is the end of Part 2. You can install GCC and build a program,
print exactly what you want, comment your code, and read GCC's errors
and warnings. The Part 2 mini-project, the ASCII Name Banner, puts
`puts` and `printf` to work building a picture out of text. Then Part 3
covers variables, numbers, strings and input.
