# 01. What a program is

A **program** is a list of instructions that a computer follows exactly.
The computer does not guess what you meant. If a step is missing or in
the wrong place, it still does precisely what the list says.

This chapter needs no computer. It covers the ideas that every later
chapter builds on: what a program does, the three patterns that all
programs are made of, how to run a program by hand, and how your text
becomes something the computer can run.

## Instructions are exact

Ask a friend to "make a cup of tea" and you get tea. Your friend fills
in everything you did not say: take a clean cup, boil the water first,
do not pour the water on the table. A computer fills in nothing.

Here are instructions for tea written the way a computer needs them:

    put a tea bag in the cup
    pour the water into the cup
    boil the water
    wait three minutes

A person reading this would notice that the water is poured before it
is boiled, and would swap the two lines without thinking. A computer
pours cold water, then boils whatever is left in the kettle, and the
result is cold tea. It did exactly what the list said. The mistake is in
the list.

Two more facts about computers shape the way programs are written:

- **Each step is very small.** A processor can add two numbers, compare
  two numbers, copy a number from one place to another, and jump to a
  different instruction. Everything else, from showing a picture to
  playing a video, is built from millions of these small steps.
- **The steps are very fast.** A modern processor does billions of them
  every second. That is why a program can do so much work even though
  each step is tiny.

Programming is mostly the work of breaking a task into steps small and
exact enough for the computer. A programming language such as C++ lets
you write those steps in a form that is easier for people than the
processor's own instructions, but still exact.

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

Writing them down first tells you what the program must be given and
what it must produce before you think about how. It also catches plans
that cannot work. A program that is asked to show a student's average
mark needs the marks as input. If you notice that nobody gives it the
marks, the plan is missing a step, and it is much cheaper to see that on
paper than after an hour of writing code.

Some programs repeat the outline many times. A game takes the keys
pressed, works out the new position of everything, and draws the next
picture, about sixty times every second, until you quit. Each round is
input, work, output.

Some inputs and outputs are not typed or seen by a person. A program can
read a file another program wrote, or save a file that another program
reads later. The first programs in this book print text in a
**terminal**, a window where you type commands (Chapter 2 sets one up),
and from Part 2 on they also read what you type.

::: try-this
Pick an app on your phone. Write down its input, work and output. Then
pick one button in that app and do the same for just that button.
:::

## Three building blocks

The work in the middle is built from three patterns:

- **Sequence**: do this, then that.
- **Decision**: if something is true do one thing, otherwise do another.
- **Repetition**: do something again while a condition holds.

Every program you will write in this book, and every program on your
computer, is made of these three patterns placed inside each other. A
decision can contain a sequence. A repetition can contain a decision.
There is no fourth pattern to learn.

### Sequence

A sequence is a list of steps done in order, each one once. The tea
instructions above are a sequence, and they showed why the order
matters: the same four steps in a different order give a different
result.

### Decision

A decision asks a question that has the answer yes or no, and picks
what to do next from the answer. A flowchart shows it as a diamond.
In a flowchart, ovals are the start and the end, boxes are actions, and
diamonds are questions:

```flowchart
N start oval 0 1 Start
N rain decision 1 1 Is it|raining?
N umb action 2 2 Take an|umbrella
N walk action 3 1 Walk to school
N done oval 4 1 End
E start rain
E rain walk label=no
E rain umb label=yes
E umb walk route=down
E walk done
```

Both paths end at "Walk to school". A decision does not have to lead to
two different endings. Often one path only adds a step, and then both
paths join again.

The question must have a clear answer at the moment it is asked. "Is it
raining?" is clear. "Will it rain later?" is not, because nothing in the
program can know that. When you write a decision, ask yourself which
facts the program has that answer the question.

### Repetition

A repetition does some steps again, and asks a question each time to
decide whether to go on. The question is important. If the answer never
changes, the steps repeat forever, and the program never finishes.

### All three together

This flowchart is a number-guessing game:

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

Each time the player guesses wrong, the game goes around the loop once
more. Each time around, something changes: the player has a hint, so
the next guess is better. The only way out of the loop is through the
"yes" side of the diamond.

The same plan can be written as **pseudocode**, which is plain language
laid out like code:

    pick a secret number
    repeat:
        ask for a guess
        if the guess equals the secret:
            say "correct" and stop
        otherwise:
            say "too high" or "too low"

The indentation, the space at the start of a line, shows what belongs
to what. Everything indented under `repeat:` is repeated. The line
under `otherwise:` only happens when the guess is wrong. Pseudocode has no
fixed rules, but keeping this layout makes it easy to turn into C++
later, because C++ code is laid out the same way.

Flowcharts are good for seeing the shape of a plan. Pseudocode is
quicker to write and closer to real code. This book uses both.

You will write this game in C++ at the end of Part 3.

## Values with names

A program has to remember things while it works: the secret number, the
latest guess, a running total. In pseudocode you give each value a
**name** and write `name = value` to store it:

    total = 0
    add 5 to total
    total = 2

After the first line `total` holds 0, after the second it holds 5, and
after the third it holds 2. A name holds one value at a time. Storing a
new value replaces the old one, and the old one is gone.

Read `=` as "store", not as "equals". `total = 2` is an order: put 2 in
`total`. It does not claim that `total` and 2 were equal before.

Names are what make tracing possible, as the next section shows. In C++
these named values are called **variables**, and Chapter 5 shows how to
create them.

::: try-this
Go back to the pseudocode of the guessing game and change it so the
player gets only five guesses. Use a named value to count the guesses.
Which lines do you add, and where do they go?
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

Some rules make a trace reliable:

- **One column per name**, plus one for the question the loop asks.
- **A start row, then one row each time around the loop.** The start
  row holds the values before the loop begins. For each round, write
  the values as they are at the end of that round, then answer the
  question with those values.
- **Do exactly what the line says**, in the order written, even when
  you think you know what it was supposed to mean. The computer does
  not know what it was supposed to mean either.

### A trace that finds a mistake

The plan above was meant to add 1 + 2 + 3. Suppose it had been written
with a different question:

    total = 0
    number = 1
    while number is less than 3:
        add number to total
        add 1 to number
    show total

| Step | `number` | `total` | Is `number` less than 3? |
|---|---|---|---|
| start | 1 | 0 | yes |
| after round 1 | 2 | 1 | yes |
| after round 2 | 3 | 3 | no, stop |

It shows 3, not 6. The loop stopped one round early, because 3 is not
less than 3. Reading the line "while number is less than 3" it is easy
to believe the plan is right. The table shows the exact row where it
stops too soon.

This is the most common mistake in loops, and it has a name: an
**off-by-one error**. The loop runs one time too many or one time too
few. "At most" and "less than", or "at least" and "greater than", differ
by exactly one round. When a loop's result is a little wrong, check its
question first.

::: try-this
Trace the first version again with "while number is at most 5". What
does it show? Before you trace, predict the answer. Was your prediction
right?
:::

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

The compiler reads the whole source file and checks that it follows the
rules of C++. If it does, the compiler writes a new file, the
**program** (also called an **executable**), which contains machine code
for your processor. If it does not, the compiler writes no program.
Instead it prints error messages that say where the rules were broken.

The program is a separate file from the source code. Once it exists,
you can run it as many times as you like without the compiler and
without the source file. This is how programs are usually shared: you
download the program, not its source.

Two consequences matter from the first day:

- **You compile, then you run.** After changing the source file, you must
  compile again. Otherwise you run the old program.
- **The compiler checks your work first.** Many mistakes are reported
  before the program ever runs. An error message is the compiler telling
  you where to look.

The compiler checks the rules of the language, not your intentions. If
the source says to add where you meant to multiply, the program follows
the source, and the answer is wrong. A mistake like this is called a
**bug**. It is found by running the program, comparing its output with
what you expected, and tracing. Chapter 4 shows both kinds of mistake.

The machine code depends on the processor and the operating system. A
program compiled on a Linux PC does not run as a Windows program
(outside WSL, which Chapter 2 sets up) or on a phone. The same source
code can be compiled again on each of them, which is one reason to keep
the source.

### Compiled and interpreted languages

Some languages, such as Python, skip the separate compile step. A
program called an **interpreter** reads your source code and carries it
out while it runs. There is no program file to share; you share the
source, and the other person needs the interpreter too.

| | Compiled (C++) | Interpreted (Python) |
|---|---|---|
| Before running | compile the source into a program | nothing |
| Rule mistakes found | when compiling, before running | some when it starts, the rest when the program reaches that line |
| What you share | the program file | the source file |
| Speed | fast, the work of translating is already done | usually slower |

Compiling first is one reason C++ programs run fast. It is also why C++
is used where speed matters: games, browsers, databases, and the
programs that control machines.

## What "C++20" means

C++ is defined by a document called the **standard**. Since C++11 a new
version comes out every three years, and the number is the year: C++11,
C++14, C++17, C++20, C++23, and the newest, C++26. Newer versions add features and keep almost
all the old ones. This book uses C++20.

The language is older than its standards. Bjarne Stroustrup started it
in 1979 as an extension of an older language, C, and the name C++ dates
from 1983. The first standard was C++98. C++11 changed the language so
much that people talk about "modern C++" for code written in that style
or later.

A compiler follows one version of the standard at a time. That is why
every compile command in this book contains `-std=c++20`: it tells the
compiler to follow C++20 and to accept its features.

Code you find online may be written for a much older version. It usually
still compiles, but it is often longer and easier to get wrong. When a
book or a website shows a very different way to do something this book
also does, check its date.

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
