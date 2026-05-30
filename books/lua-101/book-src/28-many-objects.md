# 28. Many objects together

Chapters 26 and 27 built one object at a time. The real power of classes
shows up when you have *many* objects of the same kind and treat them as
a group: a party of characters, a shelf of items, a swarm of enemies.
This chapter combines two things you already know — a class (Chapter 27)
and a list (Chapter 22) — into the everyday pattern of *a list of
objects*.

## A class to make many of

Here is a small `Critter` class. Nothing new — a constructor and a
couple of methods, exactly the pattern from Chapter 27.

```lua
local Critter = {}
Critter.__index = Critter

function Critter.new(name, energy)
    local self = setmetatable({}, Critter)
    self.name = name
    self.energy = energy
    return self
end

function Critter:play()
    self.energy = self.energy - 1
    print(self.name .. " plays. Energy: " .. self.energy)
end

function Critter:isTired()
    return self.energy <= 0
end
```

## Put the objects in a list

Each `Critter.new(...)` returns a fresh instance. Store several of them
in a list, just like any other values:

```lua
local critters = {
    Critter.new("Spark", 3),
    Critter.new("Bolt", 2),
    Critter.new("Nova", 1),
}
```

`critters` is a normal list (Chapter 22). What is new is that each item
is an *object* with its own state and methods.

## Loop and call a method on each

Walk the list with `ipairs` and call a method on every object. Each one
acts on its *own* data:

```lua
for _, c in ipairs(critters) do
    c:play()
end
```

Output:

    Spark plays. Energy: 2
    Bolt plays. Energy: 1
    Nova plays. Energy: 0

One loop, three objects, three separate energies. This is the core move
of object-oriented code: keep a collection of objects and act on them as
a group, while each keeps track of itself.

::: try-this
Open `exercises/28/01-critters.lua`. It builds a list of critters and
makes each play once. Add a second loop afterwards that makes each one
play *again*, and watch the energies drop further.
:::

## Filtering and counting objects

Because it is just a list, every loop pattern from Chapter 20 works on
objects too. Count how many critters are tired:

```lua
local tired = 0
for _, c in ipairs(critters) do
    if c:isTired() then
        tired = tired + 1
    end
end
print(tired .. " critters need a rest.")   -- 1 critters need a rest.
```

The `if` calls a *method* (`c:isTired()`) instead of testing a plain
field, but the count pattern is identical to the one you already know.

## Adding and removing objects

`table.insert` and `table.remove` (Chapter 24) work on a list of objects
exactly as they do on a list of numbers:

```lua
table.insert(critters, Critter.new("Zip", 5))   -- a new critter joins
table.remove(critters, 1)                        -- the first one leaves
```

The objects are values like any other — they can be added, removed,
sorted, and counted.

## Homework

Homework files are in `exercises/28/homework/`.

::: homework
### Problem 1 — A party of heroes

Open `exercises/28/homework/01-party.lua`. A small `Hero` class is
provided. Create a list of three heroes with different names and hit
points, then loop over the list and print each one's name and HP on its
own line.

### Problem 2 — Total HP

Open `exercises/28/homework/02-total-hp.lua`. Using the list of heroes,
use the accumulate pattern to add up everyone's HP and print the team's
total.

### Problem 3 — Who is hurt?

Open `exercises/28/homework/03-who-is-hurt.lua`. Each hero has an `hp`
and a `max_hp`. Loop over the party and print the name of every hero
whose `hp` is below their `max_hp`.

### Challenge — Strongest hero

Open `exercises/28/homework/04-strongest.lua`. Loop over the party and
find the hero with the most HP, then print their name. Use the
accumulate-a-maximum idea: remember the best one seen so far and replace
it whenever you find a stronger one.
:::

Stuck or finished? Open the
[homework solutions page](28-many-objects-solutions.html).
