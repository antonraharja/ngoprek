# Part 6 mini-project: Monster Battle

The second Part 6 project is a tiny turn-based fight between two
monsters. It is the clearest possible use of objects working together:
two instances of the same class, each with its own health, taking turns
to act on each other until one falls. It pulls in classes, methods, a
`while` loop, and a little randomness.

## What to build

A program that, when run:

1. Defines a `Monster` class with a name, hit points, and an attack
   strength.
2. Creates two monsters — say a Hero and a Goblin — each with their own
   numbers.
3. Loops: while both are alive, the first hits the second, then (if it
   is still standing) the second hits back. Each hit does a random
   amount of damage up to the attacker's attack strength.
4. Stops when one monster's HP reaches `0`, and prints the winner.

A sample round:

    -- Round 3 --
    Hero hits Goblin for 5. Goblin has 4 HP left.
    Goblin hits Hero for 2. Hero has 19 HP left.

## What to build it from

The `Monster` class needs:

- `Monster.new(name, hp, attack)` — the constructor.
- `:isAlive()` — returns `true` while `hp > 0`.
- `:hit(other)` — deals `math.random(1, self.attack)` damage to the
  *other* monster, never dropping it below `0`, and prints what
  happened.

The battle loop is a `while both are alive` loop. The win check at the
end is one `if`.

## Files

The starter and finished versions are in `projects/monster-battle/`:

- `starter.lua` — TODO comments for the class, the two monsters, the
  loop, and the result.
- `finished.lua` — a working version to compare against afterwards.

Run with:

    lua projects/monster-battle/starter.lua

## Hints

- Because damage is random, the fight plays out differently every run —
  but it always ends, because each hit lowers someone's HP and HP never
  goes back up.
- Have the second monster hit back only `if other:isAlive()`, so a
  monster that has just fainted does not get a free swing.
- Clamp HP with `if other.hp < 0 then other.hp = 0 end` so the printed
  HP never shows a negative number.

## A bigger challenge (optional)

- **A party.** Put three monsters in a list and have each attack the
  next, using the "many objects" pattern from Chapter 28.
- **Critical hits.** One time in five (`math.random(1, 5) == 1`), double
  the damage and print `Critical!`.

Neither is required to consider the project finished.

## Done?

When two monsters can fight to a finish and the right winner is
announced, Part 6 is complete. Move on to
[Chapter 31 — From Lua to Luau](31-from-lua-to-luau.html), the bridge to
Roblox.
