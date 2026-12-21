# 01. What a program is — Homework solutions

## Problem 1 — Input, work, output

| Program | Input | Work | Output |
|---|---|---|---|
| Vending machine | coins, a button | compare the money with the price, work out the change | the drink, the change |
| Music player | a song file, the play button | decode the file | sound |
| Login page | a username and a password | look up the user, compare the password | the account page or an error |

Your wording will differ. Check that nothing appears in the output that
could not be worked out from the input.

## Problem 2 — Trace it

| Step | `a` | `b` | Is `a` greater than 4? |
|---|---|---|---|
| start | 10 | 0 | yes |
| after round 1 | 8 | 8 | yes |
| after round 2 | 6 | 14 | yes |
| after round 3 | 4 | 18 | no, stop |

It shows **18**.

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

Check all four cases: adult 40000, child 20000, adult on Monday 35000,
child on Monday 15000.

**Common mistakes.**

- Writing the Monday rule as the "otherwise" of the age rule. Then a
  child never gets the Monday discount.
- Subtracting before halving, which gives a child 17500 on Monday.

## Challenge — Find the largest

**How to think about it.** You can only remember one thing: the largest
card seen so far. Each new card either beats it or does not.

    largest = the first card
    while there are cards left:
        take the next card
        if the card is greater than largest:
            largest = the card
    show largest

With 4, 9, 2 the value of `largest` goes 4, 9, 9. With -5, -3 it goes
-5, -3.

**Common mistakes.**

- Starting with `largest = 0`. It works for the first pile and fails for
  the second, because no card beats 0. Start from a real card.
