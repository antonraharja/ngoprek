# 14. Working with text

Chapter 12 covered joining, measuring, changing case, repeating, and
formatting. This chapter looks *inside* a string: taking out one
character or a piece, checking whether some text is in it, and
replacing part of it.

## Positions in a string

Every character in a string has a number, its **index**. Counting
starts at 0: the index says how many characters come before this one.
The first character has none before it, so its index is 0. Python also
counts from the end with negative numbers, where -1 is the last
character.

The six characters of `"dragon"` and their indexes:

```text
  d    r    a    g    o    n
  0    1    2    3    4    5
 -6   -5   -4   -3   -2   -1
```

A string of 6 characters has indexes 0 to 5. There is no index 6.

## Indexing: one character

The string followed by an index in square brackets gives one
character:

```python
word = "dragon"
print(word[0])
print(word[-1])
```

Output:

```text
d
n
```

`word[0]` is the first character and `word[-1]` the last, whatever the
length of the word.

An index past the end stops the program with an `IndexError`:

```python
word = "dragon"
print(word[6])
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/14/02-index-error.py", line 9, in <module>
    print(word[6])
          ~~~~^^^
IndexError: string index out of range
```

"Out of range" means the index is not one of the positions the string
has. Check the diagram: the last index of `"dragon"` is 5.

::: try-this
Run `exercises/14/02-index-error.py`. Change the index until the
program prints the `o` without an error. Then find the negative index
that prints the same `o`.
:::

## Slicing: a piece of a string

A **slice** takes several characters at once. `word[start:stop]`
starts at index `start` and stops *before* index `stop`:

```python
word = "dragon"
print(word[0:3])
print(word[3:])
print(word[-3:])
```

Output:

```text
dra
gon
gon
```

Read each one against the diagram:

- `word[0:3]` takes indexes 0, 1 and 2: `dra`. Index 3 is where it
  stops, so `g` is not included. The length of the slice is
  `stop - start`.
- Leaving out `stop` means "to the end": `word[3:]` is `gon`.
- Leaving out `start` means "from the beginning": `word[:3]` is `dra`.
- Negative indexes work too: `word[-3:]` starts three from the end.

Like every string tool, indexing and slicing give a new string and
leave `word` alone.

::: try-this
Open `exercises/14/01-slice.py`. Add a line that prints `rag` from
`"dragon"` with one slice, and another that prints `drag`.
:::

## Searching with `in` and `.find()`

The `in` operator checks whether one string appears inside another. It
gives `True` or `False`:

```python
message = "A rusty Sword lies here"
print("Sword" in message)
print("sword" in message)
print("sword" in message.lower())
```

Output:

```text
True
False
True
```

`in` is **case-sensitive**: `"sword"` and `"Sword"` are different text,
so the second line is `False`. To search without caring about case,
search a lower-case copy, as the third line does: `message.lower()` is
`"a rusty sword lies here"`, and `"sword"` is in that.

When you need to know *where* the text is, use `.find()`. It gives the
index where the first match starts, or `-1` if there is no match:

```python
message = "A rusty Sword lies here"
print(message.find("rusty"))
print(message.find("shield"))
```

Output:

```text
2
-1
```

`rusty` starts at index 2 (`A` is 0, the space is 1). Use `in` to ask
"is it there?" and `.find()` to ask "where?".

## Replacing with `.replace()`

`.replace(old, new)` gives a new string with **every** `old` swapped
for `new`:

```python
message = "meet me at noon"
dashed = message.replace(" ", "-")
print(dashed)
print(message)
```

Output:

```text
meet-me-at-noon
meet me at noon
```

`message` is unchanged. Store the result in a variable to keep it.

## Other useful string methods

| Method | What it gives |
|--------|---------------|
| `s.strip()` | `s` without spaces at the start and end |
| `s.startswith(t)` | `True` if `s` starts with `t` |
| `s.endswith(t)` | `True` if `s` ends with `t` |
| `s.split()` | the words of `s`, as a list |

```python
padded = "  Keiko  "
print(f"[{padded}]")
print(f"[{padded.strip()}]")

command = "go north"
print(command.startswith("go"))
print(command.split())

filename = "hero.png"
print(filename.endswith(".png"))
```

Output:

```text
[  Keiko  ]
[Keiko]
True
['go', 'north']
True
```

The square brackets in the f-strings are plain text; they show where
the spaces are. `.strip()` matters most for typed input: a player who
types a space before their name gets it removed. Chapter 15 uses it.

`.split()` gives a **list**: one value that holds several values in
order, printed between square brackets. Chapter 22 covers lists; for
now, `.split()` is a way to see the words of a command.

::: try-this
Open `exercises/14/03-search.py` and run it. Change `message` so the
`"Sword" in message` line prints `False`, then add a line that checks
whether `filename` ends with `.wav`.
:::

## Homework

Homework starters are in `exercises/14/homework/`.

::: homework
### Problem 1 — Initials

Open `exercises/14/homework/01-initials.py`. Two variables hold a first
and a last name. Using indexing, print the initials with a dot after
each letter, like `K.R.` for "Keiko Raharja".

### Problem 2 — Starts with

Open `exercises/14/homework/02-contains.py`. A variable holds a
sentence. Print `True` if it starts with `the` in any mix of upper and
lower case (`The`, `THE`), and `False` if it does not.

### Problem 3 — Censor

Open `exercises/14/homework/03-censor.py`. A variable holds a message
with a rude word in it. Use `.replace()` to swap every `darn` for
`****`, store the result, then print it.

### Challenge — Last letters

Open `exercises/14/homework/04-last-letter.py`. A variable holds a
word. Print its last letter, its last three letters in upper case, the
word without its last letter, and its length, each on its own line.
Use negative indexes, so the program works for any word without
counting by hand. A negative number works as `stop` in a slice too.
:::

Stuck or finished? Open the
[homework solutions page](14-working-with-text-solutions.html).
