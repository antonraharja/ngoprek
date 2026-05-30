# 05. Naming and decomposition — Homework solutions

These problems have more than one right answer. The point is not to
match these words exactly — it is to produce names and steps that a
stranger could understand. Use these as a yardstick, not a key.

## Problem 1 — Rename the mystery

**Problem.** Replace four useless names so the program reads clearly.

**How to think about it.** Read the maths. `a` is multiplied by `b`,
which looks like a count times a price. Then 100 is added, which looks
like a flat fee on top. Name each value for what it represents.

**A good rewrite.**

```lua
local quantity = 3
local price_each = 250
local subtotal = quantity * price_each
local total = subtotal + 100
print(total)
```

It prints `850`. **What it works out:** the total cost of 3 items at
250 each, plus a flat fee of 100.

**Common mistakes.**

- Naming by type — `number_a`, `number_b`. That is no more helpful than
  `a` and `b`. Name by *meaning*.
- Renaming only some of them. If even one name stays a mystery, the
  reader still has to be a detective.

## Problem 2 — Chop the chore

**Problem.** Break a big job into five to eight short, named steps.

**Sample answer** for *get ready for school*:

1. Get out of bed.
2. Wash face and brush teeth.
3. Get dressed.
4. Eat breakfast.
5. Pack the school bag.
6. Put on shoes and coat.
7. Leave the house.

**What makes it good.** Every line is a short phrase you could picture
in one second. None of them is "do the morning stuff", which would be
too big to trust.

## Problem 3 — Name the steps as functions

**Problem.** Turn three of your steps into `word_word` names.

**Sample answer**, using three steps from above:

- *Eat breakfast* → `eat_breakfast`
- *Pack the school bag* → `pack_bag`
- *Put on shoes and coat* → `put_on_shoes`

**What makes it good.** Each name is a short verb-plus-thing. If a step
needed three or four words to name, that is a hint it was really more
than one step.

## Challenge — Two-level breakdown

**Problem.** Break a job into four big steps, then break one of those
into three smaller steps.

**Sample answer** for *run a small birthday party*:

- **Before**
- **Food**
    - Lay out the plates and cups.
    - Bring out the savoury snacks.
    - Bring out the cake at the right moment.
- **Games**
- **After**

**What makes it good.** The three sub-steps clearly sit under *Food*,
not under the party as a whole. That nesting — a big step made of
smaller steps — is the shape of every real program: a whole made of
parts, and each part made of smaller parts.

## Done?

That is the end of Part 1. You have learned what a program is, how to
plan one on paper, the three patterns every program is built from, how
to trace code by hand, and how to name and break down a problem. The
Part 1 mini-project asks you to put the planning skills together into
one flowchart. After that, you finally install Lua and start writing
code for real.
