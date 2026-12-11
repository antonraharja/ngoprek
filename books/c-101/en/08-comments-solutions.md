# 08. Comments and notes to yourself — Homework solutions

The `.c` solution files are in `exercises/08/homework/solutions/`.

## Problem 1 — Annotate a program

**Problem.** Add a header and two *why* comments without changing the
output.

**How to think about it.** Comments never affect output, so this is pure
communication. The header says what the file does; inline comments
explain choices a reader might wonder about. Here the reader might
wonder why there is only one player, why three lives, and why the score
is zero.

**Worked solution.**

```c
// Prints the status lines for one player at the start of a round.
// Used to check the layout of the scoreboard by eye.

#include <stdio.h>

int main(void) {
    printf("Player: Keiko\n"); // the scoreboard only tracks one player for now
    // Three lives, as in the arcade version this game copies.
    printf("Lives: 3\n");
    printf("Score: 0\n"); // the score is not carried over between rounds
    return 0;
}
```

Output, the same as before:

    Player: Keiko
    Lives: 3
    Score: 0

**Common mistakes.**

- `// print the lives` over the second line just repeats it. Explain
  *why* there are 3 lives, not *that* they are printed.
- Typing a comment line without `//`. GCC then reads it as code and the
  file stops compiling.

## Problem 2 — Find the bug by commenting out

**Problem.** Switch off one line so the output is `start` then `end`.

**How to think about it.** Run the program and compare its output with
the output you want. The extra line in the output tells you which
`printf` to switch off.

**Worked solution.**

```c
#include <stdio.h>

int main(void) {
    printf("start\n");
    // printf("this line should not be here\n");
    printf("end\n");
    return 0;
}
```

**Common mistakes.**

- Deleting the line instead of commenting it. Commenting keeps it in
  case you want it back.
- Editing the `.c` file and running the old program without compiling
  again. The extra line still prints, because the program was made
  before the change.

## Problem 3 — Switch off a block

**Problem.** Use one `/* */` block to switch off the three middle lines.

**How to think about it.** Put `/*` on its own line just above the first
line to switch off, and `*/` on its own line just below the last.
Everything between them is ignored.

**Worked solution.**

```c
#include <stdio.h>

int main(void) {
    printf("first\n");
    /*
    printf("middle 1\n");
    printf("middle 2\n");
    printf("middle 3\n");
    */
    printf("last\n");
    return 0;
}
```

Output:

    first
    last

**Common mistakes.**

- Forgetting the closing `*/`. The comment then swallows the rest of the
  file, including `return 0;` and the closing `}`. GCC stops with
  `unterminated comment` and makes no program.
- Putting the `*/` below `printf("last\n");`. The file compiles, but
  `last` is switched off too.

## Problem 4 — The comment that ends too early

**Problem.** A `/* */` block switches off two lines, but one of them has
its own `/* */` comment. Make the file compile cleanly and print `first`
and `last`.

**How to think about it.** Compile it and read the first message:

    exercises/08/homework/04-nested-comment.c:14:27: warning: '/*' within comment [-Wcomment]

Line 14,
column 27 is the `/*` of `/* old greeting */`. A block comment ends at
the first `*/`, so the outer block ends right after `old greeting`.
`printf("middle 2\n");` becomes code again, and the lone `*/` on line 16
gives the error. The fix is to stop the inner comment from using `*/`.

**Worked solution.** Change the inner comment to `//`:

```c
#include <stdio.h>

int main(void) {
    printf("first\n");
    /*
    printf("middle 1\n"); // old greeting
    printf("middle 2\n");
    */
    printf("last\n");
    return 0;
}
```

Output:

    first
    last

Another correct answer: remove the outer `/*` and `*/` lines and put
`//` in front of each of the two middle lines instead. Then the inner
`/* old greeting */` can stay as it is, because it is inside a `//`
comment.

**Common mistakes.**

- Deleting the lone `*/` on its own line. The error goes away, but
  `middle 2` prints, because that line is not inside any comment.
- Ignoring the warning because the file seems to compile after a
  partial fix. The homework asks for no warnings; the
  `'/*' within comment` warning means a comment ends somewhere you did
  not expect.

## Challenge — Why, not what

**Problem.** Replace repeat-the-code comments with useful ones.

**How to think about it.** For each line, ask "would a reader already
know this from the code?" If yes, the comment is noise — cut it or give
the reason instead.

**Worked solution.** Before:

```c
// Homework 08, challenge: rewrite these comments to explain WHY,
// or delete them.

#include <stdio.h>

int main(void) {
    printf("Lives: 3\n"); // print lives 3
    printf("Lives: 2\n"); // print lives 2
    puts("Game over");    // call puts
    return 0;
}
```

After:

```c
#include <stdio.h>

int main(void) {
    printf("Lives: 3\n"); // standard start; three tries per game
    printf("Lives: 2\n"); // player walked into the lava
    puts("Game over");
    return 0;
}
```

The `puts` line lost its comment. "Call puts" repeats the code, and
there is no surprise to explain, so no comment is the right comment.

**Common mistakes.**

- Rewording every comment instead of cutting. Sometimes the best comment
  is none — if the code is clear, silence is fine.

## Done?

You can now leave notes that help instead of clutter, and switch code on
and off without deleting it. Next is **The print toolkit**, deeper into
showing things on screen.
