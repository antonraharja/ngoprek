# 01. What a program is

A **program** is a list of instructions that a computer follows exactly.
The computer does not guess what you meant. If a step is missing or in
the wrong place, it still does precisely what the list says.

This chapter needs no computer. It covers the ideas that every later
chapter builds on.

## Input, work, output

Most programs have the same outline:

1. Take some **input**: keys typed, a file, a sensor, a click.
2. Do some **work** with it.
3. Produce some **output**: text, a picture, a sound, a saved file.

| Program | Input | Work | Output |
|---|---|---|---|
| Calculator | two numbers and `+` | add them | the sum |
| Spell checker | a text | compare each word with a dictionary | the words not found |
| Game | keys pressed | move the player, check collisions | the next picture |

When you plan a program, start by writing down these three things.

## Three building blocks

The work in the middle is built from three patterns:

- **Sequence**: do this, then that.
- **Decision**: if something is true do one thing, otherwise do another.
- **Repetition**: do something again while a condition holds.

A flowchart shows all three. This one is a number-guessing game. Ovals
are the start and end, boxes are actions, and diamonds are questions:

```flowchart
N start oval 0 1 Start
N pick action 1 1 Pick a secret number
N ask action 2 1 Ask for a guess
N same decision 3 1 Is the guess|correct?
N hint action 4 1 Say "too high"|or "too low"
N win action 3 2 Say|"correct"
N done oval 4 2 End
E start pick
E pick ask
E ask same
E same win label=yes
E same hint label=no
E hint ask route=back
E win done
```

The steps from top to bottom are a sequence. The diamond is a decision.
The arrow going back up is a repetition, usually called a **loop**.

The same plan can be written as **pseudocode**, which is plain language
laid out like code:

    pick a secret number
    repeat:
        ask for a guess
        if the guess equals the secret:
            say "correct" and stop
        otherwise:
            say "too high" or "too low"

You will write this game in C++ at the end of Part 3.

::: try-this
Change the pseudocode so the player gets only five guesses. Which lines
do you add, and where do they go?
:::

## Tracing

**Tracing** means running a program by hand. You keep a table of the
values and update it one step at a time. Take this pseudocode:

    total = 0
    number = 1
    while number is at most 3:
        add number to total
        add 1 to number
    show total

| Step | `number` | `total` | Is `number` at most 3? |
|---|---|---|---|
| start | 1 | 0 | yes |
| after round 1 | 2 | 1 | yes |
| after round 2 | 3 | 3 | yes |
| after round 3 | 4 | 6 | no, stop |

It shows 6. Tracing is slow, but it finds mistakes that staring at the
code does not. When a program gives a wrong answer, trace it.

## From source code to a running program

A processor only understands machine code, which is numbers. People write
**source code**, which is text. Something has to translate.

In C++ that is done by the **compiler**:

```flowchart
N src action 0 1 You write hello.cpp
N comp action 1 1 The compiler reads it
N ok decision 2 1 Is the|code valid?
N err action 3 1 Error messages,|you fix the file
N exe action 2 2 Program|hello
N run action 3 2 You run it
E src comp
E comp ok
E ok exe label=yes
E ok err label=no
E err comp route=back
E exe run
```

Two consequences matter from the first day:

- **You compile, then you run.** After changing the source file, you must
  compile again. Otherwise you run the old program.
- **The compiler checks your work first.** Many mistakes are reported
  before the program ever runs. An error message is the compiler telling
  you where to look.

Some languages, such as Python, skip the separate compile step and
translate while running. Compiling first is one reason C++ programs run
fast.

## What "C++20" means

C++ is defined by a document called the **standard**. A new version
comes out every three years, and the number is the year: C++11, C++14,
C++17, C++20, C++23. Newer versions add features and keep almost all the
old ones. This book uses C++20.

Code you find online may be written for a much older version. It usually
still compiles, but it is often longer and easier to get wrong.

## Homework

This homework is done on paper.

::: homework
### Problem 1 — Input, work, output

Write the input, work and output for: a vending machine, a music player,
and a login page.

### Problem 2 — Trace it

Trace this pseudocode with a table. What does it show?

    a = 10
    b = 0
    while a is greater than 4:
        subtract 2 from a
        add a to b
    show b

### Problem 3 — A ticket machine

Cinema tickets cost 40000. Children under 12 pay half. On Mondays
everyone pays 5000 less than their usual price. Write pseudocode that
asks for an age and a day and shows the price.

### Challenge — Find the largest

You are handed a pile of numbered cards and may look at one card at a
time. Write pseudocode that finds the largest number. Trace it with
4, 9, 2, then with -5, -3.
:::

Stuck or finished? Open the
[homework solutions page](01-what-a-program-is-solutions.html).
