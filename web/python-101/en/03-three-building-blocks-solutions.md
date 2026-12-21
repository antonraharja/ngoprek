# 03. The three building blocks — Homework solutions

## Problem 1 — Spot the pattern

**How to think about it.** For each scenario ask two questions. Does
it stop after one round, or keep going? If it keeps going, it is
repetition. Does it choose between paths? Then it is a decision. If
neither, it is a sequence.

**Sample answers.**

1. **Counting the marbles in a jar** — *repetition*. Look at one
   marble, add 1 to a count, then the next, and the next, until
   none are left.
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
   pattern is "for each name, print it". Whether the list has 20
   names or 200, the loop runs once per name.

**Common mistakes.**

- Calling everything a decision because the description has an *if*.
  *If* often sits inside a loop without being the main pattern. Ask:
  *would this stop after one round, or keep going?* If it keeps
  going, the main pattern is repetition.

## Problem 2 — Sequence only

**How to think about it.** Make the cereal in your head and write
each thing your hands do as one box. No box may ask a question: where
you would want to check something, use a fixed amount instead.

**Sample answer.**

```flowchart
N s oval 0 0 Start
N a action 1 0 Take a bowl|from the cupboard
N b action 2 0 Pour one cup of cereal|into the bowl
N c action 3 0 Pour half a cup of milk|over the cereal
N d action 4 0 Put a spoon in the bowl
N e action 5 0 Put the cereal box|and the milk away
N f oval 6 0 Done
E s a
E a b
E b c
E c d
E d e
E e f
```

**Common mistakes.**

- Sneaking in a question. *Is there enough milk?* is a diamond, and
  this problem said no diamonds. Pour a fixed amount instead.
- Writing *pour cereal until the bowl is full*. *Until* means a loop.
  A fixed amount keeps it a sequence.

## Problem 3 — Sequence and decision

**How to think about it.** First write the steps you do every night.
The one step that only happens on school nights goes on the *yes*
branch. The step both paths share, *turn out the light*, goes after
the two paths join.

**Sample answer.**

```flowchart
N s oval 0 1 Start
N a action 1 1 Brush teeth
N b action 2 1 Put on pajamas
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
E alarm light route=down
E q light label=no
E light sleep
```

**Common mistakes.**

- Putting *turn out the light* on only one branch. Both branches
  end the same way, so the step belongs *after* they join, not
  inside one of them.

## Challenge — All three patterns

**How to think about it.** Build it in three pieces, top to bottom.
First the setup sequence. Then the loop: it needs a counter, like the
push-up loop in Chapter 2, plus a second question for the pet, so it
has two ways out. Last, the decision, which runs after both ways out
have joined.

**Sample answer.** This flowchart uses all three patterns at once: a
**sequence** of setup steps at the top, a **loop** in the middle that
keeps calling the pet, and a **decision** at the end about the treat.

```flowchart
N s oval 0 1 Start
N f1 action 1 1 Fill the food bowl
N f2 action 2 1 Fill the water bowl
N setc action 3 1 Set call count to 0
N q1 decision 4 1 Has the pet arrived?
N q2 decision 5 1 Is call count 5?
N call action 6 1 Call the pet
N addc action 7 1 Add 1 to call count
N q3 decision 8 2 Did the pet show up?
N treat action 9 1 Give the pet a treat
N away action 9 3 Put the food away
N done oval 10 2 Done
E s f1
E f1 f2
E f2 setc
E setc q1
E q1 q3 label=yes
E q1 q2 label=no
E q2 q3 label=yes
E q2 call label=no
E call addc
E addc q1 route=back
E q3 treat label=yes
E q3 away label=no
E treat done
E away done
```

Every pattern is here:

- A **sequence** at the top fills the bowls and starts the counter.
- A **loop** in the middle calls the pet up to five times, with two
  small decisions inside it (*has the pet arrived?* and *is call
  count 5?*). A *yes* to either one leaves the loop.
- A **decision** at the bottom checks what happened and either
  treats the pet or puts the food away.

Both paths out of the loop lead to the same place (the decision at
the bottom), so the rest of the program runs the same way no matter
how the loop ended.

**Common mistakes.**

- The hardest part is the *two ways out of the loop*: the pet
  showed up, or the counter hit 5. Forget either one and it is a
  bug — the loop never ends, or it gives up too early.
- Losing track of "did the pet show up?" after the loop. The two
  exits join, so the bottom diamond has to ask again. In code you
  would keep the answer in a variable (a name that holds a value,
  Chapter 11) so you do not have to ask twice.

## Done?

You can now spot the three building blocks in any plan. The next two
chapters sharpen the reading side of the same skill: **Tracing a
program by hand** shows you how to work out what code does on paper,
and **Naming and decomposition** shows you how to keep a program
clear enough to trace at all. Then the Part 1 mini-project ties the
planning skills together.
