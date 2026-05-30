# Part 1 mini-project: A flowchart for a real program

The first mini-project of the book has no code in it. It is a
flowchart, drawn on paper, for a real program. The point is to
prove to yourself that you can plan a whole program — even one you
have not written yet — using the three patterns from Chapter 03.

## What to build

Pick one of the following:

- A small game (Rock-Paper-Scissors, Hangman, a memory game).
- A daily routine (your morning, your bedtime, getting ready for
  school).
- A chore with a clear stopping point (washing the dishes, walking
  every dog in the house, watering every plant on a shelf).

Draw a flowchart for it on a single sheet of paper. The flowchart
must contain **all three** patterns from the previous chapter:

- **Sequence:** at least two actions in a row.
- **Decision:** at least one diamond with a yes-branch and a
  no-branch.
- **Repetition:** at least one arrow that points back to an earlier
  step.

That is the whole spec. There is no starter file, because there is
no file. Use paper, a pencil, and an eraser.

## Worked example: Number Guessing Game

The Number Guessing Game from Part 4 (which you will write in code
in Chapter 17) has all three patterns. Its flowchart looks like
this:

```
                    ( Start )
                        |
                        v
        [ Pick a random number 1 to 100 ]
                        |
                        v
        [ Set attempts to 0 ]
                        |
                        v
        +---> [ Ask the player for a guess ]
        |             |
        |             v
        |     [ Add 1 to attempts ]
        |             |
        |             v
        |     { Is the guess too low? }
        |             |
        |             +---yes---> [ Say "too low" ]
        |             |                     |
        |             no                    |
        |             |                     |
        |             v                     |
        |     { Is the guess too high? }    |
        |             |                     |
        |             +---yes---> [ Say "too high" ]
        |             |                     |
        |             no                    |
        |             |                     |
        |             v                     |
        |     [ Say "correct!" and          |
        |       show attempts count ]      |
        |             |                     |
        |             v                     |
        |          ( Done )                  |
        |                                    |
        +------------------------------------+
```

Find the three patterns:

- **Sequence:** *pick a random number → set attempts to 0 → ask
  for a guess → add 1 to attempts* is a sequence at the top of
  the loop body.
- **Decision:** *is the guess too low?* and *is the guess too
  high?* are two decisions. Either branch eventually loops back.
  The third path (neither too low nor too high) reaches *Done*.
- **Repetition:** the long arrow on the left, going back from
  *Say "too low"* and *Say "too high"* up to *Ask the player for
  a guess*, is a loop. The exit from the loop is the *correct!*
  case.

When you read the Chapter 17 code for the Number Guessing Game, you
will recognise this exact shape:

    repeat
        attempts = attempts + 1
        io.write("Guess: ")
        guess = tonumber(io.read())
        if guess < target then
            print("Too low.")
        elseif guess > target then
            print("Too high.")
        else
            print("Correct! ...")
        end
    until guess == target

The `repeat ... until` is the loop arrow. The `if/elseif/else` is
the two decisions. The lines in between are the sequence inside
the loop body. The flowchart became code, almost step for step.

## How to check your own flowchart

When you finish drawing, read it aloud, tracing your finger along
every arrow. The reading should sound like an instruction sheet for
a careful but clueless friend. If it sounds natural, the flowchart
is probably good. If it skips a step, your finger will get confused
at that exact point.

Also check:

- Does every arrow eventually reach an end (a `( Done )` or `( End )`
  box)?
- Does every diamond have **two** arrows leaving it (one yes, one
  no)?
- Does the loop's question include something that actually changes
  inside the loop body? If the question never gets a new answer,
  the loop never ends.

## Done?

When the flowchart on your sheet of paper passes the *read it out
loud* test and contains all three patterns, the project is
complete. Show it to someone if you want — explaining your own
flowchart is a great test of whether you actually understood it.

The next chapter — [Chapter 06 — Setup](06-setup.html) — installs
Lua and a code editor on your Windows machine. From the chapter
after that, you start turning flowcharts into real code.
