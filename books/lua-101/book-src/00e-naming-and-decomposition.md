# 0E. Naming and decomposition

This is the last paper chapter. It covers two habits that separate code
that is painful to read from code that almost reads itself: choosing
good **names**, and breaking a big job into small **steps**. Neither
needs a computer. Both will make every program in the rest of the book
easier to write and far easier to fix.

## Names are messages to the next reader

The computer does not care what you call things. `x`, `q7`, and
`monsters_left` all work the same. Names are not for the computer —
they are a message to the next person who reads the code. That person
is usually *you*, a week later, having forgotten everything.

Read these two programs. They do the exact same thing.

```lua
local x = 60
local y = 8
local z = x * y
print(z)
```

```lua
local minutes_per_hour = 60
local hours = 8
local total_minutes = minutes_per_hour * hours
print(total_minutes)
```

Both print `480`. But only the second one tells you *what 480 means*.
The first makes you a detective; the second makes you a reader. The
work of typing the longer names is paid back the first time you come
back to the code and instantly understand it.

## What makes a good name

- **Say what it holds, not what type it is.** `player_name` beats
  `string1`. `coins_left` beats `number_thing`.
- **Longer is fine if it is clearer.** `seconds_until_respawn` is a
  great name. Nobody ever cursed code for being too readable.
- **Match the size of the job.** A counter that lives for two lines can
  be `i`. A value that travels through a whole program deserves a real
  name.
- **Be consistent.** If one score is `player_score`, do not call the
  next one `enemyScore`. Pick a style and stick to it inside a file.

You do not need to know any Lua rules about names yet — that comes in
the variables chapter. For now the habit is the point: before you write
a name, ask *would a stranger know what this holds?*

## Decomposition: big job into small steps

A whole program at once is scary. A list of small steps is not. Taking
a big task and chopping it into small, separately-understandable pieces
is called **decomposition**, and it is how every real program gets
built.

You already did this in Chapter 0B without the fancy word: a flowchart
*is* a big task broken into one-box steps. Here it is in plain writing.
Suppose the job is "greet a player and show their stats". Chopped up:

1. Ask the player for their name.
2. Ask the player for their level.
3. Work out a title from the level (e.g. "Novice" or "Hero").
4. Print a greeting line.
5. Print a stats line.

Each of those five steps is small enough to picture completely. None of
them is "the whole program", which is the scary thing you started with.
Later in the book, several of those steps will each become a short
**function** with its own name — and a well-named step is already
halfway to being a well-named function.

## Naming the steps

Good decomposition and good naming are the same skill pointed at
different things. When you name a step, you are really writing the name
of a future function. Compare:

- Vague step: *"do the stuff with the numbers"*.
- Named step: *"work out the total score"* → later, `total_score()`.

If you cannot name a step in a short phrase, it is probably two steps
wearing a trench coat. Split it until each step has a clear, short name.

::: try-this
Think of a small game you like. On paper, write the one sentence that
describes the *whole* thing it does. Then break that one sentence into
three to six named steps. Notice how each step is easy to think about
even though the whole was not.
:::

## How small is small enough?

A step is small enough when you can hold all of it in your head at once
and give it a clear name. If a step still feels foggy, break it again.
If you have broken it so far that a step is just "add 1 to the score",
you have gone far enough — stop. The goal is steps you can trust, not
the most steps possible.

## Homework

The last paper homework in the book. After this, you install Lua and
start writing the real thing.

::: homework
### Problem 1 — Rename the mystery

Here is a program with deliberately useless names. You cannot run it,
but you can read it. On paper, rewrite the four names so a stranger
would understand what each one holds. (Hint: the maths is a shopping
total.)

```lua
local a = 3
local b = 250
local c = a * b
local d = c + 100
print(d)
```

Write the four new names and one sentence saying what the program
works out.

### Problem 2 — Chop the chore

Pick one of these big jobs: *get ready for school*, *bake a cake*, or
*set up a board game for four players*. Break it into five to eight
small steps, each written as a short named phrase (like *"pour the
batter"*, not *"do the middle bit"*). Number them in order.

### Problem 3 — Name the steps as functions

Take your five-to-eight steps from Problem 2. For any three of them,
write the short function-style name you would give that step, in the
shape `word_word` (for example, *"pour the batter"* → `pour_batter`).
You are not writing code — just practising turning a step into a name.

### Challenge — Two-level breakdown

Take the job *run a small birthday party*. Break it into four big steps
(*before*, *food*, *games*, *after*, or your own). Then pick **one** of
those four and break *it* into three smaller steps. You have now done
decomposition twice — a big job into parts, and one part into smaller
parts. Mark clearly which steps belong under which. This nesting is
exactly how large programs are organised.
:::

Stuck or finished? Open the
[homework solutions page](00e-naming-and-decomposition-solutions.html).
