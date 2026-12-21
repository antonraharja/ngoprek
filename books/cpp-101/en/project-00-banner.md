# Part 1 mini-project: Banner

Build a program that prints a banner for a club, a team or a game. It
only uses what Part 1 covered: `std::cout`, strings, escape sequences
and comments.

The program is small, but it trains the two habits Part 1 is about:
working in small steps with a compile after each one, and checking the
output exactly, character by character, instead of trusting that it
looks about right.

## What to build

Something like this, with your own text:

    +------------------------------+
    |                              |
    |       K E I K O ' S          |
    |       \\ GAME CLUB //        |
    |                              |
    |  Members: 7                  |
    |  Next meeting: "Friday"      |
    |                              |
    +------------------------------+

Requirements:

- A border of `+`, `-` and `|`, with straight sides.
- At least one backslash and one double quote in the output.
- One number that the program calculates, not typed as text.
- A comment at the top that says who the banner is for.
- It compiles without errors or warnings.

## Files

In `projects/00-banner/`:

- `starter.cpp` is an outline to fill in.
- `finished.cpp` is the version shown above. Look at it after trying.

Compile and run your version:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o banner projects/00-banner/starter.cpp
./banner
```

## Plan before you code

Draw the banner first, on squared paper or in an empty text file in VS
Code, with one character per square. Decide:

- **The width.** Count every character of the top border, the corners
  included. The example is 32 characters wide: a `|`, 30 characters of
  space and text, and another `|`.
- **The lines.** Which lines have text, which are empty, and where the
  number goes.
- **Where the text sits.** Text starting at the same column on every
  line is easiest. Centred text looks better but needs more counting.

The drawing is your specification: when the program's output matches
it, the program is done. Writing it down first means you are not
designing and debugging at the same time.

## Build it in stages

Compile and run after every stage. If something is wrong, it is in the
lines you just added, which is a much smaller place to look than the
whole program.

### Stage 1: the top and bottom border

Replace the `TODO` line with two statements: the top border and the
bottom border. They are the same string, so write it once and copy the
line.

**Test:** run it and check that both lines have the width from your
drawing. In VS Code, the status bar at the bottom shows the cursor's
column (`Col`), which helps when counting a long line of `-`.

### Stage 2: the empty lines

Add the empty lines between the borders: a `|`, spaces, and a `|`.
Copy the top border line, then replace its characters, so the length
stays the same.

**Test:** the right-hand `|` of every line must be exactly under the
`+` of the border. If one sticks out or falls short, count the spaces in
that line again.

### Stage 3: the text

Replace some empty lines with text lines. For each one, start from a
copy of an empty line and overwrite spaces with letters, so the line
keeps its length. Each letter you add takes the place of one space.

To centre a word, subtract its length from the inside width and split
the remaining spaces between the two sides. With an inside width of 30
and a 10-letter word, that is 10 spaces on each side. When the number
left over is odd, one side gets one space more. Pick a side, for
example the right, and use it for every line.

Use plain characters, the ones on an English keyboard. A file is
stored as bytes, small units of data, and a plain character takes one.
A letter such as `é` or a line-drawing character such as `─` takes two
or three. Some versions of the `awk` check below count bytes, not
characters, so a line with such a character looks longer than it is.

**Test:** the same edge check as in stage 2, on every line.

### Stage 4: the backslash and the quote

Add the special characters. This is where most banners go crooked. In
the code, `\\` and `\"` are two characters each, but in the output they
are one. If you lined up the code, the output is now one space short for
every escape sequence. Always count the output, never the code.

**Test:** compile, run, and look at the right edge again. Check that
g++ gave no warning. A warning about an unknown escape sequence means a
single `\` somewhere, as in Chapter 3.

### Stage 5: the calculated number

Print the number with its own `<<`, outside the quotes, so the program
calculates it. Put the text before and after it as separate strings.

The number's width is part of the line's length. A result of 7 takes
one column, a result of 12 takes two. Count the digits of the result,
not of the calculation: `4 + 3` is five characters in the code and one
in the output.

**Test:** check the edge, and change one of the numbers in the
calculation to see that the output changes with it. Change it back
after.

### Stage 6: the comment

Add the comment at the top that says who the banner is for. Compile
once more. A comment cannot change the output, but a missing `*/` at
the end of a block comment would hide the code below it.

## Checking the width

Counting by eye works, but a command can count for you. Here it checks
the finished version. The compile command at the top of `finished.cpp`
also names the program `banner`, so it replaces your own `banner`:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o banner projects/00-banner/finished.cpp
./banner | awk '{ print length }'
```

Output:

    32
    32
    32
    32
    32
    32
    32
    32
    32

The `|` between the two commands sends the output of `./banner` to
`awk`, a small text-processing tool that comes with Linux, and
`{ print length }` tells it to print the length of each line. Every
line of the banner is 32 characters, so the sides are straight.

To check your own banner, compile `starter.cpp` again with the command
under "Files" and run the same `awk` line. If one number differs, that
line is the one to fix, and the difference says by how many characters.

## Design choices

- **One statement per line of output.** Each line of the code makes one
  line of the banner, so a crooked line in the output points to exactly
  one line in the code. A single long statement would also work, but
  then a mistake is harder to find.
- **A fixed width.** All the counting is against one number. Decide it
  first and do not change it halfway, or every line needs counting
  again.
- **Plain strings with escape sequences.** They are what this part
  taught, and they make you count escape sequences carefully. The first
  idea under "Ideas to extend it" builds the banner with a raw string
  instead, so you can compare the two ways.

## Hints

- Print the top border first and count its characters. Every other line
  must be the same length.
- `\\` and `\"` are two characters in the code and one in the output.
  Count the output.
- Work one line at a time: add a line, compile, look.
- If a line is one character off and you cannot see why, look for an
  escape sequence in it.

## Ideas to extend it

- Make a second banner with a raw string, `R"(...)"`, which may contain
  real line breaks. Which version is easier to read?
- Add a line with the number of days until the next meeting, calculated
  from two numbers, and keep the border straight.

Next is [Chapter 5, Variables and types](05-variables-and-types.html).
