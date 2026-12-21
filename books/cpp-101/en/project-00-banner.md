# Part 1 mini-project: Banner

Build a program that prints a banner for a club, a team or a game. It
only uses what Part 1 covered: `std::cout`, strings, escape sequences
and comments.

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

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o banner projects/00-banner/starter.cpp
    $ ./banner

## Hints

- Print the top border first and count its characters. Every other line
  must be the same length.
- `\\` and `\"` are two characters in the code and one in the output.
  Count the output.
- Work one line at a time: add a line, compile, look.

## Ideas to extend it

- Make a second banner with a raw string, `R"(...)"`, which may contain
  real line breaks. Which version is easier to read?

Next is [Chapter 5, Variables and types](05-variables-and-types.html).
