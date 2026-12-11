# 07. Hello, World — Homework solutions

Try every problem on your own first. The homework is about the
struggle, not the answer. If a problem won't work, read its **How to
think about it** section and try again *before* looking at the worked
solution.

The `.c` solution files live in `exercises/07/homework/solutions/`.
The walkthroughs below explain *why* each solution looks the way it
does.

## Problem 1 — Greet yourself

**Problem.** Print a greeting, your first name, and your favourite game
on three separate lines.

**How to think about it.** `printf` prints exactly what is in its string,
and a new line only starts where the string has `\n`. Three lines means
three strings that each end in `\n`. Three `printf` calls is the
clearest way to write that; call order is line order on screen.

**Worked solution.**

```c
// Homework 07, problem 1 -- solution.
//
// Pick any greeting, name, and game. The point is that there are
// three printf calls, each ending in \n, producing three lines.

#include <stdio.h>

int main(void) {
    printf("Hello there!\n");
    printf("Keiko\n");
    printf("Minecraft\n");
    return 0;
}
```

When run, the terminal prints:

    Hello there!
    Keiko
    Minecraft

Three `puts` calls without `\n` give the same output.

**Common mistakes.**

- Forgetting the `\n`. Everything then lands on **one** line,
  `Hello there!KeikoMinecraft`, with the PowerShell prompt stuck to the
  end.
- Writing `/n` instead of `\n`. The slash leans the wrong way, so it is
  not an escape sequence; `/n` prints as the two characters `/` and `n`.
- Forgetting the quotes. `printf(Hello there!\n);` does not compile:
  without quotes, C reads `Hello` and `there` as names, not text.

## Problem 2 — Print a quote

**Problem.** Print a quote on the first line and the author on the
second line.

**How to think about it.** Two `printf` calls. The first prints the
quote (with its double quotes as part of the text); the second prints
the author with a dash in front.

One subtlety: the quote itself contains double quotes (`"`). C ends a
string at the next `"` it sees, so a plain `"` inside the string would
end it early. Write `\"` for each double quote that belongs to the text.
The backslash tells C that this quote is a character to print, not the
end of the string.

**Worked solution.**

```c
// Homework 07, problem 2 -- solution.
//
// The trick: write \" for each double quote that is part of the text,
// so the compiler does not take it as the end of the string.

#include <stdio.h>

int main(void) {
    printf("\"The best way to predict the future is to invent it.\"\n");
    printf("                                            - Alan Kay\n");
    return 0;
}
```

Output:

    "The best way to predict the future is to invent it."
                                                - Alan Kay

The leading spaces in the second string push the author near the right
side of the quote.

**Common mistakes.**

- Writing `printf(""The best way...."\n");`. The first `""` is an empty
  string, then C finds the word `The` and stops with an error such as
  `expected ')' before 'The'`.
- Wrapping the string in single quotes. That works in some languages,
  but not in C.
- Using **smart quotes** (`“ ”`) instead of straight quotes (`"`). Word
  processors insert these; code editors do not. VS Code is fine, but
  double-check text copied from a website. GCC reports them as
  `stray '\342' in program`.

## Problem 3 — Fix the error

**Problem.** A starter file has more than one mistake. Make it compile
and print `All good now.`

**How to think about it.** Compile the file. Read the first error. Fix
exactly what it mentions. Compile again, read the next error, and
repeat until the file compiles without errors or warnings. Then run it.

Do not try to spot every mistake by eye first. Errors are free hints.

**Worked solution.** The starter file looks like this:

```c
// Homework 07, problem 3: Fix the error.
//
// This file does not compile. There is more than one mistake.
// Fix everything until the last line printed is exactly:
//
//   All good now.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o fix exercises/07/homework/03-fix-the-error.c
// Run:     .\fix.exe

#include <studio.h>

int main(void) {
    Printf("Halfway there\n")
    printf("All good now.\n);
    return 0;
}
```

There are four problems. GCC reports them in two rounds:

1. The first compile stops at once with
   `fatal error: studio.h: No such file or directory` on line 11. The
   file is `stdio.h` (*standard input/output*), not `studio.h`. A
   **fatal** error stops GCC on the spot, so it says nothing about the
   rest of the file.
2. After that fix, GCC reads the rest and reports the other three in one
   go:
    - `implicit declaration of function 'Printf'; did you mean 'printf'?`
      on line 14. C is case sensitive, so `Printf` is not `printf`.
    - `expected ';' before 'printf'` on line 14. The first call has no
      `;` at the end. GCC notices only when it reaches the next word,
      `printf` on line 15, so the column points just past the `)`.
    - `missing terminating " character` on line 15. The second string
      has no closing `"`.

A working version:

```c
// Homework 07, problem 3 -- solution.
//
// Fixes:
//   1. <studio.h> corrected to <stdio.h>.
//   2. Printf corrected to printf (C is case sensitive).
//   3. Missing ; added after the first call.
//   4. Closing " added to the second string.

#include <stdio.h>

int main(void) {
    printf("Halfway there\n");
    printf("All good now.\n");
    return 0;
}
```

(Keep both `printf` lines or delete the first. As long as the file
compiles cleanly and the last output line is `All good now.`, it
counts.)

**Common mistakes.**

- Fixing one thing and running the old `.exe` instead of compiling
  again. If GCC failed, there is no new `.exe`, and `.\fix.exe` either
  does not exist or is left over from an earlier compile.
- Fixing `Printf` by inventing some other name. `stdio.h` only has the
  names it has. When in doubt, type the name slowly and check it
  against the book, or take GCC's `did you mean` suggestion.

## Challenge — Three-line story

**Problem.** Write a three-line micro-story (setup, problem, resolution)
with a block of `//` comment lines at the top explaining the story.

**How to think about it.** Two ingredients you already know: `//` lines
for comments and `printf` (or `puts`) for output. Sketch the story in
plain English first, then turn each line into a `printf` call ending in
`\n`.

**Worked solution.**

```c
// Homework 07, challenge -- solution.
//
// The exact story is up to the reader. This is one example.

// A small story about a player who walks into a cave, finds a locked
// chest, and remembers a riddle that lets her open it.

#include <stdio.h>

int main(void) {
    printf("A lone player walked into the cave and saw a chest.\n");
    printf("The chest was locked, and the key was nowhere in sight.\n");
    printf("She remembered the riddle on the wall and spoke the password.\n");
    return 0;
}
```

**Common mistakes.**

- Forgetting the `//` on a comment line. Then GCC tries to read it as
  code. Above `#include` that gives a long list of errors, the first of
  them `unknown type name 'A'`: a line that starts with a word looks to C
  like the start of a declaration. As always, the first error is the one
  to read.
- Writing an apostrophe in a comment line without `//`, such as
  `the player's chest`. Outside a comment, `'` starts a character, and
  GCC complains about a `missing terminating ' character`.

## Done?

If every problem compiled cleanly, you have finished your first chapter.
The next three chapters round out the terminal basics: **comments** for
leaving notes, the **print toolkit** for showing things exactly how you
want, and **reading compiler errors and warnings** for when something
goes wrong.
