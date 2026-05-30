# 0C. The three building blocks — Homework solutions

## Problem 1 — Spot the pattern

**Sample answers.**

1. **Counting the marbles in a jar** — *repetition*. You look at
   one marble, add 1 to a count, then look at the next, and the
   next, until there are none left.
2. **Deciding whether you can afford a new game** — *decision*. The
   question is *is the price less than my savings?*. Yes leads to
   buy; no leads to wait.
3. **Following a recipe with no choices in it** — *sequence*. Each
   step happens once, in order.
4. **Asking the user to enter a number until they type a valid one**
   — *repetition* on the outside (keep asking), with a *decision*
   inside (was the answer valid?). The repetition is the main
   pattern.
5. **Printing each name on a class list** — *repetition*. The
   pattern is "for each name, print it". The list might have 20
   names or 200; the loop runs once per name.

**Common mistakes.**

- Calling everything a decision because there is an *if* in the
  description. *If* often appears inside a loop without being the
  main pattern. Ask: *would this stop after one round, or keep
  going?* If it keeps going, repetition is the main pattern.

## Problem 2 — Sequence only

**Sample answer.**

```
              ( Start )
                  |
                  v
      [ Take a slice of bread from the loaf ]
                  |
                  v
      [ Put the slice in the toaster ]
                  |
                  v
      [ Push the toaster lever down ]
                  |
                  v
      [ Wait until the toast pops up ]
                  |
                  v
      [ Take the toast out ]
                  |
                  v
      [ Spread butter on the toast ]
                  |
                  v
              ( Done )
```

**Common mistakes.**

- Sneaking in a question. *Is the toast brown enough?* is a
  diamond, and this problem said no diamonds. Trust the toaster to
  pop up on its own.

## Problem 3 — Sequence and decision

**Sample answer.**

```
              ( Start )
                  |
                  v
      [ Brush teeth ]
                  |
                  v
      [ Put on pyjamas ]
                  |
                  v
      [ Climb into bed ]
                  |
                  v
        { Is it a school night? }
          /                  \
         yes                  no
         /                    \
        v                      |
   [ Set the alarm ]            |
        |                      |
        +-----------+----------+
                    |
                    v
            [ Turn out the light ]
                    |
                    v
                ( Sleep )
```

**Common mistakes.**

- Putting *turn out the light* on only one branch. Both branches
  end the same way, so the step belongs *after* the branches join,
  not inside one of them.

## Challenge — All three patterns

**Sample answer.** The labels in `< >` brackets mark which pattern
each region is.

```
                    ( Start )
                        |
                        v
   < Sequence >  [ Fill the food bowl ]
                        |
                        v
                [ Fill the water bowl ]
                        |
                        v
                [ Set call count to 0 ]
                        |
                        v
   < Loop >      +---> { Has the pet arrived? }
                 |          |
                 |          +---yes---> [ Pet showed up ]
                 |          |                  |
                 |          no                 |
                 |          |                  |
                 |          v                  |
                 |   { Is call count 5? }      |
                 |          |                  |
                 |          +---yes--> [ Gave up ]
                 |          |                  |
                 |          no                 |
                 |          |                  |
                 |          v                  |
                 |   [ Call the pet ]          |
                 |          |                  |
                 |          v                  |
                 |   [ Add 1 to call count ]   |
                 |          |                  |
                 +----------+                  |
                                               |
                        +----------------------+
                        |
                        v
   < Decision >  { Did the pet show up? }
                  /                \
                yes                 no
                /                    \
               v                      v
        [ Give the pet a treat ]   [ Put the food away ]
                \                    /
                 \                  /
                  \                /
                   v              v
                       ( Done )
```

This flowchart has every pattern:

- A **sequence** at the top fills the bowls and starts the counter.
- A **loop** in the middle calls the pet up to five times, with a
  small decision inside it (*has the pet arrived?* and *is call
  count 5?*).
- A **decision** at the bottom checks what happened and either
  treats the pet or puts the food away.

The two paths inside the loop both lead out to the same place
(the decision at the bottom), so the rest of the program runs the
same way regardless of how the loop ended.

**Common mistakes.**

- The hardest part is the *two ways out of the loop*. One way is
  the pet showed up. The other way is the counter hit 5. Forgetting
  either one is a bug — the loop either never ends, or it gives up
  too early.
- Losing track of "did the pet show up?" after the loop. In code
  you would store the answer in a variable. On paper, label the
  arrow leaving the loop so the bottom decision knows what to
  check.

## Done?

You can now spot the three building blocks in any plan. The next two
chapters sharpen the reading side of the same skill: **Tracing a
program by hand** teaches you to work out what code does on paper, and
**Naming and decomposition** teaches you to keep a program clear enough
to trace in the first place. Then the Part 0 mini-project ties the
planning skills together.
