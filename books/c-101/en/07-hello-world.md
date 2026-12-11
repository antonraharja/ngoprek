# 07. Hello, World

The traditional first program in any language prints `Hello, world!` and
exits. It is tiny, but writing it proves the compiler is installed, the
editor is set up, and the terminal can build and run programs. This
chapter writes it, breaks it to see an error, then fixes it.

## The whole program

Open `exercises/07/01-hello.c` in VS Code. The file contains this:

```c
// Chapter 07 example: the first program.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o hello exercises/07/01-hello.c
// Run:     .\hello.exe

#include <stdio.h>

int main(void) {
    printf("Hello, world!\n");
    return 0;
}
```

In the VS Code terminal, compile it:

    gcc -std=c17 -Wall -Wextra -pedantic -o hello exercises/07/01-hello.c

Then run it:

    .\hello.exe

The terminal prints:

    Hello, world!

That is the whole program. The rest of this chapter explains each part
of it, and what the two commands do.

## The parts every program needs

The first three lines start with `//`. They are comments, notes for
humans that the compiler ignores. The lines after them are the program,
and every C program in this part of the book has the same parts:

- **`#include <stdio.h>`** brings in `stdio.h`, the part of C's standard
  library for input and output (the name is short for "standard
  input/output"). It is what lets the program use `printf`. C only knows
  about the library parts a file asks for.
- **`int main(void) { ... }`** is where the program starts. C runs the
  lines between the curly braces `{` and `}`, from top to bottom.
- **`return 0;`** ends the program and reports back to Windows that it
  finished without a problem. `0` means "success".

For now, treat these parts as a frame you copy into every file. You
write your own code inside `main`, above `return 0;`. Chapter 21 explains
functions fully, and Chapter 25 explains `#include` and header files.

Look at the two lines inside `main`. Each one ends with a semicolon `;`.
In C, a line that does something, called a **statement**, ends with `;`.
The semicolon marks where one statement ends and the next begins.
Forgetting it is the most common mistake in C, and this chapter shows the
error it causes.

The lines inside `main` start with four spaces. C does not need them, but
C code is written that way so you can see at a glance what is inside the
braces. VS Code adds the spaces for you when you press **Enter** after a
`{`.

Since the frame never changes, the book often shows only the lines that
go **inside `main`**, like this:

```c
printf("Hello, world!\n");
```

To try such lines, put them inside `main`, above `return 0;`, in a file
that has the other parts.

## Compiling and running

C is a **compiled** language. The computer cannot run the text in a `.c`
file directly, so a program called the **compiler** first translates the
whole file into a form the computer can run. On Windows, that form is an
`.exe` file.

Making and running a C program is two separate steps:

1. **Compile.** `gcc` reads the `.c` file. If it finds a mistake anywhere
   in the file, it prints an error and stops, and no `.exe` is made. If
   the file is fine, it writes the `.exe` and prints nothing.
2. **Run.** `.\hello.exe` runs the program the compiler made.

The `.exe` stays in your folder after it runs. You can run it again as
often as you like without compiling again. Copy it to another Windows
computer and it runs there too, without GCC.

::: warn
The `.exe` is a snapshot of the `.c` file at the moment you compiled it.
If you edit and save the `.c` file and then run `.\hello.exe` again, you
run the **old** program. After every change: save, compile, run.
:::

The compile command is long, but every part has a job:

| Part | What it does |
|---|---|
| `gcc` | Runs the compiler. |
| `-std=c17` | Uses the 2017 edition of the C standard, the one this book follows. |
| `-Wall -Wextra` | Turns on **warnings**: messages about code that compiles but is probably a mistake. |
| `-pedantic` | Also warns about code that only works in GCC and is not standard C. |
| `-o hello` | Names the output `hello`. GCC adds `.exe` on Windows. |
| `exercises/07/01-hello.c` | The file to compile. |

Without `-o hello`, GCC names the program `a.exe`. Without the `-W`
options, GCC stays quiet about many mistakes that the book wants you to
see. Type the whole command every time; in the VS Code terminal, the
**Up arrow** key brings back the last command, so you rarely type it out
in full.

The `.\` in front of `hello.exe` means "in this folder". PowerShell only
runs a program from the current folder if you say so.

## What `printf` does

`printf` is a **function** — a named piece of code that does a job when
you ask for it. The name is short for "print formatted". Its job is to
write the text you give it to the terminal.

The parentheses `(` and `)` after the name are how you ask the function
to run. Anything between them is what you give it.

```c
printf("Hello, world!\n");
//     ^^^^^^^^^^^^^^^^^
//     this is what we are giving to printf
```

The things you give a function are called **arguments**. The program
above gives `printf` one: the string `"Hello, world!\n"`.

::: try-this
Change the text inside the quotes to your own name, keeping the `\n`
before the closing quote. Save, compile and run it again. The terminal
should now print your name.
:::

## Strings

The text `"Hello, world!\n"` is a **string** — a sequence of characters.
In C, strings are written between **double quotes** `"`. Single quotes
do not make a string; they hold a single character, which Chapter 13
covers. `printf('Hello, world!');` does not compile.

The quotes are not part of the string. They mark *where the string
starts* and *where it ends*. When the string prints, only what is between
the quotes appears.

Two pairs of characters inside a string do not print as they are
written:

- **`\n`** is a **newline**. It moves the output to the start of the
  next line. A backslash `\` followed by a letter is an **escape
  sequence**: two characters in the source that stand for one character
  in the output.
- **`\"`** is a double quote that is part of the text. Without the
  backslash, C would take that `"` as the end of the string.

```c
printf("She said \"hi\".\n");
```

prints:

    She said "hi".

`printf` treats one more character specially: `%`. To print a percent
sign with `printf`, write it twice, `%%`. Chapter 9 explains what `%`
is for.

## New lines are up to you

`printf` prints exactly what is in the string and nothing more. It does
not start a new line unless the string contains `\n`. The file
`exercises/07/02-newlines.c` shows what that means:

```c
// Two calls, one line: the first string has no \n at the end.
printf("Hello, ");
printf("world!\n");

// One call, three lines: each \n starts a new line.
printf("one\ntwo\nthree\n");

// \" puts a double quote inside the string.
printf("She said \"hi\".\n");
```

Output:

    Hello, world!
    one
    two
    three
    She said "hi".

The first two calls print on the same line, because the first string
does not end in `\n`. The third call prints three lines, because its
string has three `\n` in it.

::: try-this
In `01-hello.c`, delete the `\n` so the line reads
`printf("Hello, world!");`. Compile and run it. Where does the
PowerShell prompt appear now? Put the `\n` back afterwards.
:::

## `puts`: one line at a time

`stdio.h` has a second printing function, `puts` ("put string"). It
prints the string and then a new line, so you do not write `\n`. The
file `exercises/07/03-puts.c`:

```c
puts("Hello, world!");
puts("puts adds the new line itself.");
printf("printf needs it written out.\n");
```

Output:

    Hello, world!
    puts adds the new line itself.
    printf needs it written out.

Use `puts` when you want to print one whole line of fixed text. Use
`printf` when you want control over where lines break, and from Chapter
9 on, when you want to print values. Writing `\n` in a `puts` string
gives you an empty line after it, because `puts` adds its own.

## Comments

A **comment** is text the compiler ignores. Comments are for the humans
reading the code. A single-line comment starts with `//`:

```c
// This line is a comment. The compiler ignores it.
printf("Hello, world!\n"); // A comment can also sit at the end of a line.
```

To write a longer block of notes, use several `//` lines in a row:

```c
// Anything in here is ignored.
// Useful for long explanations
// or for temporarily turning off
// a block of code.
printf("Still runs.\n");
```

Use comments to explain *why* the code does something, not what each
line does. Good code already says *what*. The file
`exercises/07/04-comments.c` has more examples, and Chapter 08 covers
comments in detail.

## Making and reading errors

Now break the program on purpose. In `01-hello.c`, remove the closing
quote so the line reads:

```c
printf("Hello, world!\n);
```

Save and compile it. GCC refuses to make the `.exe` and prints this:

    exercises/07/01-hello.c: In function 'main':
    exercises/07/01-hello.c:8:12: warning: missing terminating " character
        8 |     printf("Hello, world!\n);
          |            ^
    exercises/07/01-hello.c:8:12: error: missing terminating " character
        8 |     printf("Hello, world!\n);
          |            ^~~~~~~~~~~~~~~~~~
    exercises/07/01-hello.c:9:5: error: expected expression before 'return'
        9 |     return 0;
          |     ^~~~~~
    exercises/07/01-hello.c:9:14: error: expected ';' before '}' token
        9 |     return 0;
          |              ^
          |              ;
       10 | }
          | ~

The first line, `In function 'main':`, says which part of the file the
messages below are about. Then each message has the same layout. Read
the first one in this order:

1. **The file name and line number** (`01-hello.c:8`). This is *where*
   the problem is. Look here first.
2. **The column** (`12`). This is how far along the line GCC noticed
   the problem, counting characters from the left. Here it is the
   opening quote.
3. **The kind of message**: `error` means the program cannot be
   compiled. `warning` means it could be, but something looks wrong.
4. **The message** (`missing terminating " character`). This is *what*
   went wrong. GCC saw the opening quote and started a string, but the
   line ended before the closing one.

Under each message GCC prints the line itself and marks the spot with
`^`. Some messages, like the last one, also show what GCC would expect
there.

One mistake can produce several messages. GCC lost track of where the
string ended, so it also got confused about the lines after it. **Fix
the first message, then compile again.** The later ones often go away on
their own. Here, putting the quote back fixes all of them.

Errors are not punishments. They tell you exactly which line to look at
and hint at what is wrong. Chapter 10 covers reading them in more
depth.

::: try-this
Fix the missing quote so the program compiles again. Then try two more
mistakes, one at a time, and read what GCC says about each:

- Delete the `;` at the end of the `printf` line.
- Change `printf` to `prinf`.

*(No need to write down an answer. Just notice which line and column
GCC points at, and what the message suggests.)*
:::

## A note on whitespace and case

C **does not** use indentation or line breaks to understand your code.
An extra space, an empty line, or a `{` on a line of its own makes no
difference to the compiler. That is why C needs `;`: without line breaks
to go by, the semicolon is how it tells statements apart. C programmers
still indent in a consistent way, because people do read indentation.

C **does** care about capital letters. `printf` is a different word from
`Printf` and `PRINTF`. Write `Printf("Hello, world!\n");` and GCC
stops with:

    exercises/07/01-hello.c:8:5: error: implicit declaration of function 'Printf'; did you mean 'printf'? [-Wimplicit-function-declaration]

"Implicit declaration" means GCC has never heard of a function with that
name. It even suggests the name you probably meant.

## Homework

The homework files are in `exercises/07/homework/`. Open each starter in
VS Code, read the comment at the top, and finish the file so it compiles
without errors or warnings and produces the expected output. The comment
at the top also gives the command that compiles it.

Most starters already have the frame and a `// TODO` comment inside
`main`. They compile as they are and print nothing. Write your code where
the comment is.

::: homework
### Problem 1 — Greet yourself

Open `exercises/07/homework/01-greet-yourself.c`. Write three `printf`
calls so that running the program shows, on three separate lines:

- a greeting (your choice of words),
- your first name,
- the name of your favourite game.

### Problem 2 — Print a quote

Open `exercises/07/homework/02-print-quote.c`. Print a famous quote on
the first line and the author's name on the second line in this format:

    "The best way to predict the future is to invent it."
                                                - Alan Kay

The double quotes around the quote must appear in the output. (Exact
spacing before the author does not matter, as long as the quote is on
one line and the author is on the next. Stick to the characters on an
English keyboard: letters such as `é` or a long dash `—` can show up
garbled in PowerShell.)

### Problem 3 — Fix the error

Open `exercises/07/homework/03-fix-the-error.c`. The file does not
compile. Read the errors GCC prints, fix the file, and compile and run
it until you see:

    All good now.

There is more than one mistake in the file. Find them all.

### Challenge — Three-line story

Open `exercises/07/homework/04-three-line-story.c`. Write a three-line
micro-story where:

- the first line sets the scene,
- the second line introduces a problem,
- the third line resolves the problem.

Each line should be printed by its own `printf` or `puts` call. Add a
block of `//` comment lines at the top explaining, in plain English, what
your story is about.
:::

Stuck or finished? Open the
[homework solutions page](07-hello-world-solutions.html) for a walkthrough.
