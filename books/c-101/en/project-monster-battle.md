# Part 7 mini-project: Monster Battle

The second Part 7 project is a small turn-based fight: you against a
monster, one round at a time, until one of you has no hit points left.
Both sides are values of the same struct type, the three actions are an
enum, and the monster comes from an array of structs. It uses structs
with designated initialisers, functions that take `struct fighter *` or
`const struct fighter *`, an enum with a names table, a `switch` with a
case for every enumerator, random numbers, and the input pattern of the
earlier parts.

## What to build

A program that, when run:

1. Asks for the player's name, and asks again while it is empty.
2. Picks one monster at random from a table of three: a Goblin, a
   Skeleton and a Troll, each with its own numbers.
3. Repeats rounds while both fighters are alive. Each round:
    - prints the round number and both fighters (name, HP, potions),
    - prints a menu of the three actions, `attack`, `defend` and
      `heal`, and reads a number from 1 to 3,
    - refuses a heal when the player has no potions left, and asks
      again,
    - lets the monster choose its own action,
    - carries out the player's action, then the monster's, if the
      monster is still alive, and prints one line of the battle log
      for each.
4. After the last round, prints who won, in how many rounds, and both
   fighters.
5. At the end of input, at any prompt, stops with `return 1;`.

The rules:

- **Attack**: the damage is a random number from 1 to the attacker's
  `attack`, minus the defender's `defence`. If the defender chose
  defend in the same round, the damage is halved. Every hit does at
  least 1.
- **Defend**: protects for the whole round, so it also halves a hit
  that comes before or after it in that round.
- **Heal**: uses one potion and adds a random 5 to 10 hit points, but
  never above the maximum.
- HP never goes below 0. The player acts first, and a monster at 0 HP
  does not act.

A full game:

```bash
./monster-battle
```

Output:

    Monster Battle
    Your name: Keiko
    A Goblin appears!

    -- Round 1 --
      Keiko      HP 30/30  potions 2
      Goblin     HP 20/20  potions 1
    1) attack  2) defend  3) heal
    Your action: 1
    Keiko hits Goblin for 9.
    Goblin hits Keiko for 5.

    -- Round 2 --
      Keiko      HP 25/30  potions 2
      Goblin     HP 11/20  potions 1
    1) attack  2) defend  3) heal
    Your action: 1
    Keiko hits Goblin for 9.
    Goblin hits Keiko for 1.

    -- Round 3 --
      Keiko      HP 24/30  potions 2
      Goblin     HP  2/20  potions 1
    1) attack  2) defend  3) heal
    Your action: attack
    Enter a number from 1 to 3: 2
    Keiko defends.
    Goblin drinks a potion and heals 8.

    -- Round 4 --
      Keiko      HP 24/30  potions 2
      Goblin     HP 10/20  potions 0
    1) attack  2) defend  3) heal
    Your action: 1
    Keiko hits Goblin for 8.
    Goblin hits Keiko for 4.

    -- Round 5 --
      Keiko      HP 20/30  potions 2
      Goblin     HP  2/20  potions 0
    1) attack  2) defend  3) heal
    Your action: 3
    Keiko drinks a potion and heals 8.
    Goblin hits Keiko for 5.

    -- Round 6 --
      Keiko      HP 23/30  potions 1
      Goblin     HP  2/20  potions 0
    1) attack  2) defend  3) heal
    Your action: 1
    Keiko hits Goblin for 10.

    Keiko defeats the Goblin in 6 rounds.
      Keiko      HP 23/30  potions 1
      Goblin     HP  0/20  potions 0

A round in which the monster defends, from another game:

    -- Round 7 --
      Keiko      HP 27/30  potions 1
      Goblin     HP 10/20  potions 0
    1) attack  2) defend  3) heal
    Your action: 1
    Keiko hits Goblin for 3 (blocked half).
    Goblin defends.

The end of a game the monster won:

    -- Round 7 --
      Budi       HP  6/30  potions 2
      Troll      HP 14/30  potions 1
    1) attack  2) defend  3) heal
    Your action: 1
    Budi hits Troll for 5.
    Troll hits Budi for 6.

    The Troll defeats Budi in 7 rounds.
      Budi       HP  0/30  potions 2
      Troll      HP  9/30  potions 1

The monster, the damage and the heals are random, and the program seeds
the generator with `srand(time(NULL))`, so the numbers differ on every
run. These transcripts were captured from a copy of the program with a
fixed seed, so that a run could be repeated; the program in the project
folder uses the time.

## Files

The starter and finished versions are in `projects/monster-battle/`:

- `starter.c`: the struct, the enum, the two tables, `read_in_range`,
  `fighter_print` and `fighter_take_hit` are finished. It compiles and
  runs as it is: it reads the name, picks a monster, prints the menu
  once and stops. TODO comments give the signature and the job of every
  function still to write, and of the battle loop in `main`.
- `finished.c`: a working version. Look at it after trying yours.

In your `~/c-work` folder, compile and run your version with:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o monster-battle projects/monster-battle/starter.c
    ./monster-battle

The program uses no heap memory, but `-g -fsanitize=address` (Chapter
30) still catches a table read with a wrong index. The finished
version runs under it with no report.

## The data

One struct type describes both sides:

```c
struct fighter {
    char name[50];
    int hp;
    int max_hp;
    int attack;         // the highest roll of an attack
    int defence;        // taken off every hit
    int potions;        // heals left
    bool defending;     // true for the round in which it chose defend
};
```

The actions are an enum with a count at the end, and a names table
indexed by it (Chapter 33):

```c
enum action { ACTION_ATTACK, ACTION_DEFEND, ACTION_HEAL, ACTION_COUNT };

static const char *const ACTION_NAMES[ACTION_COUNT] = {
    [ACTION_ATTACK] = "attack",
    [ACTION_DEFEND] = "defend",
    [ACTION_HEAL] = "heal",
};
```

The monsters are an array of structs with designated initialisers
(Chapter 31). A member that is not named, such as `defending`, starts
at `0`, which for a `bool` is `false`:

```c
static const struct fighter MONSTERS[] = {
    {.name = "Goblin", .hp = 20, .max_hp = 20, .attack = 6, .defence = 0, .potions = 1},
    {.name = "Skeleton", .hp = 24, .max_hp = 24, .attack = 7, .defence = 1, .potions = 0},
    {.name = "Troll", .hp = 30, .max_hp = 30, .attack = 8, .defence = 1, .potions = 1},
};
```

`main` copies one of them into a variable of its own with `=`. The
struct has no pointers, so the copy is complete (Chapter 32), and the
fight changes the copy, not the table. That is why the table can be
`const`.

## Hints

- **Pointer or `const` pointer.** A function that changes a fighter
  takes `struct fighter *`: `fighter_take_hit`, `fighter_heal`. One
  that only reads takes `const struct fighter *`: `fighter_is_alive`,
  `fighter_print`, `fighter_damage`, `monster_choose`.
  `fighter_attack(attacker, defender)` takes both kinds, because it
  reads the attacker and changes the defender. The fighter comes first
  in every parameter list, and the function name starts with the type
  name (Chapter 32).
- **The random numbers.** `srand(time(NULL));` once, at the start of
  `main`. `rand() % attacker->attack + 1` is a number from 1 to
  `attack`, as the dice of Chapter 12. `attack` must be at least 1:
  `rand() % 0` divides by zero. `(size_t) rand() % monster_count`
  picks an index into `MONSTERS`, where `monster_count` is
  `sizeof(MONSTERS) / sizeof(MONSTERS[0])`.
- **The order of the damage steps.** Take off the defence first, then
  halve, then raise anything below 1 to 1. A roll of 7 against defence
  1, defending, gives (7 - 1) / 2 = 3. Integer division drops the
  half, so a roll of 2 gives 0, and the last step makes it 1.
- **The switch.** `fighter_act` has one case for each of
  `ACTION_ATTACK`, `ACTION_DEFEND` and `ACTION_HEAL`, plus `case
  ACTION_COUNT: break;`, and no `default` (Chapter 33). Each case calls
  one function, so no case needs a variable of its own. Leave out a
  case to see why there is no `default`:

```
projects/monster-battle/finished.c: In function 'fighter_act':
projects/monster-battle/finished.c:110:5: warning: enumeration value 'ACTION_HEAL' not handled in switch [-Wswitch]
  110 |     switch (action) {
      |     ^~~~~~
```

- **Menu number to enum.** The menu loop is `for (enum action a =
  ACTION_ATTACK; a < ACTION_COUNT; a++)`, printing `(int) a + 1` and
  `ACTION_NAMES[a]`. The number read back goes the other way: `(enum
  action) (choice - 1)`. `read_in_range(prompt, 1, ACTION_COUNT,
  &choice)` already makes sure it is a valid index.
- **No potions left.** `read_action` checks this, not `fighter_heal`,
  so that the player can choose again in the same round:

```
-- Round 3 --
  Keiko      HP 29/30  potions 0
  Goblin     HP 20/20  potions 1
1) attack  2) defend  3) heal
Your action: 3
You have no potions left.
1) attack  2) defend  3) heal
Your action: 1
```

- **Defend before anyone acts.** Both choices are made first. Then set
  `player.defending = player_action == ACTION_DEFEND;` and the same
  for the monster, and only then let the two act. If the monster's
  flag were set when its own turn comes, the player's attack earlier in
  the round would not be halved. The new choice in the next round
  overwrites the flag, so it never needs to be cleared.
- **The monster's choice** is a few `if`s with `return`. A heal goes
  first, so a weak monster with a potion always heals.
- **The end of input.** The name loop handles it in `main` with
  `return 1;`. In the battle, `read_action` returns `false`, and `main`
  prints `Battle abandoned.` and returns 1. Type Ctrl+D at the action
  prompt to test it.
- **The loop ends.** Every attack takes off at least 1, and potions run
  out, so each fight ends, however the actions are chosen.

## What you cannot use yet

- A module of its own, `fighter.h` and `fighter.c`, with the struct
  hidden behind the header: that is Chapter 35. Here everything stays
  in one file.
- Monsters read from a file (Chapter 36), or the player's name given on
  the command line (Chapter 37). The table and the prompt take their
  place.

## A bigger challenge (optional)

- **Several monsters in a row.** Fight every monster in `MONSTERS` in
  turn, or a random three. The player keeps the HP and potions left from
  the fight before. Print how many monsters were defeated at the end.
- **A battle history.** Keep the damage of every hit in a `struct
  int_list` (Chapter 32), or in a linked list (Chapter 34), and print
  the longest hit and the average at the end. Free the list on every
  way out of `main`, including the end of input, and check with
  AddressSanitizer that nothing leaks.
- **A fourth action.** Add `ACTION_FLEE` before `ACTION_COUNT`, with a
  name in the table: one time in three it ends the battle. Compile
  before writing its case and read the `-Wswitch` warning that points
  to the switch that needs it.
- **Critical hits.** One time in ten (`rand() % 10 == 0`), double the
  damage and print `Critical!` in the log line.

None of these is required to consider the project finished.

## Done?

When the battle runs to an end with the right winner, defend halves
hits in its round, heals stop at the maximum and at zero potions, and
the end of input stops the program at any prompt, Part 7 is complete.
On to [Chapter 36 — Files](36-files.html), the start of Part 8.
