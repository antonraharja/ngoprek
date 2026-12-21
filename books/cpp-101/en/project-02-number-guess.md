# Part 3 mini-project: Number Guess

This is the game from the flowchart in Chapter 1, with two additions:
a limit of seven guesses, and a question whether to play again. The
program picks a number, and the player has seven guesses to find it.

The project uses everything from Part 3: decisions for the hints,
a loop for the guesses, a second loop around the whole game, input
checking from Chapter 10, and random numbers from Chapter 11. It is
small enough to finish in an afternoon, and large enough that building
it all at once and then testing usually goes wrong. Build it in stages.

## What to build

A game might look like this, with input such as `abc` handled properly.

Input:

```text
50
abc
25
37
n
```

Output:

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

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o number-guess projects/02-number-guess/starter.cpp
./number-guess
```

The starter already creates the generator and picks `secret`. It also
prints the secret, so that you can test your hints. Remove that line
when the game works.

## Plan first

Before typing, write down which variables the game needs and where each
one is created. That decides a lot of the structure:

| Variable | Holds | Created |
|---|---|---|
| `secret` | the number to find | at the start of each game |
| `guess` | the number just typed | in each round |
| `used` | how many guesses count so far | at the start of each game |
| `found` | whether the number was found | at the start of each game |
| `again` | whether to play another game | once, before the outer loop, as `true` |
| `answer` | the word typed after "Again?" | at the end of each game |

The rule from Chapter 11 applies: a variable that must start fresh for
each game is created inside the outer loop, at the top. If `used` were
created once, before the outer loop, the second game would start with
the guesses of the first one already used up.

The generator and the distribution are created once, before both
loops. Each game only asks them for a new number. Chapter 11 showed
what happens when a generator is created in a loop.

## Build it in steps

Compile and test after each step:

1. One guess, with "correct", "too low" or "too high".
2. A loop that repeats until the guess is right.
3. A counter, and the limit of seven.
4. The input check from Chapter 10.
5. A second loop around everything, for "Again?".

### Step 1: one guess

Read one number and compare it with `secret`. That is an `if`, an
`else if` and an `else`, as in Chapter 9. Which comparison goes first
does not matter here, because the three cases do not overlap: a number
is equal, smaller or larger, never two of them.

Test it three times: once with the secret itself, once with a smaller
number, once with a larger one. The printed secret tells you what to
type.

### Step 2: repeat until correct

Put the read and the comparison in a loop. You do not know how many
rounds it takes, so this is a `while`. It ends when the guess is right,
so you need something the condition can look at. A `bool found`,
created before the loop and set in the "correct" branch, works well.

Test it by typing a few wrong numbers and then the right one. The loop
must end after the right one, and not before.

### Step 3: count and limit

Add `used`, start it at 0, and add 1 after each guess. Now two things
can end the loop. Write both in the condition, and after the loop,
check `found` to know which of the two happened.

Test both endings: find the number in a few guesses, and also type
seven wrong numbers on purpose. After the seventh, the game must stop
and show the number. Also check the edge: a correct seventh guess must
count as found, not as "out of guesses".

### Step 4: bad input

Type `abc` in the game from step 3. Without a check, the read fails,
and every later read fails at once, so the loop runs out of guesses
without waiting for you. Copy the repair from Chapter 10: test the read,
`clear`, `ignore`, and handle the end of the input.

A failed read must not count as a guess, and neither must a number
outside 1 to 100. `continue` is useful here: it goes straight back to
the top of the loop and skips the code that adds 1 to `used`. That is
why the counter should be increased after the checks, not before.

Test with `abc`, with `0`, with `101`, with `1` and `100` (the edges,
which are valid), and with Ctrl + D, which must end the program cleanly
instead of looping.

### Step 5: play again

Put the whole game in an outer loop that runs while `again` is true.
Start `again` as `true`, so that the first game is played. Everything
that belongs to one game moves inside it: the new secret, `used`,
`found`, and the inner loop. Ask "Again?" at the very end of the outer
loop.

Read the answer into a `std::string`, not a `char`. A `char` takes only
one character: after `yes`, the `y` starts a new game and `es` is left
over, so the first guess of that game reads `es` and prints "That is
not a number". With a string, the whole word is read. Then look at its
first character, so that `y`, `Y` and `yes` all mean yes, and drop the
rest of the line with `ignore`, as in step 4. The read can also fail
when the input ends. Handle that as in the guess loop: print
`No more input.` and end the program.

Test two games in a row. The second must have a new secret and seven
fresh guesses. Answer `yes` once and `Y` once, then `n`, and also try
Ctrl + D at the "Again?" question.

## Hints

- Two things can end the inner loop: the number was found, or the
  guesses are used up. Write both in the condition:
  `while (!found && used < max_guesses)`.
- After the loop, `found` tells you which of the two it was.
- While testing, print the secret number or use a fixed seed.
- Use named constants for 1, 100 and 7, as the starter does for the
  range. Then the messages, the range check and the limit always agree,
  and a difficulty setting later only changes three lines.
- Use `std::format` from Chapter 8 for messages that contain numbers,
  such as "Guess 3: " or the first line of each game, which has three.

## Testing checklist

When all steps are done, run through this list once more. Each line
tests one requirement:

| Input | Expected |
|---|---|
| the secret on the first guess | correct, after 1 guess |
| seven wrong numbers | the secret is shown after the seventh |
| a correct seventh guess | counts as found |
| `abc` | "not a number", the guess number stays the same |
| `0` and `101` | "out of range", the guess number stays the same |
| `1` and `100` | accepted, with a hint |
| `y`, `Y` or `yes` after a game | a new game with a new secret, and "Guess 1" waits for input |
| `n` after a game | the program ends |
| Ctrl + D at any question | the program ends without looping |

The first line shows a small flaw that `finished.cpp` leaves in on
purpose: it prints `Correct, in 1 guesses.` Fix it in your own version,
with the conditional operator from Chapter 9, so that it prints
`1 guess`.

## Think about it

Seven guesses are always enough if you play well. Why? Guess the middle
of what is left each time, and the range halves: 100, 50, 25, 12, 6, 3,
1. This is **binary search**, and it is how a program finds a word among
a million sorted words in about twenty steps.

Each guess at least halves the numbers that are still possible. After
six halvings, 100 numbers are down to one, and the seventh guess names
it. Six guesses would not be enough for every secret: six guesses can
tell apart at most 63 numbers (1 + 2 + 4 + 8 + 16 + 32), and 100 is
more than that. Seven guesses cover 127,
so the limit of seven is exactly what a perfect player needs for 1 to
100.

A million is about 2 to the power 20, which is where "about twenty
steps" comes from. Doubling the list to two million adds only one more
step.

## Ideas to extend it

- Let the player choose a difficulty that sets the range and the number
  of guesses.
- Keep the best score over all the games of one run.
- Swap the roles: you think of a number and the program guesses.
- Warn the player who guesses a number that the earlier hints already
  ruled out, for example 60 after "Too high" for 50.

Next is [Chapter 12, Functions](12-functions.html).
