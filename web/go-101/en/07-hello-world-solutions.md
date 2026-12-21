# 07. Hello, World — Homework solutions

Try every problem on your own first. The homework is about the
struggle, not the answer. If a problem won't work, read its **How to
think about it** section and try again *before* looking at the worked
solution.

The `.go` solution files live in `exercises/07/homework/solutions/`.
The walkthroughs below explain *why* each solution looks the way it
does.

## Problem 1 — Greet yourself

**Problem.** Print a greeting, your first name, and your favourite game
on three separate lines.

**How to think about it.** `fmt.Println` writes one line per call. Three
lines means three `fmt.Println` calls; call order is line order on screen.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	fmt.Println("Hello there!")
	fmt.Println("Keiko")
	fmt.Println("Roblox")
}
```

When run, the terminal prints three lines.

Output:

    Hello there!
    Keiko
    Roblox

**Common mistakes.**

- Putting all three things in one `fmt.Println` call separated by commas.
  That works, but everything lands on **one** line with spaces between,
  not three lines.
- Forgetting the quotes. `fmt.Println(Hello there!)` is an error: without
  quotes Go reads `Hello` and `there` as names, not text.

## Problem 2 — Print a quote

**Problem.** Print a quote on the first line and the author on the
second line.

**How to think about it.** Two `fmt.Println` calls. The first prints the
quote (with its double quotes as part of the text); the second prints
the author with a dash in front.

One subtlety: the quote itself contains double quotes (`"`). If you also
wrap the whole string in double quotes, Go loses track of where the
string ends. Two ways out:

1. Wrap the outer string in **backticks**: `` `"quote here"` ``.
2. Keep double quotes outside and use `\"` (a backslash before the
   inner quote) so Go knows that quote is part of the text.

The first option is simpler. Use it.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	fmt.Println(`"The best way to predict the future is to invent it."`)
	fmt.Println("                                            - Alan Kay")
}
```

The leading spaces in the second call push the author near the right side
of the quote.

**Common mistakes.**

- Writing `fmt.Println(""The best way..."")`. The first `""` is an empty
  string, then Go finds the word `The` and stops with
  `syntax error: unexpected name The in argument list; possibly missing comma or )`.
- Wrapping the string in single quotes. That works in some languages, but
  not in Go.
- Using **smart quotes** (`“ ”`) instead of straight quotes (`"`). Word
  processors insert these; code editors do not. VS Code is fine, but
  double-check text copied from a website. Go reports them as
  `invalid character U+201C '“' in identifier`.

## Problem 3 — Fix the error

**Problem.** A starter file has more than one mistake. Make it run and
print `All good now.`

**How to think about it.** Run the file. Read the first error. Fix
exactly what it mentions. Run again, read the next error, and repeat
until the file runs.

Do not try to spot every mistake by eye first. Errors are free hints.

**Worked solution.** The starter file looks like this. The line numbers
Go reports count the comment lines at the top.

```go
// Homework 07, problem 3: Fix the error.
//
// This file does not run. There is more than one mistake.
// Fix everything until the last line printed is exactly:
//
//   All good now.
//
// Run with: go run exercises/07/homework/03-fix-the-error.go

package main

import "fmt"

func main() {
	fmt.println("Halfway there)
	fmt.Prinln("All good now."
}
```

There are four problems. Go reports them in this order, because it cannot
check names until the punctuation of the whole file is correct:

1. The first string is missing its closing `"`. Go says
   `newline in string` on line 15.
2. The second call is missing its closing `)`. After the first fix, Go
   says `syntax error: unexpected newline in argument list; possibly
   missing comma or )` on line 16.
3. `fmt.println` should be `fmt.Println` (Go is case sensitive). Go says
   `undefined: fmt.println (but have Println)`.
4. `fmt.Prinln` is not a real function. Go says `undefined: fmt.Prinln` in
   the same run as problem 3.

A working version:

```go
package main

import "fmt"

func main() {
	fmt.Println("Halfway there")
	fmt.Println("All good now.")
}
```

(Keep both `fmt.Println` lines or delete the first. As long as the file
runs and the last output line is `All good now.`, it counts.)

**Common mistakes.**

- Fixing the first line but not running again before checking the
  second. Each run shows you what Go can see *now*, so running each time
  keeps the feedback loop tight.
- Fixing `Prinln` by inventing some other function. `fmt` only has the
  names it has. When in doubt, type the name slowly and check it against
  the book.

## Challenge — Three-line story

**Problem.** Write a three line micro-story (setup, problem, resolution)
with a block of `//` comment lines at the top explaining the story.

**How to think about it.** Two ingredients you already know: `//` lines
for comments and `fmt.Println` for output. Sketch the story in plain
English first, then turn each line into a `fmt.Println` call.

**Worked solution.**

```go
// A small story about a player who walks into a cave, finds a locked
// chest, and remembers a riddle that lets her open it.

package main

import "fmt"

func main() {
	fmt.Println("A lone player walked into the cave and saw a chest.")
	fmt.Println("The chest was locked, and the key was nowhere in sight.")
	fmt.Println("She remembered the riddle on the wall and spoke the password.")
}
```

**Common mistakes.**

- Forgetting the `//` on a comment line. Then Go tries to read it as
  code. Above `package main` that gives an error such as
  `expected 'package', found A`.
- Putting a comment in the middle of a code line without `//`. Everything
  after `//` on a line is a comment; without `//`, it is code.

## Done?

If every problem ran cleanly, you have finished your first chapter. The
next three chapters round out the terminal basics: **comments** for
leaving notes, the **print toolkit** for showing things exactly how you
want, and **reading error messages** for when something goes wrong.
