# Part 3 mini-project: Character Sheet

This project uses Part 3: variables, f-strings and format specs,
arithmetic, and keyboard input.

The program asks the player a few questions about their game
character, then prints a character sheet with every answer plus one
value the program works out itself.

## What to build

A program that, when run:

1. Asks for five pieces of information about a character:
    - **Name** (text)
    - **Class** (text, for example Warrior, Mage, Rogue)
    - **Level** (whole number)
    - **HP** (whole number, hit points)
    - **MP** (whole number, magic points)
2. Works out a value called **Power** with this formula:

    ```python
    power = hp + mp * 2 + level * 10
    ```

3. Prints a character sheet in a box.

A finished run looks like this.

Input:

```text
Keiko
Mage
7
95
60
```

Output:

```text
Name:  Keiko
Class: Mage
Level: 7
HP:    95
MP:    60
+--------------------------------------+
| CHARACTER SHEET                      |
+--------------------------------------+
| Name : Keiko                         |
| Class: Mage                          |
| Level: 7                             |
| HP   : 95                            |
| MP   : 60                            |
| Power: 285                           |
+--------------------------------------+
```

The box does not have to match exactly. What matters is that every
value appears with a label and the Power line shows the worked-out
value. A box without the right-hand `|` is fine for a first version.

## Files

The starter and finished versions are in
`projects/02-character-sheet/`:

- `starter.py`: the steps as comments, with the first question done.
  Finish it so the sheet prints at the end.
- `finished.py`: a working version. Look at it after trying yours.

Run with:

```bash
python projects/02-character-sheet/starter.py
```

## Hints

- Each question is `input("Label: ")`. Wrap a value you will
  calculate with in `int()`, for example `hp = int(input("HP:    "))`.
  Add `.strip()` to the text answers (Chapter 15).
- The prompts in the example have extra spaces (`"HP:    "`) so that
  every answer starts in the same column. The extra spaces are only
  for looks.
- The order of operations (Chapter 13) does the multiplications in
  the Power formula first. For HP 95, MP 60 and level 7 that is
  `95 + 120 + 70`, which is `285`. Check your program against that.
- `class` is a keyword (Chapter 11), so it cannot be a variable name.
  Use `char_class`.
- The borders are `"+" + "-" * 38 + "+"`: 40 characters.
- For the right-hand `|`, pad each value to a fixed width with a
  format spec (Chapter 12). `"| Name : "` is 9 characters and `" |"`
  is 2, so the value gets 40 - 9 - 2 = 29: `f"| Name : {name:29} |"`.
  Numbers go to the right by default; `{hp:<29}` puts them on the
  left like the text. The title row has no label: it is `"| "` plus 36
  plus `" |"`, so the title gets `{title:36}`.

## Extras

When the sheet works, try one or more of these:

- Add a **Luck** line with a random number from 1 to 6 (add
  `import random` at the top; Chapter 13).
- Add an **Initial** line with the first letter of the name in capital
  letters (Chapters 12 and 14).
- Print the class in capital letters with `.upper()`.

## What you cannot use yet

- `if`. Every line of the sheet is printed every time.
- Loops. Write every question out on its own line.
- Your own functions. Built-in ones (`input`, `print`, `int`, `str`,
  `len`) and string methods are fair game.

## Done?

If the sheet shows every value with a label and the Power line is
correct, you are done. Move on to
[Chapter 16 — if / elif / else](16-if-elif-else.html).
