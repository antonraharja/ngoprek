# 08. Comments and notes to yourself

You met comments briefly in Chapter 07: text the compiler ignores. They
let you leave notes for the most forgetful programmer you will ever work
with — yourself, next week. Good comments turn a wall of code back into
something you can read.

As in Chapter 07, short examples show only the lines that go inside
`main`.

## The two kinds of comment

A **single-line comment** starts with `//`. Everything from there to the
end of the line is ignored:

```c
// This whole line is a note for a human.
printf("Hi\n"); // A note can also sit after some code.
```

For a **multi-line block of notes**, use several `//` lines in a row, or
use a **block comment**. A block comment starts with `/*` and ends with
`*/`, and the compiler ignores everything between them, across as many
lines as you like:

```c
/*
    This is a longer note. It can run for several lines.
    The compiler ignores all of it.
*/
printf("Still runs.\n");
```

A block comment can also sit inside a single line:

```c
printf("Hi\n"); /* a short note */
```

Use `//` for short notes and for commenting out single lines of code.
Use `/* */` blocks for a paragraph at the top of a file or any longer
explanation.

::: note
`/* */` is the older of the two. It is the only kind of comment in the
first C standard, from 1989, so you will see it everywhere in older C
code. `//` was added in 1999. Both are standard C17 and this book uses
both.
:::

::: try-this
Open `exercises/08/01-comment-styles.c`. It has three `printf` calls.
Add a single-line `//` comment above the first, an end-of-line comment
after the second, and a `/* */` block at the top explaining the file.
Compile and run it — the output should not change.
:::

## Comments are not compiled

GCC removes every comment before it compiles the rest. A comment never
ends up in the executable, so a program with a hundred lines of comments is
exactly as fast and as large as the same program without them. There is
no cost to writing a useful comment.

One place where `//` and `/*` are **not** comments: inside a string.
There they are just characters, and they print:

```c
printf("Visit https://ngoprek.org /* not a comment */\n");
```

Output:

    Visit https://ngoprek.org /* not a comment */

## Comment *why*, not *what*

The most common beginner mistake is comments that just repeat the
code:

```c
printf("Score: 0\n");  // print the score, 0
printf("Bonus: 10\n"); // print the bonus, 10
```

Those comments add nothing — the code already says *what* it does. A
useful comment explains *why*, or warns about something surprising:

```c
printf("Score: 0\n");  // players always start a round on zero
printf("Bonus: 10\n"); // bonus for finishing under par
```

A good rule: if the comment and the code say the same thing, delete the
comment. Save them for the *why*, the *gotcha*, and the *not obvious*.

## Commenting out code

Comments have a second job: switching code off without deleting it —
one of the most useful debugging tricks around.

Suppose a program misbehaves and you suspect one line. Put `//` in
front of it, compile and run again:

```c
printf("Step 1\n");
// printf("Step 2\n");
printf("Step 3\n");
```

Now "Step 2" never prints. If the problem goes away, you found your
culprit. To switch the line back on, delete the `//` — faster and safer
than deleting and retyping it later.

In VS Code, **Ctrl + /** adds `//` to the start of the current line, or
of every selected line. Press it again to remove them.

To switch off a whole block, put `//` in front of each line, or wrap it
in a `/* */` block:

```c
/*
printf("These three\n");
printf("lines are\n");
printf("all switched off\n");
*/
printf("Only this line runs.\n");
```

If you forget the closing `*/`, the comment runs to the end of the file,
taking the rest of `main` with it. GCC stops with
`error: unterminated comment` and points at the `/*` that was never
closed. Keep the closing `*/` on its own line, where it is easy to see.

## Block comments do not nest

A block comment ends at the **first** `*/` after its `/*`. Any `/*`
inside it is just ignored text. So a block comment cannot hold another
block comment. This trips people up when they comment out code that
already has a `/* */` note in it:

```c
printf("first\n");
/*
printf("middle 1\n"); /* old greeting */
printf("middle 2\n");
*/
printf("last\n");
```

The outer comment starts at the `/*` on the line after `first`. It ends
at the `*/` after `old greeting`, not at the one on its own line. So
`printf("middle 2\n");` is code again, and the lone `*/` below it is
code too. Put these lines inside `main` in a file called `nested.c`,
with `#include <stdio.h>` and `return 0;` around them, and GCC prints:

    nested.c: In function 'main':
    nested.c:6:27: warning: '/*' within comment [-Wcomment]
        6 |     printf("middle 1\n"); /* old greeting */
    nested.c:8:6: error: expected expression before '/' token
        8 |     */
          |      ^

The warning is the useful line. `-Wall` turns it on, and it points at
exactly the `/*` that caused the trouble. The error comes from the
stray `*/` that is now outside any comment.

Two ways out:

- Change the inner comment to `//`. A `//` comment can sit inside a
  `/* */` block without trouble.
- Comment out the lines with `//` instead of `/* */`. Select them in VS
  Code and press **Ctrl + /**.

Most C programmers write `//` for notes inside code, so that `/* */`
stays free for switching off blocks.

## Commenting out the wrong line

Comments can switch off any line, including the frame. Say `hello.c` in
your `c-work` folder has its `#include` commented out:

```c
// #include <stdio.h>

int main(void) {
    printf("Hi\n");
    return 0;
}
```

Compile it, and GCC answers:

    hello.c: In function 'main':
    hello.c:4:5: error: implicit declaration of function 'printf' [-Wimplicit-function-declaration]
        4 |     printf("Hi\n");
          |     ^~~~~~
    hello.c:1:1: note: include '<stdio.h>' or provide a declaration of 'printf'
      +++ |+#include <stdio.h>
        1 | // #include <stdio.h>

The error points at line 4, the `printf`, not at the comment on line 1.
Without the `#include`, GCC has never heard of `printf`. The `note`
below it says what is missing, and the `+++` line even shows the line
GCC suggests adding. (GCC also prints a warning about `printf` after
this; it has the same cause.)

So when commenting out a line causes an error somewhere else, look for
something that the commented-out line provided.

## A header for every file

A habit worth building: start each file with a short comment block
saying what it is for. Future-you will thank present-you.

```c
/*
Greeting program.
Asks for nothing; just prints a friendly welcome banner.
Written while learning Chapter 08.
*/

#include <stdio.h>

int main(void) {
    printf("Welcome!\n");
    return 0;
}
```

## Homework

Homework files are in `exercises/08/homework/`. Every file must compile
without errors or warnings after your changes, and each must keep its
`#include <stdio.h>` and `return 0;` switched on.

::: homework
### Problem 1 — Annotate a program

Open `exercises/08/homework/01-annotate.c`. It has a few lines of
working code with no comments. Add a `/* */` or `//` header saying what
the file does, plus at least two single-line `//` comments explaining
*why* a line is there (not *what* it does). The output must not change.

### Problem 2 — Find the bug by commenting out

Open `exercises/08/homework/02-comment-out.c`. One of its `printf`
lines produces output that should not be there. Comment out exactly one
line so the program prints only:

    start
    end

Do it by adding `//`, not by deleting the line.

### Problem 3 — Switch off a block

Open `exercises/08/homework/03-block-off.c`. Using a single `/* */` block
comment, switch off the three middle `printf` lines so only the first
and last lines print. Compile and run it to confirm.

### Problem 4 — The comment that ends too early

Open `exercises/08/homework/04-nested-comment.c`. It does not compile:
someone switched off two lines with a `/* */` block, but one of those
lines already had a `/* */` comment. Fix it so the file compiles
without errors or warnings and prints only:

    first
    last

Keep both middle lines in the file, switched off.

### Challenge — Why, not what

Open `exercises/08/homework/05-why-not-what.c`. It is full of useless
comments that just repeat the code. Rewrite each so it explains *why*
the line exists, or delete it if nothing useful can be said. Aim for
fewer, better comments.
:::

Stuck or finished? Open the
[homework solutions page](08-comments-solutions.html).
