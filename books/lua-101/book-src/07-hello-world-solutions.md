# 07. Hello, World — Homework solutions

Try every problem on your own first. The point of the homework is the
struggle, not the answer. If you really cannot make a problem work,
read the **How to think about it** section for that problem and try
again *before* looking at the worked solution.

The actual `.lua` solution files live in
`exercises/07/homework/solutions/`. The walkthroughs below explain
*why* the solution looks the way it does.

## Problem 1 — Greet yourself

**Problem.** Print a greeting, your first name, and your favourite game
on three separate lines.

**How to think about it.** `print` writes one line for every call. To
get three lines, you call `print` three times. The order of the calls
is the order of the lines on screen.

**Worked solution.**

```lua
print("Hello there!")
print("Keiko")
print("Roblox")
```

When run, the terminal prints:

    Hello there!
    Keiko
    Roblox

**Common mistakes.**

- Putting all three things inside one `print` call separated by commas.
  That still works, but everything ends up on **one** line with tabs
  between, not three lines.
- Forgetting the quotes. `print(Hello there!)` is an error because
  without quotes Lua thinks `Hello` and `there` are names of variables,
  not text.

## Problem 2 — Print a quote

**Problem.** Print a quote on the first line and the author on the
second line.

**How to think about it.** This is two `print` calls. The first prints
the quote (with the surrounding double quotes as part of the text). The
second prints the author with a dash in front.

A small subtlety: the quote itself contains double quotes (`"`). If you
also wrap the whole string in double quotes, Lua will get confused
about where the string ends. Two ways out:

1. Wrap the outer string in **single** quotes: `'"quote here"'`.
2. Keep double quotes outside and use `\"` (a backslash before the
   inner quote) so Lua knows the inner quote is part of the text.

The first option is simpler for a beginner. Use it.

**Worked solution.**

```lua
print('"The best way to predict the future is to invent it."')
print("                                            - Alan Kay")
```

The leading spaces in the second `print` line up the author near the
right side of the quote.

**Common mistakes.**

- Writing `print(""The best way..."")`. The first `""` is an empty
  string, then `The` is read as a variable name, and Lua complains.
- Using **smart quotes** (`“ ”`) instead of straight quotes (`"`). Smart
  quotes are inserted by word processors but not by code editors.
  Inside VS Code this should not happen, but if you copy text from a
  website, double check.

## Problem 3 — Fix the error

**Problem.** A starter file has more than one mistake. Make it run and
print `All good now.`

**How to think about it.** Run the file. Read the first error. Fix
exactly the thing that error mentions. Run it again. Read the next
error. Repeat until the file runs.

Do not try to spot all the mistakes by eye before running. Errors are
free hints.

**Worked solution.** The starter file looks like this:

```lua
Print("Halfway there)
prnt('All good now.'
```

There are four problems:

1. `Print` should be `print` (Lua is case sensitive).
2. The first string is missing its closing `"`.
3. `prnt` is not a real function. The line should call `print`.
4. The last line is missing its closing `)`.

A working version:

```lua
print("Halfway there")
print("All good now.")
```

(You can keep both `print` lines or delete the first one. As long as
the file runs and the last line of output is `All good now.`, it
counts.)

**Common mistakes.**

- Fixing the first line but not running again before looking at the
  second. The second error is sometimes a *side effect* of the first.
  Running each time keeps the feedback loop tight.
- Trying to fix the spelling of `prnt` by inventing some other
  function. Lua only knows the names it knows. When in doubt, type the
  name slowly and check it against the book.

## Challenge — Three-line story

**Problem.** Write a three line micro-story (setup, problem, resolution)
with a multi-line comment at the top explaining the story.

**How to think about it.** Two ingredients you already know: `--[[ ]]`
for a multi-line comment, and `print` for output. Sketch the story in
plain English first. Then translate each line into a `print` call.

**Worked solution.**

```lua
--[[
  A small story about a player who finds a chest in a cave,
  realises it is locked, and figures out how to open it.
]]

print("A lone player walked into the cave and saw a chest.")
print("The chest was locked, and the key was nowhere in sight.")
print("She remembered the riddle on the wall and spoke the password.")
```

**Common mistakes.**

- Forgetting the closing `]]` of the multi-line comment. If you do,
  everything in the file after the `--[[` is treated as part of the
  comment, including your `print` calls, and the program prints
  nothing.
- Putting `--[[` in the middle of a line of code. It works there too,
  but it can be confusing. Keep multi-line comments on their own lines
  for now.

## Done?

If every problem ran cleanly, you have done your first chapter. The
next three chapters round out the basics of working in the terminal:
**comments** for leaving notes, the **print toolkit** for showing
things exactly how you want, and **reading error messages** for when
something goes wrong.
