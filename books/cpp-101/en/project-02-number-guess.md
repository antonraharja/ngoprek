# Part 3 mini-project: Number Guess

This is the game from the flowchart in Chapter 1. The program picks a
number, and the player has seven guesses to find it.

## What to build

A game might look like this, with input such as `abc` handled properly:

    I picked a number from 1 to 100. You have 7 guesses.
    Guess 1: 50
    Too high.
    Guess 2: abc
    That is not a number.
    Guess 2: 25
    Too low.
    Guess 3: 37
    Correct, in 3 guesses.
    Again? (y/n): n

Requirements:

- A random number from 1 to 100 for each game.
- A hint after each wrong guess.
- At most seven guesses. Afterwards the number is shown.
- Invalid input and numbers out of range do not use up a guess.
- The player can play again.

## Files

`projects/02-number-guess/` has `starter.cpp`, which picks the number,
and `finished.cpp`.

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o number-guess projects/02-number-guess/starter.cpp
    $ ./number-guess

## Build it in steps

Compile and test after each step:

1. One guess, with "correct", "too low" or "too high".
2. A loop that repeats until the guess is right.
3. A counter, and the limit of seven.
4. The input check from Chapter 10.
5. A second loop around everything, for "Again?".

## Hints

- Two things can end the inner loop: the number was found, or the
  guesses are used up. Write both in the condition:
  `while (!found && used < max_guesses)`.
- After the loop, `found` tells you which of the two it was.
- While testing, print the secret number or use a fixed seed.

## Think about it

Seven guesses are always enough if you play well. Why? Guess the middle
of what is left each time, and the range halves: 100, 50, 25, 12, 6, 3,
1. This is **binary search**, and it is how a program finds a word among
a million sorted words in about twenty steps.

## Ideas to extend it

- Let the player choose a difficulty that sets the range and the number
  of guesses.
- Keep the best score over all the games of one run.
- Swap the roles: you think of a number and the program guesses.

Next is [Chapter 12, Functions](12-functions.html).
