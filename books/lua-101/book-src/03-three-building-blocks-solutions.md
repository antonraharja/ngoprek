# 03. The three building blocks — Homework solutions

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

```flowchart
N s oval 0 0 Start
N a action 1 0 Take a slice of bread|from the loaf
N b action 2 0 Put the slice in the toaster
N c action 3 0 Push the toaster lever down
N d action 4 0 Wait until the toast pops up
N e action 5 0 Take the toast out
N f action 6 0 Spread butter on the toast
N g oval 7 0 Done
E s a
E a b
E b c
E c d
E d e
E e f
E f g
```

**Common mistakes.**

- Sneaking in a question. *Is the toast brown enough?* is a
  diamond, and this problem said no diamonds. Trust the toaster to
  pop up on its own.

## Problem 3 — Sequence and decision

**Sample answer.**

```flowchart
N s oval 0 1 Start
N a action 1 1 Brush teeth
N b action 2 1 Put on pyjamas
N c action 3 1 Climb into bed
N q decision 4 1 Is it a school night?
N alarm action 5 0 Set the alarm
N light action 6 1 Turn out the light
N sleep oval 7 1 Sleep
E s a
E a b
E b c
E c q
E q alarm label=yes
E alarm light
E q light label=no
E light sleep
```

**Common mistakes.**

- Putting *turn out the light* on only one branch. Both branches
  end the same way, so the step belongs *after* the branches join,
  not inside one of them.

## Challenge — All three patterns

**Sample answer.** This flowchart has all three patterns at once: a
**sequence** of setup steps at the top, a **loop** in the middle that
keeps calling the pet, and a **decision** at the end about the treat.

```flowchart
N s oval 0 1 Start
N f1 action 1 1 Fill the food bowl
N f2 action 2 1 Fill the water bowl
N setc action 3 1 Set call count to 0
N q1 decision 4 1 Has the pet arrived?
N showed action 4 2 Pet showed up
N q2 decision 5 1 Is call count 5?
N gaveup action 5 3 Gave up
N call action 6 1 Call the pet
N addc action 7 1 Add 1 to call count
N q3 decision 8 1 Did the pet show up?
N treat action 9 0 Give the pet a treat
N away action 9 2 Put the food away
N done oval 10 1 Done
E s f1
E f1 f2
E f2 setc
E setc q1
E q1 showed label=yes
E q1 q2 label=no
E q2 gaveup label=yes
E q2 call label=no
E call addc
E addc q1 route=back
E showed q3 route=down
E gaveup q3 route=down
E q3 treat label=yes
E q3 away label=no
E treat done
E away done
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
to trace in the first place. Then the Part 1 mini-project ties the
planning skills together.
