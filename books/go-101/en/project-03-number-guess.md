# Part 4 mini-project: Number Guessing Game

This project combines every idea from Parts 3 and 4: variables, input,
comparisons, branching, looping. The result is a small but truly interactive
game. It is also the program whose flowchart you saw in the
[Part 1 mini-project](project-00-flowchart.html), and the code follows that
flowchart step by step.

## What to build

A program that, when run:

1. Picks a random whole number from 1 to 100 (the *target*), hidden from the
   user.
2. Repeatedly:
    - Prompts the user for a guess.
    - Reads the guess.
    - Counts the attempt.
    - Prints `Too low.`, `Too high.`, or `Correct!` based on how the guess
      compares to the target.
3. When the guess matches, prints how many attempts it took, then stops.

A typical session.

Input:

```text
50
25
37
31
34
```

Output:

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

Starter and finished versions are in `projects/03-number-guess/`:

- `starter.go` — scaffolding with TODO comments. It runs as it is: it reads one
  guess and prints one placeholder line, which you replace.
- `finished.go` — a working version. Compare yours afterwards.

Run with:

```bash
go run projects/03-number-guess/starter.go
```

## Hints

- `rand.IntN(100) + 1` from `"math/rand/v2"` picks the target. Write the line
  first and save, and VS Code adds the import. Call it **once**, before the
  loop. Inside the loop, the target stays the same.
- A bare `for` with a `break` fits well: the body asks once, then an `if` chain
  breaks out when the player wins. The Part 1 mini-project showed this exact shape.
- Use `if`, `else if`, `else` for the three answers, rather than a `switch`.
  Inside a `switch`, `break` leaves only the `switch`, as Chapter 18 warned, and
  the game would never end.
- An attempts counter is a variable set to `0` before the loop and raised with
  `attempts++` in the body.
- `readGuess()` in the Part 1 mini-project stood for the reading lines from Chapter 15. You
  have no functions of your own yet, so write those lines inside the loop:
  `fmt.Print`, `reader.ReadString`, `strings.TrimSpace`, and `strconv.Atoi`.
  Make the `reader` once, before the loop.

## What about bad input?

`strconv.Atoi` gives `0` for text that is not a number, as Chapter 15 said, and
`0` is below every target. So `abc` counts as an attempt and gets `Too low.`

Input:

```text
abc
34
```

Output:

    I am thinking of a number between 1 and 100.
    Guess: abc
    Too low.
    Guess: 34
    Correct! You got it in 2 attempts.

That is acceptable for now. The first challenge below handles it by checking the
range, and Chapter 21a shows the real error check.

## What you cannot use yet

- Slices. No need to store a guess history.
- Functions of your own. The game fits inside `main`.

## A bigger challenge (optional)

If the basic version works, try one of these:

- Check that each guess is from 1 to 100. If it is not, print a message and use
  `continue`, before `attempts++`, so that a bad guess does not count.
- After three wrong guesses, print a hint saying whether the target is even or
  odd.
- Track the highest and lowest guess so far, and print the bracket each round,
  like `(known range: 32 to 49)`.
- Print `1 attempt`, not `1 attempts`, for a correct first guess.

None of these is required to consider the project finished.

## Done?

When the game runs cleanly from start to finish (it chooses a target, takes
guesses, gives feedback, and ends with the attempts count), move on to the second
Part 4 project, [Rock-Paper-Scissors](project-rock-paper-scissors.html).
