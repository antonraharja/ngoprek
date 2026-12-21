# 14. Working with text — Homework solutions

The `.py` solution files are in `exercises/14/homework/solutions/`.

## Problem 1 — Initials

**Problem.** Print initials like `K.R.` from a first and a last name.

**How to think about it.** An initial is the first character of a
name, and the first character is at index 0: `first[0]` and
`last[0]`. The output is letter, dot, letter, dot, so an f-string with
two slots and two dots builds it in one line.

**Worked solution.**

```python
first = "Keiko"
last = "Raharja"

print(f"{first[0]}.{last[0]}.")
```

Output:

```text
K.R.
```

**Common mistakes.**

- Using `first[1]`. Index 1 is the *second* character, `e`. The first
  character has index 0.
- Writing `first[0:1]`. That slice works too, but `first[0]` says
  "one character" more directly.

## Problem 2 — Contains

**Problem.** Print `True` or `False` for whether a sentence holds
`python`, whatever its case.

**How to think about it.** `in` gives `True` or `False`, so its answer
can go straight into `print`. But `in` is case-sensitive, and the
sentence says `Python`. Make the case the same on both sides: search a
lower-case copy of the sentence for the lower-case word.

**Worked solution.**

```python
sentence = "I am learning Python this year"

print("python" in sentence.lower())
```

Output:

```text
True
```

**Common mistakes.**

- Writing `"python" in sentence`. It prints `False`, because `Python`
  with a capital P is different text.
- Writing `"Python" in sentence.lower()`. The copy is all lower case,
  so a word with a capital letter is never found.
- Printing `sentence.find("python")`. That prints a position (`-1`
  here, because of the capital P), not `True` or `False`.

## Problem 3 — Censor

**Problem.** Replace every `darn` with `****`.

**How to think about it.** `.replace(old, new)` swaps every match, so
one call handles both `darn`s. It gives a new string, so store it under
a new name and print that.

**Worked solution.**

```python
message = "this darn door is darn stuck"

censored = message.replace("darn", "****")
print(censored)
```

Output:

```text
this **** door is **** stuck
```

**Common mistakes.**

- Calling `message.replace("darn", "****")` on its own line and then
  printing `message`. The original is unchanged, so the rude word is
  still there. Use the result.
- Swapping the two arguments: `.replace("****", "darn")` looks for
  `****`, finds none, and changes nothing.

## Challenge — Last letters

**Problem.** Print the last letter, the last three letters in upper
case, the word without its last letter, and the length.

**How to think about it.** Negative indexes count from the end, so
they work for a word of any length. The last letter is index `-1`.
The last three letters are the slice from `-3` to the end, `[-3:]`;
`.upper()` goes after the slice. "Without the last letter" is the
slice from the beginning that stops *before* index `-1`: `[:-1]`. The
length is `len(word)`.

**Worked solution.**

```python
word = "programming"

print(word[-1])
print(word[-3:].upper())
print(word[:-1])
print(len(word))
```

Output:

```text
g
ING
programmin
11
```

Change `word` to `"dragon"` and every line still fits: `n`, `GON`,
`drago`, `6`.

**Common mistakes.**

- Writing `word[-3]` instead of `word[-3:]`. Without the colon it is
  one character, `i`, not a slice.
- Writing `word[:10]` for "without the last letter". It works for
  `"programming"` only; `[:-1]` works for every word.

## Done?

You can now take strings apart, search them, and change them. Part 3's
last chapter, **Getting input**, reads what the player types, which
arrives as a string to clean up and check.
