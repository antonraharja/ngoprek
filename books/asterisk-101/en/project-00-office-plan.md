# Part 1 mini-project: Office plan

Before anybody installs a phone system, somebody has to decide what it
should do. This project is on paper. The plan you write here is the one
you build in the rest of the book.

## What to build

A plan for an office, a shop, a school, or your own home, with six parts:

1. **People and phones.** Each phone gets an account (101, 102, ...) and
   an extension (5501, 5502, ...). At least four phones in at least three
   groups, for example office, store and warehouse.
2. **Numbers that are not a phone**: the office number, a test number,
   voicemail, a meeting room.
3. **Who may call what.** A table with one row per group. Write yes or no
   in every cell.
4. **What happens to a call from outside**, step by step, during office
   hours and outside them.
5. **The network**: the addresses of the router, the server and the
   phones.
6. **Calls at the same time**: an estimate for the busiest moment.

## Files

In `projects/00-office-plan/`:

- `projects/00-office-plan/starter.md`: the empty tables. Copy it and fill
  it in.
- `projects/00-office-plan/finished.md`: the plan of the shop that this
  book uses as its example. Look at it after you have written yours.

## Hints

- Keep extensions of the same length, and leave room. With 55XX you can
  have a hundred numbers.
- Give extensions a different number than the accounts. If somebody gets
  a new phone or moves to another desk, you change what an extension
  rings, not what everybody has to dial.
- Choose one digit for calls to the outside world, and let no extension
  start with it. This book uses 9.
- Emergency numbers have no "no" in their column. Every phone can dial
  them.
- A phone that visitors can reach should not be able to make expensive
  calls.

## What you cannot use yet

Nothing is missing. If you do not know how Asterisk will do something,
write down *what* should happen. The *how* comes later.

## Done?

Give the plan to someone else and ask them three questions: what happens
when the warehouse dials a mobile number? What does a caller hear on
Sunday? What does 5502 ring? If they find the answers in your plan, it is
finished. Continue with
[Chapter 5](05-installing-asterisk.html).
