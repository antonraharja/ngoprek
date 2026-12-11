# Part 3 mini-project: Character Sheet

This project uses all of Part 3: variables, numbers, strings, building
text, and keyboard input.

The program asks a few questions about a game character, then prints a
character sheet with every answer and two values it works out itself.

## What to build

A program that, when run:

1. Asks for five pieces of information about a character, each on its
   own line:
    - **Name** (text, may contain spaces)
    - **Class** (text, such as `Warrior`, `Mage`, `Rogue`)
    - **Level** (whole number)
    - **HP** (whole number, hit points)
    - **MP** (whole number, magic points)
2. Computes two values:
    - **Power**, a whole number: `hp + mp * 2 + level * 10`
    - **HP per level**, a decimal: `hp` divided by `level`, printed with
      one digit after the point
3. Builds a title of the form `<name> the <class>` with `snprintf`.
4. Prints the sheet. With the answers `Keiko Tanaka`, `Mage`, `7`, `95`
   and `60`, a complete run looks like this:

        Name:  Keiko Tanaka
        Class: Mage
        Level: 7
        HP:    95
        MP:    60

        +------------------------------------+
        | CHARACTER SHEET                    |
        +------------------------------------+
        | Keiko Tanaka the Mage              |
        +------------------------------------+
        | Name    : Keiko Tanaka             |
        | Class   : Mage                     |
        | Level   : 7                        |
        | HP      : 95                       |
        | MP      : 60                       |
        +------------------------------------+
        | Power   : 285                      |
        | HP/level: 13.6                     |
        +------------------------------------+

The box does not have to match this one exactly. What matters is that
every answer appears with a label, Power and HP per level are computed
by the program, and the right border stays in place for answers of
ordinary length.

## Files

The starter and finished versions are in `projects/02-character-sheet/`:

- `starter.c`: the name question done for you, and the rest laid out
  with TODO comments. It compiles and runs as it is: it asks for a name
  and prints one placeholder line, which you replace.
- `finished.c`: a working version. Look at it after trying yours.

In the VS Code terminal, in your `c-work` folder, compile and run your
version with:

    gcc -std=c17 -Wall -Wextra -pedantic -o sheet projects/02-character-sheet/starter.c
    .\sheet.exe

## Hints

- Read every answer with `fgets`, as in Chapter 15. Text answers get the
  `strcspn` line to remove the newline. Number answers go through `atoi`.
  One `char line[50]` can serve all three numbers.
- Give the name and the class their own arrays. Both are printed at the
  end, so they cannot share one.
- `hp / level` divides two `int` values and drops the decimals
  (Chapter 12). Cast one side first: `(double) hp / level`.
- For the title, `snprintf` (Chapter 14) with the format `"%s the %s"`
  fills a `char` array. Make the array large enough for the longest name,
  the five characters of `" the "`, the longest class and the `'\0'`:
  with two arrays of 50, that is 49 + 5 + 49 + 1 = 104. A smaller array
  makes `snprintf` cut the title, and GCC warns that the output may be
  truncated.
- Field widths from Chapter 09 keep the right border in place. In
  `printf("| Name    : %-25s|\n", name)`, the name is padded to 25
  characters. `%-25d` does the same for a number, and `%-25.1f` for a
  decimal with one digit. 2 + 10 + 25 + 1 = 38, the width of the border
  `+` plus 36 dashes plus `+`.
- A field width is a minimum. A name longer than 25 characters is
  printed whole and pushes the right border out of line. That is fine.
- `puts("")` prints an empty line between the questions and the sheet.

## What you cannot use yet

- `if` to check the input. If the user types `abc` for HP, `atoi` gives
  `0` and the program carries on. If the level is `0`, HP per level is a
  division by zero, and prints as `inf`. Both are fine for now.
- Loops. Write every question and every line of the sheet out in full.
- Functions of your own. Only `main` and the library functions from
  chapters 09 to 15 are needed.

## Done?

If the sheet shows every answer with a label, Power and HP per level are
correct, and the program compiles without warnings, you are done. Move
on to [Chapter 16 — if, else and switch](16-if-else-switch.html), where
your programs start making decisions.
