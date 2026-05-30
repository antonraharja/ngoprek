# 07. Hello, World

The traditional first program in any language prints the words `Hello,
world!` and then exits. It is a tiny program, but writing it proves
that the language is installed, the editor is set up, and the terminal
can run files. This chapter writes that program, breaks it on purpose
to see what an error looks like, and then fixes it.

## The whole program

Open `exercises/07/01-hello.lua` in VS Code. The file contains one line:

```lua
print("Hello, world!")
```

In the VS Code terminal, run it:

    lua exercises/07/01-hello.lua

The terminal prints:

    Hello, world!

That is the whole program. The rest of this chapter explains what every
part of that one line means.

## What `print` does

`print` is a **function**. A function is a piece of code that has a
name and does a job when you ask for it. The job of `print` is to take
whatever you give it and write it to the terminal, followed by a new
line.

The parentheses `(` and `)` after the function name are how you ask the
function to run. Anything between them is what you are giving it.

```lua
print("Hello, world!")
--    ^^^^^^^^^^^^^^^
--    this is what we are giving to print
```

In Lua, the things you give to a function are called **arguments**. The
program above gives `print` one argument: the string `"Hello, world!"`.

::: try-this
Change the text inside the quotes to your own name. Save the file. Run
it again. The terminal should now print your name.
:::

## Strings

The text `"Hello, world!"` is called a **string**. A string is just a
sequence of characters. In Lua, strings are written between **double
quotes** `"` or **single quotes** `'`. Both forms work:

```lua
print("Hello, world!")
print('Hello, world!')
```

The quotes are not part of the string. They are markers that tell Lua
*here is where the string starts* and *here is where it ends*. When
the terminal prints the string, only what is between the quotes appears.

## Printing more than one thing

`print` can take more than one argument. Separate the arguments with
commas:

```lua
print("Hello,", "world!")
```

The terminal prints `Hello,` then a tab, then `world!`, all on one line.
`print` puts a tab between each argument and a new line at the end.

If you want a different separator, build a single string yourself with
`..` (two dots), which sticks strings together:

```lua
print("Hello, " .. "world!")
```

Now the output is `Hello, world!` with a single space between the two
words, because the space is inside the first string.

::: try-this
Make `print` show **three** things on one line: the word `lua`, the
number `5`, and the word `is_fast`. Run it. Notice that the number
appears even though it has no quotes around it.
:::

## Comments

A **comment** is text in your file that Lua ignores when it runs the
program. Comments are for the humans reading the code. In Lua, a
single-line comment starts with `--`:

```lua
-- This line is a comment. Lua does not run it.
print("Hello, world!")  -- A comment can also sit at the end of a line.
```

A comment that spans many lines starts with `--[[` and ends with `]]`:

```lua
--[[
  Anything in here is ignored.
  Useful for long explanations
  or for temporarily turning off
  a block of code.
]]
print("Still runs.")
```

Use comments to explain *why* the code does something, not what each
line does. Good code already says *what*.

## Making and reading errors

Now break the program on purpose. In `01-hello.lua`, remove the last
quote so the line looks like this:

```lua
print("Hello, world!)
```

Save and run it. Lua will refuse to run the file and print an error
that looks something like this:

    lua: exercises/07/01-hello.lua:1: unfinished string near
    '"Hello, world!)'
    stack traceback:
            [C]: in ?

Read errors in this order:

1. **The file name and line number** (`01-hello.lua:1`). This is *where*
   the problem is. Always look here first.
2. **The short message** (`unfinished string near ...`). This is *what*
   went wrong. "Unfinished string" means Lua started reading a string
   when it saw the opening quote but never found the closing quote.
3. **The snippet after `near`** shows the bit of code that confused Lua.

Errors are not punishments. They are Lua telling you exactly which
line to look at and giving you a hint about what is wrong.

::: try-this
Fix the missing quote so the program runs again. Then try a different
mistake: change `print` to `prnt` and run it. Read the new error. What
does the wording suggest? *(There is no need to write down an answer.
Just notice.)*
:::

## A note on whitespace and case

Lua does not care how many spaces or blank lines are in your file. All
three of these run the same way:

```lua
print("Hello, world!")
```

```lua
    print(   "Hello, world!"   )
```

```lua


print("Hello, world!")


```

Lua **does** care about capital letters. `print` is a different word
from `Print` and `PRINT`. The built-in name is spelled in lower case.

## Homework

The homework files are in `exercises/07/homework/`. Open each starter
file in VS Code, read the comment at the top, and finish the file so
it runs and produces the expected output.

::: homework
### Problem 1 — Greet yourself

Open `exercises/07/homework/01-greet-yourself.lua`. The file is empty
except for a comment. Write three `print` calls so that when you run
the file the terminal shows, on three separate lines:

- a greeting (your choice of words),
- your first name,
- the name of your favourite game.

### Problem 2 — Print a quote

Open `exercises/07/homework/02-print-quote.lua`. Print a famous quote
on the first line and the author's name on the second line in this
format:

    "The best way to predict the future is to invent it."
                                                — Alan Kay

(The dash before the author can be a regular hyphen `-`. The exact
spacing does not matter, as long as the quote is on one line and the
author is on the next.)

### Problem 3 — Fix the error

Open `exercises/07/homework/03-fix-the-error.lua`. The file does not
run. Read the error Lua prints, fix the file, and run it until you see:

    All good now.

There is more than one mistake in the file. Find them all.

### Challenge — Three-line story

Open `exercises/07/homework/04-three-line-story.lua`. Write a three
line micro-story where:

- the first line sets the scene,
- the second line introduces a problem,
- the third line resolves the problem.

Each line should be printed by its own `print` call. Add a `--[[ ]]`
multi-line comment at the top of the file explaining, in plain English,
what your story is about.
:::

Stuck or finished? Open the
[homework solutions page](07-hello-world-solutions.html) for a walkthrough.
