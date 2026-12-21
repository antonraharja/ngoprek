# Part 4 second mini-project: Rock-Paper-Scissors

The second Part 4 project is a classic game, played as a match: first
to win 3 rounds takes the game. You type rock, paper, or scissors; the
computer picks at random; the program decides each round and keeps the
score. It needs more pieces than the Number Guessing Game: a loop that
ends on a score, input cleaned with `.strip()` and `.lower()`, a check
before the computer moves, and `and`/`or` to decide the winner.

## What to build

A program that, when run:

1. Plays rounds until you or the computer has won 3 of them.
2. In each round:
    - Asks you for a move. ` Rock ` and `ROCK` count as `rock`.
    - If the move is not `rock`, `paper`, or `scissors`, says so and
      asks again. The computer does not pick until the move is valid.
    - Picks the computer's move at random and prints it.
    - Prints the result of the round: a tie, a win, or a loss. A tie
      scores nothing.
    - Prints the score.
3. After the last round, prints who won the game.

The winning rules are the usual ones:

- rock beats scissors,
- paper beats rock,
- scissors beats paper.

A typical game:

Input:

```text
 Rock 
lizard
rock
paper
rock
PAPER
```

Output:

```text
Rock-Paper-Scissors. First to 3 wins.
Your move (rock, paper, scissors):  Rock 
The computer chose rock.
Tie. Nobody scores.
Score: you 0, computer 0
Your move (rock, paper, scissors): lizard
Please type rock, paper or scissors.
Your move (rock, paper, scissors): rock
The computer chose scissors.
You win this round.
Score: you 1, computer 0
Your move (rock, paper, scissors): paper
The computer chose rock.
You win this round.
Score: you 2, computer 0
Your move (rock, paper, scissors): rock
The computer chose paper.
The computer wins this round.
Score: you 2, computer 1
Your move (rock, paper, scissors): PAPER
The computer chose rock.
You win this round.
Score: you 3, computer 1
You win the game!
```

## Files

Starter and finished versions are in `projects/03a-rock-paper-scissors/`:

- `starter.py`: the scores, the first message, and TODO comments for
  the six steps.
- `finished.py`: a working version. Read it after you try yours.

From your working folder (`C:\Workspace\Python\` on Windows,
`~/Workspace/Python/` on Ubuntu), run:

```bash
python projects/03a-rock-paper-scissors/starter.py
```

Open `starter.py` in VS Code, replace each TODO with code, and run it
after each step.

## Hints

- The loop runs while neither player has 3 points:
  `while player_score < 3 and computer_score < 3:`. When one score
  reaches 3, the condition is False and the loop ends by itself; no
  `break` needed.
- `input(...).strip().lower()` removes spaces at both ends, then turns
  every letter into lowercase (Chapters 12 and 14).
- Check the move first: `player != "rock" and player != "paper" and
  player != "scissors"` is true only when it matches none of the three.
  Then `continue` (Chapter 18) goes back to the top of the loop and asks
  again. Because the check comes before the computer's pick, the
  computer never shows a move for an invalid round.
- `import random` at the top of the file. `random.randint(1, 3)` gives
  `1`, `2`, or `3`. Turn it into a word with `if`/`elif`/`else`.
- The win test is three cases joined with `or`, each an `and` of the two
  moves, like `player == "rock" and computer == "scissors"`.
- A comparison gives `True` or `False`, and that value can be stored
  in a variable like any other: after
  `rock_wins = player == "rock" and computer == "scissors"`, `rock_wins`
  holds `True` or `False`. Three such variables keep the `elif` line
  short: `elif rock_wins or paper_wins or scissors_wins:`.
- `player_score = player_score + 1` adds one to the score, the same
  counter step as in Chapter 20.

## What you cannot use yet

- Lists (Part 5). Three `if` branches replace a list of choices.
- Your own functions (Part 5). The whole game fits in one script.

## A bigger challenge (optional)

- **Play again.** After a game ends, ask `Play again? (y/n)`. Put the
  whole game inside a second `while True:` loop, set both scores back
  to `0` at the start of each game, and `break` when the answer is not
  `y`.
- **Choose the length.** Ask how many wins a game needs (1 to 5), using
  the ask-until-valid loop from Chapter 18, and use that number instead
  of 3.
- **Shortcuts.** Accept `r`, `p` and `s` as well as the full words.

None of these is required to finish the project.

## Done?

When the game takes your moves, ignores invalid ones, keeps the right
score, and ends when someone reaches 3, you are done. That completes
Part 4. On to [Chapter 21 — Functions](21-functions.html), the start of
Part 5.
