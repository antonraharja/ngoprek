# 03. The three building blocks

The previous chapter showed you flowcharts with actions, questions,
and loops. This chapter zooms out and gives those three patterns
their proper names. Once you can see them, you will find them in
every program in the rest of the book.

Any step-by-step program can be built from these three patterns.
Programming languages add tools on top of them, such as functions
(Chapter 21), which give a group of steps a name. Those tools help
you organize the three patterns; they do not replace them.

## The three patterns

The names are:

1. **Sequence** — do this, then this, then this.
2. **Decision** — if something is true, do A; otherwise do B.
3. **Repetition** — do something over and over until a condition
   says stop.

That is the whole list. Reread it. The rest of the chapter shows
what each one looks like, with an everyday example.

## 1. Sequence

A sequence is a list of actions in order. The flowchart is a
straight line down the page; each box happens once.

```flowchart
N start oval 0 0 Start
N a action 1 0 Put bread in toaster
N b action 2 0 Push the lever down
N c action 3 0 Wait two minutes
N d action 4 0 Take the bread out
N done oval 5 0 Done
E start a
E a b
E b c
E c d
E d done
```

You used sequence in the brush-your-teeth flowchart in Chapter 2.
It is the simplest pattern and the easiest to write. It is also the
only pattern in this book's first code project, the Name Banner in
Part 2, an ASCII art banner. **ASCII** is the basic set of characters on a keyboard:
letters, digits, and symbols such as `+`, `-` and `|`. **ASCII art**
is a picture drawn with those characters. The banner is nothing but a
long sequence of `print` calls, one line of the picture each.

**You will write this in code in Chapter 7.** A sequence in Python is
just one line after another:

```python
print("Put bread in toaster")
print("Push the lever down")
print("Wait two minutes")
print("Take the bread out")
```

That is literally a sequence flowchart, written down.

## 2. Decision

A decision asks a yes/no question and runs different actions
depending on the answer. The flowchart uses a diamond with two
arrows leaving it.

```flowchart
N start oval 0 1 Start
N q decision 1 1 Is the door locked?
N key action 2 0 Find the key
N open action 2 2 Open it
N unlock action 3 0 Unlock it
N walk oval 4 1 Walk in
E start q
E q key label=yes
E q open label=no
E key unlock
E unlock walk
E open walk
```

A decision is what makes a program react. Without decisions, a
program runs the same way every time, no matter what happens. Add
one decision and it can take different paths on different days.

You used decisions in the what-to-watch and what-to-wear homework.
Real programs use them for every kind of "if". *If the player's
score is more than 100, give them a bonus. If the file does not
exist, create it. If the player reaches a coin, add 1 to the score.*

**You will write this in code in Chapter 16.** A decision in Python
looks like this:

```python
if door_is_locked:
    find_the_key()
    unlock_it()
else:
    open_it()
```

Names followed by `()`, like `find_the_key()`, are steps defined
somewhere else (functions, Chapter 21); read them as plain English.
Same shape: question on top, two paths, joined at the end.

## 3. Repetition

Repetition is doing the same kind of thing over and over until a
condition says stop. The flowchart uses an arrow pointing *back* to
a step you have already passed.

```flowchart
N start oval 0 1 Start
N setc action 1 1 Set counter to 0
N q decision 2 1 Is counter 10?
N done oval 2 2 Done
N push action 3 1 Do one push-up
N addc action 4 1 Add 1 to counter
E start setc
E setc q
E q done label=yes
E q push label=no
E push addc
E addc q route=back
```

Every loop has the same parts:

- a **starting condition** (counter is 0),
- a **question** (is counter 10?),
- the **work done each round** (do a push-up),
- something that **moves toward the stop** (add 1 to counter).

If a loop is missing the *moves toward the stop* part, it never
ends. That is a bug called an **infinite loop**, and it is the most
common bug in early programs. If your program seems frozen, you
probably wrote one. Once you run programs on the computer, you can
stop a stuck one with **Ctrl + C**; Chapter 15 shows how.

You used repetition in the push-up challenge in Chapter 2. Real
programs use loops to *go through every item in a list, draw every
frame of an animation, ask the user again until they type a valid
answer*.

**You will write this in code in Chapter 18.** A loop in Python looks
like this:

```python
for i in range(1, 11):
    print("Push-up " + str(i))
```

`range(1, 11)` counts from 1 to 10; Chapter 4 explains why the
second number is 11. Ten lines of output from two lines of code.
Loops are how
programs do work too big to write out by hand.

## Mixing the three

A real program is the three patterns nested inside each other:
sequences holding decisions, decisions holding loops, loops holding
other loops. The Number Guessing Game from Part 4 has all three:

- The whole program is a **sequence**: pick a number, then play,
  then say how many guesses it took.
- The *play* part is a **loop**: ask for guesses until one is
  correct.
- Each round of the loop has a **decision**: was the guess too
  high, too low, or correct?

Once you can spot the three patterns, you can read any program by
asking, at each line, *which one is this?*. Most lines are sequence.
A line with `if` is the top of a decision. A line with `while` or
`for` is the top of a loop (`while` is Python's other loop word,
Chapter 18). That is most of programming.

::: try-this
On paper, sketch a one-page flowchart for *play one round of rock,
paper, scissors against the computer*. Try to use at least one of
each pattern: a sequence of steps to set the game up, a decision to
compare the two choices, and (optionally) a loop if you want to play
more than one round.
:::

## Homework

Still paper — you install Python in Part 2.

::: homework
### Problem 1 — Spot the pattern

For each scenario, write down **which of the three patterns** is
the main one. (Some use more than one — name the most important.)

1. Counting the marbles in a jar.
2. Deciding whether you can afford a new game.
3. Following a recipe with no choices in it.
4. Asking the user to enter a number until they type a valid one.
5. Printing each name on a class list.

### Problem 2 — Sequence only

Draw a flowchart for *make a bowl of cereal* using **only** sequence
(no diamonds, no loops). Five to seven boxes.

### Problem 3 — Sequence and decision

Draw a flowchart for *go to bed* with exactly one decision. The
question is *is it a school night?*. If yes, add an extra step
(*set the alarm*). If no, skip it. Both paths end at *turn out the
light*.

### Challenge — All three patterns

Draw a flowchart for *feed the pets*. The program must contain all
three patterns:

- **Sequence:** fill the food bowl, then fill the water bowl, then
  call the pet.
- **Loop:** keep calling until the pet shows up *or* until you have
  called five times (give up after five).
- **Decision:** if the pet did show up, give it a treat. If not,
  put the food away.

Label each pattern on your flowchart so a reader can see where it
starts.
:::

Stuck or finished? Open the
[homework solutions page](03-three-building-blocks-solutions.html).
