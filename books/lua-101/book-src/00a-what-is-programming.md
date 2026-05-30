# 0A. What is programming?

This is the first chapter of the book and it has no code in it. Before
you write anything for a computer to run, it helps to understand what
you are actually doing when you write a program. The next few chapters
build that understanding using only words, paper, and a pencil.

## A program is a list of steps

A **program** is a list of steps for a computer to follow. The
computer reads the steps in order, top to bottom, and does each one.

You already know how to write a list of steps. A recipe is a list of
steps for a person:

    1. Put two slices of bread in the toaster.
    2. Push the lever down.
    3. Wait two minutes.
    4. Take the bread out.
    5. Spread butter on the toast.

A program is the same idea, but the instructions are for a computer,
not a person.

## The computer is exactly literal

There is one giant difference between writing instructions for a
person and writing instructions for a computer. A person fills in
the gaps. If a recipe says *put the bread in the toaster*, you know
which way up to put it, how far in to push it, and that you are not
supposed to put the wrapper in too.

A computer does not fill in any gaps. It does **exactly** what you
say, no more, no less. If you forget to say *take the wrapper off
first*, the computer will toast the wrapper.

This sounds annoying, and at first it is. It is also the reason
computers can do things no person can do. They never get tired,
never get bored, never skim, never assume. They do the steps you
wrote, the same way, every time.

Most of the time when something goes wrong in a program, it is
because the human writing it forgot a step or wrote a step in a way
the computer took the wrong way. This is called a **bug**. Bugs are
not a sign you are bad at programming. Every programmer, every day,
spends part of their time fixing bugs. It is part of the job, not a
failure.

::: try-this
Look around the room you are in right now. Pick one device — a
phone, a microwave, a game console, anything. Try to name three
small steps it does that a person would never bother writing down
because they would feel "obvious". (Example for a microwave: open
the door, place the food inside, *check that no metal is on the
food*, close the door, press start.)
:::

## What does code look like?

Code is just text in a file. Here is a tiny program written in Lua,
the language you will learn in this book:

    local name = "Anton"
    print("Hello, " .. name)

You are not expected to understand any of that yet. By the end of
Chapter 2 you will be able to read every word. The point of showing
it now is that *code is not a wall of symbols*. It is plain text,
written in short lines, that follows the rules of one specific
language. Once you know the rules, the lines read like sentences.

## What can you do with it?

Anything that involves following steps can be a program. Some
examples that match the kind of work you might find interesting:

- A game where the computer picks a secret number and you try to
  guess it.
- A text adventure where you walk through rooms and pick up items.
- A small Roblox experience where coins appear in the world and
  disappear when you walk into them.

You will build all three of those in this book. The first two run in
a normal terminal window on your computer. The third runs inside
Roblox Studio.

## What this chapter wanted you to take away

- A program is a list of steps.
- The computer does exactly what you say.
- Bugs are normal. They are not a sign of failure.
- The rest of this book teaches you the steps a computer understands.

## Homework

The homework for Part 0 is on **paper**. You do not need a computer
yet. Take a sheet of paper and a pencil. The point is to practice
writing instructions, not to write any code.

::: homework
### Problem 1 — Spot the vague step

A person wrote these steps for "make a cup of tea":

    1. Boil some water.
    2. Get a tea bag.
    3. Put it in a mug.
    4. Make it the right strength.
    5. Add milk if you want.

Three of those steps are too vague for a computer to follow as
written. Write the three step numbers down and, for each one,
explain in one sentence what the computer would *not* know how to
do.

### Problem 2 — Be the computer

Rewrite the instruction `Tidy your room` as a list of five to ten
specific steps. Imagine you are writing for someone who has never
seen your room. Each step has to be small enough that a careful
person could do it without asking a question.

### Problem 3 — Where would it break?

A program for "make pancakes" includes this step:

    Pour half of the bowl's contents into the pan.

If a friend doubled the recipe (so the bowl is twice as full), would
this step still produce the right amount of pancake batter? Why or
why not? Two or three sentences.

### Challenge — The sandwich sheet

Write a list of six numbered steps for getting a sibling, parent,
or friend to make you a peanut butter and jam sandwich. Write every
step so specifically that the other person could not get it wrong
even if they tried to take every step the silliest possible way
("but you did not say which side of the bread"). When you are done,
hand the sheet to someone and ask them to follow it literally. See
where it breaks.
:::

Stuck or finished? Open the
[homework solutions page](00a-what-is-programming-solutions.html).
