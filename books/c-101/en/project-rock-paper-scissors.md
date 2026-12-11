# Part 4 mini-project: Rock-Paper-Scissors

The second Part 4 project is a classic game. You type rock, paper or
scissors, the computer picks at random, and the program decides who won
the round. It keeps playing and keeping score until you quit. It uses
random numbers, string comparison, `switch`, `if` chains with `&&` and
`||`, and a loop with a counter for each outcome.

## What to build

A program that, when run:

1. Prints short instructions.
2. Repeatedly:
    - prompts for a move and reads it,
    - accepts `r`, `p`, `s` or the words `rock`, `paper`, `scissors`, in
      upper or lower case,
    - stops the loop on `q` or `quit`, or at the end of input,
    - prints a message for anything else and asks again,
    - picks the computer's move at random and prints it,
    - prints the result of the round and the score so far.
3. After the loop, prints the final score and who won the match.

The rules are the usual ones:

- rock beats scissors,
- paper beats rock,
- scissors beats paper,
- the same move on both sides is a tie.

A session:

    Rock-Paper-Scissors. Type r, p or s (or rock, paper, scissors).
    Type q or quit to stop.

    Your move: r
    The computer plays rock.
    A tie.
    Score: you 0, computer 0, ties 1

    Your move: Paper
    The computer plays paper.
    A tie.
    Score: you 0, computer 0, ties 2

    Your move: banana
    Type r, p, s or q.

    Your move: s
    The computer plays rock.
    The computer wins this round.
    Score: you 0, computer 1, ties 2

    Your move: ROCK
    The computer plays scissors.
    You win this round.
    Score: you 1, computer 1, ties 2

    Your move: quit

    Final score: you 1, computer 1, ties 2
    The match is a draw.

The computer's moves are random, so your sessions will differ.

## Files

The starter and finished versions are in `projects/rock-paper-scissors/`:

- `starter.c`: the includes, the instructions and one prompt, with TODO
  comments for the rest. It compiles and runs as it is: it reads one move
  and prints one placeholder line, which you replace.
- `finished.c`: a working version. Look at it after trying yours.

In the terminal, in your `~/c-work` folder, compile and run your
version with:

    gcc -std=c17 -Wall -Wextra -pedantic -o rps projects/rock-paper-scissors/starter.c
    ./rps

## Hints

- **One loop, two exits.** `while (true)` with `break` on `q`, `quit` and
  the end of input (`fgets` returns `NULL`). The final score is printed
  after the loop, so it appears however the loop ended.
- **Lower case first.** Remove the newline, then turn the whole line into
  lower case with a loop over its characters, `line[i] = tolower(line[i]);`
  (Chapter 13). After that, `Rock`, `ROCK` and `rock` are the same text.
- **One `char` per move.** Turn the player's answer into `'r'`, `'p'` or
  `'s'` with an `if` / `else if` chain and `strcmp(...) == 0`, two
  comparisons per move joined with `||`. The rest of the program then
  compares single characters, not strings. Declare the `char` before the
  chain, so that it still exists after it.
- **Unknown answers.** The last `else` prints a message and `continue`s,
  so nothing below it runs for that answer.
- **The computer's move.** `rand() % 3` gives `0`, `1` or `2`. A `switch`
  on it sets the computer's `char` and prints the move as a word. Every
  `case` ends with `break`; without it, the next case runs too
  (Chapter 16). Here `break` leaves only the `switch`, not the loop.
- **The result.** First test for a tie, `player == computer`. Then test
  the three winning pairs, each an `&&`, joined with `||`. Anything else
  is a loss. The condition is long; C lets you split it over several
  lines, with the operator at the end of each line:

```c
} else if ((player == 'r' && computer == 's') ||
           (player == 'p' && computer == 'r') ||
           (player == 's' && computer == 'p')) {
```

- **The score.** Three counters, set to `0` before the loop. Each round
  adds 1 to exactly one of them.

## What you cannot use yet

- An array of move names, such as a list of `"rock"`, `"paper"` and
  `"scissors"` picked by number (Chapter 23). The `switch` prints the
  name instead.
- Functions of your own (Chapter 21). Without them, the move check and
  the result check are written out in `main`.

## A bigger challenge (optional)

- **Best of five.** End the match as soon as one side has won three
  rounds, and say who won.
- **Lizard and Spock.** Add the two extra moves of "Rock, Paper,
  Scissors, Lizard, Spock": lizard beats Spock and paper, Spock beats
  scissors and rock, and each loses to the remaining two. The win test
  grows from three pairs to ten.
- **Streak.** Track the longest run of rounds the player won in a row,
  and print it with the final score.

None of these is required to consider the project finished.

## Done?

When the game accepts every form of move, rejects unknown answers, picks
its own move, announces the right result for ties, wins and losses, and
prints the final score when you quit, Part 4 is complete. On to
[Chapter 21 — Functions](21-functions.html), the start of Part 5.
