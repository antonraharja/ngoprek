# 14. Working with text — Homework solutions

The `.lua` solution files are in `exercises/14/homework/solutions/`.

## Problem 1 — Initials

**Problem.** Print initials like `K.R.` from a first and last name.

**How to think about it.** The first letter of each name is
`string.sub(name, 1, 1)`. Glue them together with dots using `..`.

**Worked solution.**

```lua
local first = "Keiko"
local last = "Raharja"

print(string.sub(first, 1, 1) .. "." .. string.sub(last, 1, 1) .. ".")
```

Output:

    K.R.

**Common mistakes.**

- Using `string.sub(first, 1)` (no end), which returns the whole name
  from position 1, not just the first letter. You need `(first, 1, 1)`.

## Problem 2 — Contains

**Problem.** Print `yes` or `no` depending on whether a sentence
contains `lua`.

**How to think about it.** `string.find` returns `nil` when the word is
not present, and `nil` is falsy, so it drops straight into an `if`.

**Worked solution.**

```lua
local sentence = "i am learning lua this year"

if string.find(sentence, "lua") then
    print("yes")
else
    print("no")
end
```

**Common mistakes.**

- Comparing with `== true`. `find` returns a *number* when it matches,
  not `true`. Let the `if` test the value directly — any non-nil value
  is truthy.

## Problem 3 — Censor

**Problem.** Replace every space with a dash.

**Worked solution.**

```lua
local message = "meet me at noon"
print(string.gsub(message, " ", "-"))
```

Wait — that prints two things, because `gsub` also returns a count:

    meet-me-at-noon	4

To print only the string, store it first:

```lua
local message = "meet me at noon"
local dashed = string.gsub(message, " ", "-")
print(dashed)         -- meet-me-at-noon
```

**Common mistakes.**

- Being surprised by the trailing number. `gsub` returns the new string
  *and* how many replacements it made. Capture it in a variable when you
  only want the string.

## Challenge — Last word length

**Problem.** Print the last three characters with a negative index, and
the length with `#`.

**Worked solution.**

```lua
local word = "programming"

print(string.sub(word, -3))   -- ing
print(#word)                  -- 11
```

Because `-3` counts from the end, this prints the last three letters of
*any* word, short or long, without you ever counting positions.

**Common mistakes.**

- Writing `string.sub(word, #word - 2)`. That also works (it computes
  the start position by hand), but `-3` is shorter and says the intent
  directly: "three from the end".

## Done?

You can now slice, search, and replace inside text. The last chapter of
Part 3 — **Getting input** — lets the user type values in, which arrive
as strings you will often want to slice and check.
