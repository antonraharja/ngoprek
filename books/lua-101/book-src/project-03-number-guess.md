# Part 3 mini-project: Number Guessing Game

The third project combines every idea from Parts 2 and 3: variables,
input, comparisons, branching, looping. The result is a small but
genuinely interactive game.

## What to build

A program that, when run:

1. Picks a random whole number from 1 to 100 (the *target*). The user
   does not see this number.
2. Repeatedly:
    - Prompts the user for a guess.
    - Reads the guess.
    - Prints `Too low.`, `Too high.`, or `Correct!` based on how the
      guess compares to the target.
    - Counts attempts.
3. When the guess matches, prints how many attempts it took, then
   stops.

A typical session:

    I am thinking of a number between 1 and 100.
    Guess: 50
    Too high.
    Guess: 25
    Too low.
    Guess: 37
    Too high.
    Guess: 31
    Too low.
    Guess: 34
    Correct! You got it in 5 attempts.

## Files

The starter and finished versions are in `projects/03-number-guess/`:

- `starter.lua` — has the scaffolding laid out with TODO comments.
- `finished.lua` — a working version. Compare yours afterwards.

Run with:

    lua projects/03-number-guess/starter.lua

## Hints

- `math.random(1, 100)` picks the target. Call it **once**, before
  the loop starts. Inside the loop, the target stays the same.
- A `repeat ... until` loop is a natural fit: the body asks once,
  then the `until` line checks if the guess equalled the target.
- An attempts counter is just a variable set to `0` before the loop
  and increased by `1` inside the loop body.
- The user types their guess as text. Run it through `tonumber`
  before comparing.

## What you cannot use yet

- Tables. No need to store a history of guesses.
- Functions of your own. The whole game fits in one straight script.
- Roblox-specific calls. This is still a terminal program.

## A bigger challenge (optional)

If the basic version is working, try one of these:

- After three wrong guesses, print a hint that says whether the
  target is even or odd.
- Track the highest guess and the lowest guess so far, and print the
  current bracket on each round, like `(known range: 32 to 49)`.

Neither of these is required to consider the project finished.

## Done?

When the game runs cleanly start to finish — chooses a target, takes
guesses, gives feedback, ends with the attempts count — Part 3 is
complete. Move on to
[Chapter 08 — Functions](08-functions.html).
