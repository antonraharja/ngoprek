# Part 1 mini-project: ASCII Name Banner

This is the first proper project. It uses only the two things you have
seen so far: `print` and comments. The goal is to print an ASCII art
banner that welcomes a specific player by name.

## What to build

A program that, when run, prints a rectangular banner like this:

    +----------------------------------+
    |                                  |
    |          WELCOME, PLAYER         |
    |                                  |
    |             ANTON                |
    |                                  |
    |      Press ENTER to begin        |
    |                                  |
    +----------------------------------+

Requirements:

- Use one `print` call per line of output.
- The top and bottom borders use `+` at the corners and `-` along the
  edges.
- The side borders use `|`.
- Put **your own name** (or one of your kids' names) in the middle,
  centred by eye. Pixel-perfect centring is not required.
- Add a `--[[ ]]` multi-line comment at the top of the file with two
  pieces of information: who the banner is for, and the date you wrote
  the file.

## Files

The starter and finished versions live in
`projects/01-name-banner/`:

- `starter.lua` — a skeleton with TODO comments. Open this and finish
  it.
- `finished.lua` — a working version. Look at it after you have tried
  yours, not before.

Run your version with:

    lua projects/01-name-banner/starter.lua

## Hints

- The exact width of the banner is up to you. A 36-character wide box
  (34 dashes between the two `+`) reads well on most terminals.
- Count characters carefully. Off-by-one errors here are common and
  visible. If a side border looks crooked, your inside text and your
  border have different lengths.
- A line of all spaces between two `|` characters makes a blank row.
  You will need at least two of those.

## What you cannot use yet

- Variables. Every string is typed out fully on its own `print` line.
- Loops. There is no `for` to repeat the dashes.
- Functions of your own. Only the built-in `print` is allowed.

These all arrive in Part 2 and Part 3 and will make this exact program
shorter and easier to change. For now, the long way is the right way.

## Done?

When the banner looks right and the multi-line comment at the top
explains who it is for, you have finished the project. Move on to
[Chapter 02 — Variables and types](02-variables-and-types.html).
