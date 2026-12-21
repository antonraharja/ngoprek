# Part 4 mini-project: Number Guessing Game

This project combines the ideas from Parts 3 and 4: variables, input,
comparisons, branching, and loops. The computer picks a secret number
and you try to guess it.

## What to build

A program that, when run:

1. Picks a random whole number from 1 to 100 (the *target*), hidden
   from the player.
2. Repeatedly:
    - Asks the player for a guess.
    - If the answer is not a whole number from 1 to 100, says so and
      asks again, without counting it as an attempt.
    - Prints `Too low.`, `Too high.`, or `Correct!` based on how the
      guess compares to the target.
    - Counts attempts.
3. When the guess matches, prints how many attempts it took, then
   stops. One attempt is `1 attempt`, more are `N attempts`.

A typical game, where the target was 42:

Input:

```text
50
25
forty
-5
37
43
40
42
```

Output:

```text
I am thinking of a number between 1 and 100.
Guess: 50
Too high.
Guess: 25
Too low.
Guess: forty
Please type a number from 1 to 100.
Guess: -5
Please type a number from 1 to 100.
Guess: 37
Too low.
Guess: 43
Too high.
Guess: 40
Too low.
Guess: 42
Correct! You got it in 6 attempts.
```

## Files

Starter and finished versions are in `projects/03-number-guess/`:

- `starter.py`: the first lines and TODO comments for the rest.
- `finished.py`: a working version. Compare yours afterwards.

From your working folder (`C:\Workspace\Python\` on Windows,
`~/Workspace/Python/` on Ubuntu), run:

```bash
python projects/03-number-guess/starter.py
```

Open `starter.py` in VS Code, replace each TODO with code, and run it
after each step.

## Hints

- `import random` at the top of the file, then
  `random.randint(1, 100)` picks the target (Chapter 13). Call it
  **once**, before the loop, so the target stays the same.
- A `while True:` loop with a `break` fits well: the block asks once,
  then an `if guess == target:` check breaks out when the player wins.
- Read the guess with the ask-until-valid idea from Chapter 18:
  `text = input("Guess: ").strip()`, then
  `if not text.isdecimal():` print a message and `continue`. Only after
  that check, `guess = int(text)`. A second check,
  `if guess < 1 or guess > 100:`, prints the same message and
  `continue`s, so `0` and `150` are turned away too. (`"-5"` already
  fails `.isdecimal()`, because `-` is not a digit.)
- An attempts counter is a variable set to `0` before the loop and
  increased by `1` inside it, after the input check, so a typo does not
  count.
- For `1 attempt` versus `6 attempts`, the conditional expression from
  Chapter 17 picks the word:
  `word = "attempt" if attempts == 1 else "attempts"`.

## What you cannot use yet

- Lists. No need to store a guess history.
- Functions of your own. The game fits in one straight script.

## A bigger challenge (optional)

If the basic version works, try one of these:

- After three wrong guesses, print a hint saying whether the target
  is even or odd.
- Track the highest "too low" and lowest "too high" guess so far, and
  print the range each round, like `(the number is between 38 and 42)`.
- Give the player 7 guesses. If the last one is wrong, print
  `Out of guesses. The number was 42.` and stop.

None of these is required to consider the project finished.

## Done?

When the game runs cleanly from start to finish (it picks a target,
takes guesses, ignores typing mistakes, gives feedback, and ends with
the attempts count), this project is done. Move on to the second Part 4
project, [Rock-Paper-Scissors](project-03a-rock-paper-scissors.html).
