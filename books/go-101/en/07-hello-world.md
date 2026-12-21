# 07. Hello, World

The traditional first program in any language prints `Hello, world!` and
exits. It is tiny, but writing it proves the language is installed, the
editor is set up, and the terminal can run files. This chapter writes it,
breaks it to see an error, then fixes it.

## The whole program

Open `exercises/07/01-hello.go` in VS Code: in the **Explorer** panel on
the left, click `exercises`, then `07`, then `01-hello.go`. The file
contains this:

```go
// Chapter 07 example: the first program.
// Run with: go run exercises/07/01-hello.go

package main

import "fmt"

func main() {
	fmt.Println("Hello, world!")
}
```

In the VS Code terminal, run it:

```bash
go run exercises/07/01-hello.go
```

The terminal prints one line.

Output:

    Hello, world!

That is the whole program. The rest of this chapter explains each part of
it.

## The three parts every program needs

The first two lines start with `//`. They are comments, notes for humans
that Go ignores. The lines after them are the program, and every Go
program in this part of the book has the same three parts:

- **`package main`** says this file is a program you can run, rather than
  a library for other programs to use.
- **`import "fmt"`** brings in `fmt`, the part of Go's standard library
  that prints text. Go only knows about the libraries a file asks for.
- **`func main() { ... }`** is where the program starts. Go runs the lines
  between the curly braces `{` and `}`, from top to bottom, and then the
  program ends.

For now, treat these three parts as a frame you copy into every file. You
write your own code inside `main`. Chapter 21 explains functions fully,
and Chapter 25 explains packages and imports.

The line inside `main` starts with a tab. Go does not need it, but all Go
code is written that way, and VS Code adds it for you when you save.

Since these parts never change, the book often shows only the lines that
go **inside `main`**, like this:

```go
fmt.Println("Hello, world!")
```

To try such lines, put them inside `main` in a file that has the other
parts.

## What `go run` does

Go is a **compiled** language. The computer cannot run the text in a
`.go` file directly, so a program called the **compiler** first translates
the whole file into a form the computer can run.

`go run` does both steps with one command:

1. It compiles the file. If the compiler finds a mistake anywhere in the
   file, it prints an error and stops. Nothing runs, not even the lines
   above the mistake.
2. It runs the compiled program, then throws the compiled copy away.

That is why no new program file (`01-hello.exe` on Windows, `01-hello` on
Ubuntu) appears in your folder. It is also
why `go run` can take a moment the first time.

## What `fmt.Println` does

`fmt.Println` is a **function** — a named piece of code that does a job
when you ask for it. The name has two parts: `fmt` is the library it lives
in, and `Println` (short for "print line") is the function. Its job is to
write whatever you give it to the terminal, followed by a new line.

The parentheses `(` and `)` after the name are how you ask the function
to run. Anything between them is what you give it.

```go
fmt.Println("Hello, world!")
//          ^^^^^^^^^^^^^^^
//          this is what we are giving to fmt.Println
```

In Go, the things you give a function are called **arguments**. The
program above gives `fmt.Println` one: the string `"Hello, world!"`.

::: try-this
Change the text inside the quotes to your own name. Save and run it
again. The terminal should now print your name.
:::

## Strings

The text `"Hello, world!"` is a **string** — a sequence of characters.
In Go, strings are written between **double quotes** `"`. Single quotes do
not make a string. `fmt.Println('Hello, world!')` stops with the error
`more than one character in rune literal`.

There is a second way to write a string, between **backticks** `` ` ``.
It is handy when the text itself contains double quotes:

```go
fmt.Println("Hello, world!")
fmt.Println(`Hello, "world"!`)
```

The quotes are not part of the string. They mark *where the string
starts* and *where it ends*. When the string prints, only what is between
the quotes appears. In the second line above, the double quotes are
between the backticks, so they are printed.

## Printing more than one thing

`fmt.Println` can take more than one argument. Separate them with commas.
The file `exercises/07/02-multiple-arguments.go` starts with this line
inside `main`:

```go
fmt.Println("Hello,", "world!")
```

The terminal prints `Hello,`, a space, then `world!`, all on one line.
`fmt.Println` puts a space between each argument and a new line at the
end.

To control the spacing yourself, build one string with `+`, which sticks
strings together:

```go
fmt.Println("Hello, " + "world!")
```

Now the output is `Hello, world!` with one space between the words,
because the space is inside the first string.

Chapter 9 shows `fmt.Printf`, a cleaner way to combine text and values.

::: try-this
Make `fmt.Println` show **three** things on one line: the word `go`, the
number `1`, and the word `is_fast`. Run it. Notice the number appears
even though it has no quotes around it.
:::

## Comments

A **comment** is text Go ignores when it compiles the program. Comments
are for the humans reading the code. A single-line comment starts with
`//`:

```go
// This line is a comment. Go does not run it.
fmt.Println("Hello, world!") // A comment can also sit at the end of a line.
```

To write a longer block of notes, use several `//` lines in a row:

```go
// Anything in here is ignored.
// Useful for long explanations
// or for temporarily turning off
// a block of code.
fmt.Println("Still runs.")
```

Use comments to explain *why* the code does something, not what each
line does. Good code already says *what*. The file
`exercises/07/03-comments.go` has more examples, and Chapter 8 covers
comments in detail.

## Making and reading errors

Now break the program on purpose. In `01-hello.go`, remove the last
quote so the line reads:

```go
fmt.Println("Hello, world!)
```

Save and run it. Go refuses to run the file and prints an error like
this one.

Output:

    # command-line-arguments
    exercises\07\01-hello.go:9:29: newline in string
    exercises\07\01-hello.go:9:29: syntax error: unexpected newline in argument list; possibly missing comma or )

The first line, `# command-line-arguments`, only says Go was compiling the
file you named. You typed the path with forward slashes. On Windows, Go
prints it with backslashes because that is how Windows writes paths; on
Ubuntu it keeps the forward slashes, `exercises/07/01-hello.go`. It is the
same file.

Read each error line in this order:

1. **The file name and line number** (`01-hello.go:9`). This is *where*
   the problem is. Look here first.
2. **The column** (`29`). This is how far along the line Go noticed the
   problem, counting characters from the left. The tab counts as one.
3. **The message** (`newline in string`). This is *what* went wrong. It
   means Go saw the opening quote and started a string, but the line ended
   before it found the closing one.

One mistake can produce more than one line. Here the second line is a
result of the first, so there is only one thing to fix.

Errors are not punishments. They tell you exactly which line to look at
and hint at what is wrong.

::: try-this
Fix the missing quote so the program runs again. Then try another
mistake: change `Println` to `Prinln` and run it. Read the new error. What
does the wording suggest? *(No need to write down an answer. Just
notice.)*
:::

## A note on whitespace and case

Go **does not** use indentation (the spaces and tabs at the start of a
line) to understand your code. An extra tab does not cause an error. Go
programmers still indent in one standard way, and VS Code does it for you
when you save.

Go **does** care about where some lines break. The `{` after `func main()`
must stay on the same line as `func main()`. Chapter 10 shows the error
you get otherwise.

Go **does** care about capital letters. `Println` is a different word
from `println` and `PRINTLN`. The name in `fmt` starts with a capital
letter, and `fmt.println` stops with the error
`undefined: fmt.println (but have Println)`. The part in brackets is Go
pointing you to the name it does have.

## Homework

The homework files are in `exercises/07/homework/`. Open each starter in
VS Code, read the comment at the top, and finish the file so it runs and
produces the expected output.

Most starters already have the three parts and one placeholder line,
`fmt.Println("TODO: replace this line")`. They run as they are and print
that line. Replace it with your own code. The placeholder is there because
Go refuses to compile a file that imports `fmt` without using it. Chapter
08 explains this.

::: homework
### Problem 1 — Greet yourself

Open `exercises/07/homework/01-greet-yourself.go`. The file has a comment
and the placeholder line. Write three `fmt.Println` calls so that running
the file shows, on three separate lines:

- a greeting (your choice of words),
- your first name,
- the name of your favourite game.

### Problem 2 — Print a quote

Open `exercises/07/homework/02-print-quote.go`. Print a famous quote
on the first line and the author's name on the second line, so the
output looks like this.

Output:

    "The best way to predict the future is to invent it."
                                                — Alan Kay

(The dash before the author can be a regular hyphen `-`. Exact spacing
does not matter, as long as the quote is on one line and the author is on
the next.)

### Problem 3 — Fix the error

Open `exercises/07/homework/03-fix-the-error.go`. The file does not
run. Read the error Go prints, fix the file, and run it until the last
line it prints is `All good now.`.

Output:

    Halfway there
    All good now.

There is more than one mistake in the file. Find them all.

### Challenge — Three-line story

Open `exercises/07/homework/04-three-line-story.go`. Write a three-line
micro-story where:

- the first line sets the scene,
- the second line introduces a problem,
- the third line resolves the problem.

Each line should be printed by its own `fmt.Println` call. Add a block of
`//` comment lines at the top explaining, in plain English, what your
story is about.
:::

Stuck or finished? Open the
[homework solutions page](07-hello-world-solutions.html) for a walkthrough.
