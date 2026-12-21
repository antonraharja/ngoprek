# Part 4 mini-project: Rock-Paper-Scissors

The second Part 4 project is a classic. You type rock, paper, or scissors; the
computer picks at random; the program decides who won. It combines random
numbers, `switch`, `if` chains, and `&&` and `||`. It is your first program played
*against* the computer.

## What to build

A program that, when run:

1. Asks the player to type `rock`, `paper`, or `scissors`.
2. Picks the computer's move at random.
3. Prints what the computer chose.
4. Prints the result: a tie, win, loss, or invalid-move note.

The winning rules are the usual ones:

- rock beats scissors,
- paper beats rock,
- scissors beats paper.

A typical session.

Input:

```text
rock
```

Output:

    Choose rock, paper, or scissors: rock
    The computer chose scissors.
    You win!

A tie.

Input:

```text
paper
```

Output:

    Choose rock, paper, or scissors: paper
    The computer chose paper.
    It is a tie!

A move the program does not know.

Input:

```text
banana
```

Output:

    Choose rock, paper, or scissors: banana
    The computer chose rock.
    That is not a valid choice.

## Files

Starter and finished versions are in `projects/rock-paper-scissors/`:

- `starter.go` — the prompt is written, with TODO comments for the three steps.
  It runs as it is, and prints one placeholder line, which you replace.
- `finished.go` — a working version. Read it after you try yours.

Run with:

```bash
go run projects/rock-paper-scissors/starter.go
```

## Hints

- `rand.IntN(3) + 1` from `"math/rand/v2"` gives `1`, `2`, or `3`. Write the line
  first and save, and VS Code adds the import. Turn the number into a word with
  a `switch`.
- Declare the word before the `switch` with `var computer string`, and assign it
  with `=` inside each case. A variable declared with `:=` inside a case would be
  gone by the end of the case: the block rule Chapter 16 showed for `if` and
  `else` applies to each `case` too.
- Trim what the player types with `strings.TrimSpace`, as always. Without it,
  the line ending stays in `player` and no move ever matches. Typing `Rock`
  with a capital also matches nothing; `strings.ToLower` from Chapter 14 turns
  it into `rock`.
- Check for an invalid choice first: if the typed word is none of the three, say
  so. `player != "rock" && player != "paper" && player != "scissors"` is true only
  when none match.
- The win test is three cases joined with `||`, each an `&&` of the two moves, like
  `player == "rock" && computer == "scissors"`. That line gets long, so split it.
  End each line with `||`, because Go ends a statement at a line break that could
  finish one:

```go
} else if (player == "rock" && computer == "scissors") ||
	(player == "paper" && computer == "rock") ||
	(player == "scissors" && computer == "paper") {
```

## What you cannot use yet

- Slices (Part 5). Three `case` lines replace a list of choices.
- Your own functions (Part 5). The whole game fits inside `main`.
- Loops, unless you add the play-again feature in the stretch below.

## A bigger challenge (optional)

- **Play again.** Wrap the game in a bare `for`, and stop with `break` when the
  player types `quit` instead of a move. Make the `reader` once, before the loop.
- **Keep score.** Track wins and losses in two variables and print the tally after
  each round.

Neither is required to finish the project.

## Done?

When the game takes your move, picks its own, and announces the right result for
ties, wins, losses, and invalid input, you are done. On to
[Chapter 21 — Functions](21-functions-and-errors.html), the start of
Part 5.
