# Part 6 mini-project: Monster Battle

The second Part 6 project is a tiny turn-based fight: two values of the same
type, each with its own health, taking turns until one falls. It pulls in
structs, pointer methods, a slice, a map, an error check, `fmt.Stringer`, a
loop, and a little randomness.

## What to build

A program that, when run:

1. Defines a `monster` struct with a name, hit points, the maximum hit points,
   and attack strength.
2. Makes two monsters, a Hero and a Goblin, each with their own numbers.
3. Loops: while both are alive, the first hits the second, then (if it still
   stands) the second hits back. Each hit does random damage up to the
   attacker's strength.
4. Stops when one monster's HP reaches `0`, and prints the winner.
5. Prints each monster's final state and the total damage it dealt.

The start of a game, from one real run. Yours will differ, because the damage is
random.

Output:

    -- Round 1 --
    Hero hits Goblin for 3. Goblin has 22 HP left.
    Goblin hits Hero for 1. Hero has 29 HP left.
    -- Round 2 --
    Hero hits Goblin for 8. Goblin has 14 HP left.
    Goblin hits Hero for 1. Hero has 28 HP left.

The end of a game the Hero won.

Output:

    -- Round 7 --
    Hero hits Goblin for 3. Goblin has 0 HP left.
    Hero wins!
    Hero: 13/30 HP, dealt 25 damage
    Goblin: 0/25 HP, dealt 17 damage

And the end of a game the Goblin won.

Output:

    -- Round 7 --
    Hero hits Goblin for 4. Goblin has 4 HP left.
    Goblin hits Hero for 6. Hero has 0 HP left.
    Goblin wins!
    Hero: 0/30 HP, dealt 21 damage
    Goblin: 4/25 HP, dealt 34 damage

## What to build it from

The `monster` type needs:

- `newMonster(name, hp, attack)` returns a `*monster` and an error. It is an
  error if `hp` or `attack` is below 1.
- `isAlive()` returns `true` while `hp` is above 0.
- `hit(other)` deals `rand.IntN(m.attack) + 1` damage to the *other* monster,
  never below `0`, prints the result, and returns the damage.
- `String()` returns text like `Hero: 19/30 HP`, which makes `*monster` satisfy
  `fmt.Stringer`.

The battle is a loop with the condition `hero.isAlive() && goblin.isAlive()`,
and the win check is one `if`. The total damage goes in a `map[string]int` keyed
by the monster's name. At the end, put both monsters in a `[]*monster`, loop
over it, and print each one with `%v` and the damage it dealt. That total adds
up every full hit, so it can be more than the HP the other monster had, as in
the Goblin's `34` above.

## Files

Both versions are in `projects/monster-battle/`:

- `starter.go`: TODO comments for the type, the two monsters, the loop and the
  result. It runs as it is, and prints one placeholder line.
- `finished.go`: a working version to compare against afterwards.

Run with:

```bash
go run projects/monster-battle/starter.go
```

## Hints

- Add `"math/rand/v2"` to the imports. `rand.IntN` is the same function as in
  Chapter 13.
- `rand.IntN` crashes the program if its argument is below 1, which is one
  reason for `newMonster` to check `attack`.
- Random damage means that each run plays out differently, but it always ends,
  because each hit lowers HP by at least 1, and HP never goes back up.
- Both monsters are shared with `hit` through pointers, so the methods need
  pointer receivers. `hit` changes the *other* monster, not its own receiver.
- Have the second monster hit back only `if goblin.isAlive()`, so that one that
  just fainted gets no free swing.
- Clamp HP with `if other.hp < 0` so that the printed HP never goes negative.
- `dealt[hero.name] += hero.hit(goblin)` adds to a map entry that starts at
  zero, as in Chapter 23.
- `String` has a pointer receiver, so it belongs to `*monster`. The slice holds
  pointers, so `%v` finds it.

## A bigger challenge (optional)

- **A party.** Put three monsters in a slice and have each attack the next,
  using the pattern from Chapter 28.
- **Critical hits.** One time in five (`rand.IntN(5) == 0`), double the damage
  and print `Critical!`.
- **A fighter interface.** Make a second type, a `boss` that embeds `monster`
  and hits twice. Declare an interface for what the loop needs, as in
  Chapter 29, so that the loop works with either.

None of these are required to finish the project.

## Done?

When two monsters fight to a finish and the right winner is announced, Part 6 is
complete. Move on to [Chapter 31 — Files and
defer](31-files-and-defer.html), the start of Part 7.
