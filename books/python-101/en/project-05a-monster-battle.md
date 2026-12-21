# Part 6 mini-project: Monster Battle

The second Part 6 project is a small turn-based fight: two instances of
the same class, each with its own health, taking turns until one falls.
It uses classes and methods (chapters 26 to 30), a `while` loop, and a
little randomness from `random.randint` (Chapter 13).

## What to build

A program that, when run:

1. Defines a `Monster` class with a name, hit points and attack
   strength.
2. Creates two monsters, a Hero and a Goblin, each with its own numbers.
   `finished.py` uses a Hero with 30 HP and attack 8, and a Goblin with
   25 HP and attack 6.
3. Loops: while both are alive, the first hits the second, then, if it
   still stands, the second hits back. Each hit does random damage from
   `1` up to the attacker's attack strength.
4. Stops when one monster's HP reaches `0`, and prints the winner.

Part of one run looks like this. The numbers are random, so every run is
different:

Output:

```text
-- Round 3 --
Hero hits Goblin for 6. Goblin has 14 HP left.
Goblin hits Hero for 5. Hero has 19 HP left.
```

and the last lines:

Output:

```text
-- Round 6 --
Hero hits Goblin for 4. Goblin has 0 HP left.
Hero wins!
```

## What to build it from

The `Monster` class needs:

- `__init__(self, name, hp, attack)`: stores the three attributes.
- `is_alive(self)`: returns `True` while `hp > 0`.
- `take_damage(self, amount)`: lowers `hp` by `amount`, never below `0`.
- `hit(self, other)`: picks `random.randint(1, self.attack)` as the
  damage, calls `other.take_damage(damage)`, and prints the result.

`hit` does not change `other.hp` itself. It asks the other monster to take
the damage, and `take_damage` makes sure HP never goes below `0`. That is
the rule from Chapter 30: an object's data is changed through its own
methods.

The battle is a `while` loop that runs while both are alive; the winner
check after it is one `if`.

## Files

Both versions are in `projects/05a-monster-battle/`:

- `starter.py`: `# TODO` comments for the class, the two monsters, the
  loop and the result. It runs as it is but prints nothing until you add
  code.
- `finished.py`: a working version to compare against afterwards.

Run the starter from your working folder:

```bash
python projects/05a-monster-battle/starter.py
```

## Hints

- Random damage means each run plays out differently, but the fight
  always ends: every hit lowers HP by at least `1`, and HP never goes
  back up.
- Let the second monster hit back only `if goblin.is_alive()`, so a
  monster that just fainted gets no free swing.
- Count rounds in a variable named `round_number`, not `round`. `round`
  is a built-in function (Chapter 13), and the name would hide it.
- Print the round number at the top of each loop turn, then add `1` at
  the bottom.

## A bigger challenge (optional)

- **A hero with potions.** Make `Hero` a child class of `Monster`
  (Chapter 29) with one extra attribute, `potions`, and a method to drink
  one:

  ```python
  class Hero(Monster):
      def __init__(self, name, hp, attack, potions):
          super().__init__(name, hp, attack)
          self.potions = potions

      def drink_potion(self):
          if self.potions > 0 and self.hp > 0:
              self.potions = self.potions - 1
              self.hp = self.hp + 10
              print(f"{self.name} drinks a potion. {self.name} has {self.hp} HP.")
  ```

  Create the hero with `Hero("Hero", 30, 8, 2)`. In the loop, let the
  hero drink a potion instead of attacking when its HP is below `10`.
  `is_alive`, `take_damage` and `hit` all work on a `Hero` unchanged,
  because they are inherited.
- **A party.** Put three monsters in a list (Chapter 28). Each round,
  every monster that is still alive hits the next living monster in the
  list, and the last one hits the first. A fainted monster neither
  attacks nor gets attacked. Build a fresh list of living monsters at
  the start of each round, and stop when only one is left.
- **Critical hits.** One time in five (`random.randint(1, 5) == 1`),
  double the damage and print `Critical!`.

None of these is required to finish the project.

## Done?

When two monsters fight to a finish and the right winner is announced,
Part 6 is complete. Move on to
[Chapter 31 — From Python to pygame](31-from-python-to-pygame.html), the start
of Part 7.
