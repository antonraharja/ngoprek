# Part 2 mini-project: ASCII Name Banner

Your first proper project, using only what you have seen so far: `puts`,
`printf` and comments. The goal: print an ASCII art banner that welcomes
a player by name.

## What to build

A program that prints a rectangular banner like this:

    +----------------------------------+
    |                                  |
    |          WELCOME, PLAYER         |
    |                                  |
    |             KEIKO                |
    |                                  |
    |      Press ENTER to begin        |
    |                                  |
    +----------------------------------+

Requirements:

- One `puts` or `printf` call per line of output.
- Top and bottom borders use `+` at the corners, `-` along the edges.
- Side borders use `|`.
- Put **your own name** in the middle, centred by eye. Exact centring is
  not required.
- Add a block of `//` comment lines at the top with two things: who it
  is for, and the date.
- It compiles with no errors and no warnings.

## Files

Starter and finished versions live in `projects/01-name-banner/`:

- `starter.c`: a skeleton with TODO comments. Open it and finish it. It
  compiles and runs as it is and prints one placeholder line, which you
  replace.
- `finished.c`: a working version. Look after you try yours, not before.

In the VS Code terminal, in your `c-work` folder, compile and run your
version with:

    gcc -std=c17 -Wall -Wextra -pedantic -o banner projects/01-name-banner/starter.c
    .\banner.exe

## Hints

- The width is up to you. A 36-character box (34 dashes between the two
  `+`) reads well on most terminals.
- Count characters carefully. Off-by-one errors are common and visible.
  A crooked side border means your text and border are different
  lengths.
- Spaces between two `|` make a blank row. You need at least two.
- `puts` is the simplest choice for lines that never change, and it adds
  the new line for you.
- For the name row, a field width from Chapter 09 saves counting. In
  `printf("|             %-21s|\n", "KEIKO")`, the name is padded to 21
  characters, so the right border stays in place whatever the length of
  the name, up to 21 characters. 1 + 13 + 21 + 1 = 36, the full width.

## What you cannot use yet

- Variables. Type every string out fully in its own call.
- Loops. There is no `for` to repeat the dashes.
- Functions of your own. Only `main`, `puts` and `printf` are needed.

These arrive in Part 3, Part 4 and Part 5 and will make this program
shorter and easier to change. For now, the long way is the right way.

## Done?

When the banner looks right, it compiles without warnings, and the top
comment says who it is for, you are done. Move on to
[Chapter 11 — Variables and types](11-variables-and-types.html).
