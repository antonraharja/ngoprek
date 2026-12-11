# Part 4 mini-project: Number Guess

This project uses Parts 3 and 4: variables, random numbers, input,
comparisons, branching and loops. The result is a small interactive
game. It is also the program whose flowchart you drew in the
[Part 1 mini-project](project-00-flowchart.html), and the code follows
that flowchart step by step.

## What to build

A program that, when run:

1. Picks a random whole number from 1 to 100, the *target*, and keeps it
   hidden.
2. Repeatedly:
    - prompts for a guess and reads it,
    - rejects an answer that is not a number from 1 to 100, without
      counting it,
    - counts the attempt,
    - prints `Too low.`, `Too high.`, or `Correct!` depending on how the
      guess compares with the target.
3. When the guess is right, prints how many attempts it took, then stops.
4. If the input ends before that, prints the target and stops.

A typical game:

    I am thinking of a number between 1 and 100.
    Guess: 50
    Too high.
    Guess: 25
    Too low.
    Guess: 37
    Too high.
    Guess: 31
    Too high.
    Guess: 28
    Correct! You got it in 5 attempts.

Answers that are not a valid guess:

    I am thinking of a number between 1 and 100.
    Guess: abc
    That is not a number.
    Guess: 150
    Pick a number from 1 to 100.
    Guess: 50
    Too high.
    Guess: 25
    Too high.
    Guess: 12
    Too high.
    Guess: 6
    Too low.
    Guess: 9
    Correct! You got it in 5 attempts.

`abc` and `150` are not counted, so the game still took 5 attempts.
Pressing Ctrl+D at a `Guess:` prompt ends the game with a
line such as:

    Game over. The number was 11.

Your target differs from run to run, so your games will not match these
exactly.

## Files

The starter and finished versions are in `projects/03-number-guess/`:

- `starter.c`: the includes, the input buffer and one prompt, with TODO
  comments for the rest. It compiles and runs as it is: it reads one
  guess and prints one placeholder line, which you replace.
- `finished.c`: a working version. Look at it after trying yours.

In the terminal, in your `~/c-work` folder, compile and run your
version with:

    gcc -std=c17 -Wall -Wextra -pedantic -o guess projects/03-number-guess/starter.c
    ./guess

## Hints

- `srand(time(NULL))` once, then `rand() % 100 + 1` once, both **before**
  the loop (Chapter 12). Inside the loop the target must stay the same.
- The loop is the read-validate-repeat shape from Chapter 20, with
  `while (true)` and `break`. The Part 1 flowchart showed this exact shape.
- Read each guess with `fgets`. If it returns `NULL`, the input has ended:
  print the target and leave the loop.
- Take the number out of the line with `sscanf(line, "%d", &guess)` and
  check that it returns `1` (Chapter 16). For a failed `sscanf` or a
  number outside 1 to 100, print a message and `continue`. Put the
  checks **before** `attempts++`, so that a bad answer is not counted.
- Use `if`, `else if`, `else` for the three answers, not a `switch`.
  `break` inside a `switch` leaves only the `switch`, not the loop, and
  the game would never end. A `switch` would also need one `case` per
  number; it only compares with fixed values.
- The attempts counter starts at `0` before the loop and goes up with
  `attempts++` in the body.

## What you cannot use yet

- Arrays to keep a list of earlier guesses (Chapter 22). The game does
  not need them.
- Functions of your own (Chapter 21). The whole game fits in `main`.

## A bigger challenge (optional)

If the basic version works, try one of these:

- **Play again.** After a correct guess, ask `Play again? (y/n) ` and
  start a new game with a new target on `y`. This needs a second loop
  around the game. The target and the attempts counter are set at the
  top of the outer loop, so every game starts fresh. Call `srand` only
  once, before both loops.
- **Known range.** Keep the highest guess that was too low and the
  lowest guess that was too high, and print the range that is left after
  each answer, such as `(between 26 and 36)`. This is the lowest and
  highest pattern from Chapter 20.
- **Limit.** Allow at most 7 attempts. After the seventh wrong guess,
  print the target and stop. A binary search, halving the range each
  time, always needs 7 or fewer, so this is still fair.
- **Grammar.** Print `1 attempt`, not `1 attempts`, for a correct first
  guess.

None of these is required to consider the project finished.

## Done?

When the game picks a target, rejects bad answers without counting them,
gives the right hints, and ends with the attempts count, move on to the
second Part 4 project,
[Rock-Paper-Scissors](project-rock-paper-scissors.html).
