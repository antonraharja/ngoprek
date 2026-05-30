# Part 4 mini-project: Rock-Paper-Scissors

The second Part 4 project is a classic. You type rock, paper, or
scissors; the computer picks one at random; the program works out who
won. It pulls together random numbers, `if`/`elseif`/`else`, and the
`and`/`or` logic from this part — and it is the first program where you
play *against* the computer.

## What to build

A program that, when run:

1. Asks the player to type `rock`, `paper`, or `scissors`.
2. Picks a move for the computer at random.
3. Prints what the computer chose.
4. Prints the result: a tie, a win, a loss, or a note that the typed
   move was not valid.

The winning rules are the usual ones:

- rock beats scissors,
- paper beats rock,
- scissors beats paper.

A typical session:

    Choose rock, paper, or scissors: rock
    The computer chose scissors.
    You win!

## Files

The starter and finished versions are in
`projects/rock-paper-scissors/`:

- `starter.lua` — the prompt is written for you, with TODO comments for
  the three steps.
- `finished.lua` — a working version. Look at it after you have tried
  yours.

Run with:

    lua projects/rock-paper-scissors/starter.lua

## Hints

- `math.random(1, 3)` gives `1`, `2`, or `3`. Turn that number into a
  word with `if`/`elseif`/`else` — there is no need for anything fancier
  yet.
- Check for an invalid choice first: if the typed word is not one of the
  three, say so and stop. The condition `player ~= "rock" and player ~=
  "paper" and player ~= "scissors"` is true only when none match.
- The win test is three cases joined with `or`. Each case is an `and` of
  your move and the computer's move, like `player == "rock" and computer
  == "scissors"`.

## What you cannot use yet

- Tables (Part 5). You do not need a list of choices — the three `if`
  branches are enough.
- Functions of your own (Part 5). The whole game fits in one straight
  script.
- Loops, unless you add a play-again feature in the stretch below.

## A bigger challenge (optional)

- **Play again.** Wrap the whole game in a `while true do ... end` loop
  and stop when the player types `quit` instead of a move.
- **Keep score.** Track wins and losses in two variables and print the
  running tally after each round.

Neither is required to consider the project finished.

## Done?

When the game takes your move, picks one of its own, and announces the
right result for ties, wins, losses, and invalid input, Part 4 is
complete. Move on to
[Chapter 21 — Functions](21-functions.html), the first chapter of
Part 5.
