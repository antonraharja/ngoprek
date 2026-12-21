# Part 2 mini-project: ASCII Name Banner

Your first proper project, using only what you have seen so far:
`print` and comments. The goal: print an ASCII art banner that welcomes
a player by name.

**ASCII art** is a picture made only from the letters, digits and
symbols on a keyboard, such as `+`, `-` and `|`. (ASCII is the name of the
basic set of those characters.)

## What to build

A program that prints a rectangular banner like this:

```text
+----------------------------------+
|                                  |
|         WELCOME, PLAYER          |
|                                  |
|              KEIKO               |
|                                  |
|       Press ENTER to begin       |
|                                  |
+----------------------------------+
```

Requirements:

- One `print` call per line of output.
- Top and bottom borders use `+` at the corners and `-` along the edges.
- Side borders use `|`.
- Put **your own name** (or a friend's name) in the middle, centered.
- Add `#` comment lines at the top with two things: who the banner is
  for, and the date.

The `Press ENTER to begin` line is only text, like a title screen in a
game. The program does not wait for a key; it prints the banner and
ends. Chapter 15 shows how to make a program wait for the player.

## Files

Starter and finished versions are in `projects/01-name-banner/`:

- `starter.py`: the plan in comments. Open it and write the code.
- `finished.py`: a working version. Look at it after you try yours, not
  before.

Run your version with:

```bash
python projects/01-name-banner/starter.py
```

## Hints

- The width is up to you. A box 36 characters wide (34 dashes between the
  two `+`) fits on most terminals.
- Count characters carefully. A crooked side border means that row has a
  different length from the others.
- Use VS Code to count for you. Put the cursor right after the last `|`
  of a row. The bar at the bottom right of the window shows something
  like `Ln 12, Col 44`: `Ln` is the line number and `Col` the column, the
  position of the cursor in that line. Every row should end at the same
  column.
- To center a word, take the spaces left over and split them in two. Each
  row has 34 places between the `|` characters. `KEIKO` uses 5, which
  leaves 29: put 14 spaces before it and 15 after. When the number is
  odd, one side gets one more.
- Spaces between two `|` make an empty row. You need at least two.

## What you cannot use yet

- Ways to store a piece of text under a name and reuse it. Type every
  string out in full on its own `print` line.
- Loops. There is no way yet to repeat the dashes automatically.
- Functions of your own. Only the built-in `print` is allowed.

These arrive in Parts 3 to 5 and make this program shorter and easier to
change. For now, the long way is the right way.

## Done?

When the banner looks right and the top comment says who it is for, you
are done. Move on to
[Chapter 11 — Variables and types](11-variables-and-types.html).
