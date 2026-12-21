# Part 1 mini-project: A flowchart for a real program

The first mini-project has no code. It is a flowchart, drawn on
paper, for a real program — proof that you can plan a whole program
before writing it, using the three patterns from Chapter 3.

## What to build

Pick one of the following:

- A small game (Rock-Paper-Scissors, Hangman, a memory game).
- A daily routine (your morning, your bedtime, getting ready for
  school).
- A chore with a clear stopping point (washing the dishes, walking
  every dog in the house, watering every plant on a shelf).

Draw a flowchart for it on one sheet of paper. It must contain
**all three** patterns from Chapter 3:

- **Sequence:** at least two actions in a row.
- **Decision:** at least one diamond with a yes-branch and a
  no-branch.
- **Repetition:** at least one arrow that points back to an earlier
  step.

That is the whole spec. There is no starter file — just paper, a
pencil, and an eraser.

## Worked example: Number Guessing Game

The Number Guessing Game from Part 4 (which you will code in the
[Part 4 mini-project](project-03-number-guess.html)) has all three patterns. Its flowchart looks like this:

```flowchart
N start oval 0 1 Start
N pick action 1 1 Pick a random number|1 to 100
N seta action 2 1 Set attempts to 0
N ask action 3 1 Ask the player for a guess
N addr action 4 1 Add 1 to attempts
N qlow decision 5 1 Is the guess too low?
N low action 6 1 Say "too low"
N qhigh decision 7 2 Is the guess too high?
N high action 8 2 Say "too high"
N correct action 9 3 Say "correct!" and|show attempts
N done oval 10 3 Done
E start pick
E pick seta
E seta ask
E ask addr
E addr qlow
E qlow low label=yes
E qlow qhigh label=no
E qhigh high label=yes
E qhigh correct label=no
E correct done
E low ask route=back
E high ask route=back
```

Find the three patterns:

- **Sequence:** *pick a random number → set attempts to 0* runs
  before the loop, and *ask for a guess → add 1 to attempts* sits at
  the top of the loop body.
- **Decision:** *is the guess too low?* and *is the guess too
  high?* are two decisions. The yes branch of each loops back; the third
  path (neither low nor high) reaches *Done*.
- **Repetition:** the long arrow on the left, going back from
  *Say "too low"* and *Say "too high"* up to *Ask the player for
  a guess*, is a loop. The *correct!* case is the exit.

When you read that project's code, you will recognize this shape. The
finished program adds a check that you typed a number; the core is this
(you will learn every word here by Part 4):

```python
while True:
    guess = int(input("Guess: "))
    attempts = attempts + 1
    if guess < target:
        print("Too low.")
    elif guess > target:
        print("Too high.")
    else:
        word = "attempt" if attempts == 1 else "attempts"
        print(f"Correct! You got it in {attempts} {word}.")
        break
```

The `while True` with a `break` is the loop arrow. The `if/elif/else` is
the two decisions. The lines between are the sequence in the loop
body. The flowchart became code, almost step for step.

## How to check your own flowchart

When you finish, read it aloud while tracing your finger along
every arrow. It should sound like an instruction sheet for a
careful but clueless friend. If it sounds natural, the flowchart is
probably good. If it skips a step, your finger snags right there.

Also check:

- Does every arrow eventually reach an end (a Done or End oval)?
- Does every diamond have **two** arrows leaving it (one yes, one
  no)?
- Does the loop's question include something that changes inside
  the loop body? If the question never gets a new answer, the loop
  never ends.

## Done?

When your flowchart passes the *read it out loud* test and has all
three patterns, you are done. Show it to someone if you want —
explaining your own flowchart is a great test of whether you
understood it.

The next chapter — [Chapter 6 — Setup](06-setup.html) — installs
Python and a code editor on your Windows or Ubuntu computer. After that, you
start turning flowcharts into real code.
