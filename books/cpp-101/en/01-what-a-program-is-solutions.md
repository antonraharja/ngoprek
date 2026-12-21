# 01. What a program is — Homework solutions

## Problem 1 — Input, work, output

**How to think about it.** Start with the output, because it is what the
program exists for. Then ask what the program must be given to produce
it: that is the input. The work is whatever turns one into the other.
If you cannot say how the output follows from the input, something is
missing from one of the columns.

| Program | Input | Work | Output |
|---|---|---|---|
| Vending machine | coins, a button | compare the money with the price, work out the change | the drink, the change |
| Music player | a song file, the play button | decode the file | sound |
| Login page | a username and a password | look up the user, compare the password | the account page or an error |

Your wording will differ. Check that nothing appears in the output that
could not be worked out from the input.

The vending machine also needs the price of each drink. That is not
typed by the customer, but the program still has to get it from
somewhere: someone stored it in the machine. Information the program
keeps, such as prices or the list of users, counts as input too. It is
only input from a different place.

The login page shows that the output can be one of several things. The
work contains a decision: if the password matches, show the account
page, otherwise show an error. Writing "the account page" alone would
leave out half of what the program does.

**Common mistakes.**

- Listing the work as output: "checks the password" is something the
  program does, not something it produces.
- Forgetting the error cases. A vending machine also has to handle too
  little money, and a login page a wrong password.

## Problem 2 — Trace it

**How to think about it.** Inside the loop there are two steps, and the
order matters: `a` changes first, and then the new `a` is added to `b`.
After each round, ask the question again with the new value of `a`.

| Step | `a` | `b` | Is `a` greater than 4? |
|---|---|---|---|
| start | 10 | 0 | yes |
| after round 1 | 8 | 8 | yes |
| after round 2 | 6 | 14 | yes |
| after round 3 | 4 | 18 | no, stop |

It shows **18**.

Check the result another way: the values added to `b` were 8, 6 and 4,
and 8 + 6 + 4 = 18.

**A wrong trace.** Here is the trace someone gets when they add `a`
before subtracting, which is the opposite of what the pseudocode says:

| Step | `a` | `b` | Is `a` greater than 4? |
|---|---|---|---|
| start | 10 | 0 | yes |
| after round 1 | 8 | 10 | yes |
| after round 2 | 6 | 18 | yes |
| after round 3 | 4 | 24 | no, stop |

It shows 24. The number of rounds is the same, so the mistake does not
show in the shape of the table. Only the order of the two steps is
different. This is why a trace must follow the lines in the order they
are written.

**Common mistakes.**

- Adding the old `a`. The subtraction comes first, so the first number
  added is 8, not 10.
- Doing a fourth round. 4 is not greater than 4.

## Problem 3 — A ticket machine

**How to think about it.** There are two separate decisions, the age and
the day. "Less than their usual price" tells you the order: work out the
usual price first.

    ask for the age
    ask for the day
    price = 40000
    if the age is less than 12:
        price = 20000
    if the day is Monday:
        subtract 5000 from price
    show price

The two `if` lines are not inside each other. Each one is asked every
time, whatever the answer to the other one was. That is what lets a
child on a Monday get both discounts.

Check all four cases. With two yes-or-no questions there are exactly
four combinations, so a table can cover every one of them:

| Age under 12? | Monday? | `price` after the age rule | `price` shown |
|---|---|---|---|
| no | no | 40000 | 40000 |
| yes | no | 20000 | 20000 |
| no | yes | 40000 | 35000 |
| yes | yes | 20000 | 15000 |

Also check the edge of the age rule. A 12-year-old is not "under 12",
so pays 40000. If the cinema meant 12-year-olds to pay half too, the
question would be "at most 12". This is the same kind of decision as
"at most" and "less than" in the chapter's off-by-one example.

**Common mistakes.**

- Writing the Monday rule as the "otherwise" of the age rule. Then a
  child never gets the Monday discount.
- Putting the Monday rule before the age rule. `price = 20000` then
  replaces the reduced price, so a child pays 20000 on Monday instead
  of 15000.
- Writing `price = 35000` for Mondays instead of subtracting. That is
  right for adults and wrong for children, who would pay 35000.

## Challenge — Find the largest

**How to think about it.** You can only remember one thing: the largest
card seen so far. Each new card either beats it or does not.

    largest = the first card
    while there are cards left:
        take the next card
        if the card is greater than largest:
            largest = the card
    show largest

With 4, 9, 2:

| Step | card | `largest` | Cards left? |
|---|---|---|---|
| start | 4 | 4 | yes |
| round 1 | 9 | 9 | yes |
| round 2 | 2 | 9 | no, stop |

With -5, -3:

| Step | card | `largest` | Cards left? |
|---|---|---|---|
| start | -5 | -5 | yes |
| round 1 | -3 | -3 | no, stop |

It shows 9, then -3.

**A wrong attempt.** Starting from 0 looks natural, because 0 is often
where a count starts:

    largest = 0
    while there are cards left:
        take the next card
        if the card is greater than largest:
            largest = the card
    show largest

| Step | card | `largest` | Cards left? |
|---|---|---|---|
| start | | 0 | yes |
| round 1 | -5 | 0 | yes |
| round 2 | -3 | 0 | no, stop |

It shows 0, a number that is not on any card. With 4, 9, 2 the same
plan shows 9, which is right. A plan that works for one set of inputs
can still be wrong, and you only find out by trying inputs of a
different kind. Negative numbers, a single card, and all cards equal
are good ones to try.

**Common mistakes.**

- Starting with `largest = 0`. It works for the first pile and fails for
  the second, because no card beats 0. Start from a real card.
- Not thinking about an empty pile. With no cards there is no first
  card and no largest number. A complete plan says what to do then, for
  example "say that the pile is empty".

## Answers to the Try this boxes

The Try this boxes in later chapters are answered by compiling and
running the changed program. The ones in this chapter are on paper, so
here are possible answers.

**An app and a button.** Any app works. For a music player, the input
is the songs stored on the phone and your taps, the work is finding the
chosen song and turning the file into sound, and the output is the
sound and the song's title on the screen. For the play button alone,
the input is one tap and the song that is selected, the work is
starting that song, and the output is the sound plus the button
changing to a pause button. One button is a small program with the same
outline as the whole app.

**Five guesses.** Add a count of the guesses, start it at 0, add 1
after each guess, and stop when it reaches 5:

    pick a secret number
    guesses = 0
    repeat:
        ask for a guess
        add 1 to guesses
        if the guess equals the secret:
            say "correct" and stop
        otherwise:
            say "too high" or "too low"
            if guesses equals 5:
                say "no guesses left" and stop

The count is checked only on the "otherwise" side, so a correct fifth
guess still wins.

**At most 5.** The loop runs five rounds and shows 15, which is
1 + 2 + 3 + 4 + 5. The last row of the trace is `number` 6, `total` 15.
