# 01. What is programming? — Homework solutions

Part 1 homework has no `.py` files. The walkthroughs below show
example answers; yours will differ. What matters is spotting the
same kinds of things.

## Problem 1 — Spot the vague step

**Problem.** Find three vague steps in the tea recipe.

**How to think about it.** At each step, ask *what would the
computer not know?* It can't guess amounts, durations, or
preferences.

**Sample answer.**

- **Step 1: "Boil some water."** *Some* is vague. How much? A cup? A
  liter?
- **Step 4: "Make it the right strength."** *Right* is vague. How
  long does the tea bag stay in? Thirty seconds? Three minutes?
- **Step 5: "Add milk if you want."** *If you want* is vague. The
  computer has no wants. It needs a yes/no question, like *is milk on
  the request list?*

Any three are fine. Steps 2 ("Get a tea bag") and 3 ("Put it in a
mug") are tighter, but you could call them vague too — *which* tea
bag, *which* mug — and you'd be right.

**Common mistakes.**

- Naming a step that is already clear, like step 3, and giving no
  reason. Each answer needs the question the computer could not answer.
- Fixing the step without saying what is vague. The problem asks what
  the computer would *not* know, so name the missing amount, time or
  choice.

## Problem 2 — Be the computer

**Problem.** Turn "Tidy your room" into 5-10 specific steps.

**How to think about it.** You're turning one fuzzy goal into many
small clear ones. After each step, ask *could the computer do it
without asking a question?* If no, the step is still too big.

**Sample answer.**

```text
1. Pick up every item of clothing from the floor.
2. Sort the clothes into two piles: dirty and clean.
3. Put every dirty item in the laundry basket.
4. Fold every clean item and put it in the wardrobe.
5. Pick up every book from the floor.
6. Put each book on the bookshelf.
7. Throw away every piece of paper that is not schoolwork.
8. Wipe the desk with a cloth.
9. Run the vacuum over the floor once.
10. Open the curtains.
```

Each step starts with a verb (pick up, sort, put, fold, wipe, run,
open) — a good habit. Vague nouns like *organization* and *tidiness*
aren't steps at all.

**Common mistakes.**

- Steps that still hide a decision, like *put things where they
  belong*. Where is that? Say the place.
- Steps that do several things at once. *Clean the desk and the floor*
  is two steps.
- Stopping at three or four steps. If the list is that short, at least
  one step is still too big.

## Problem 3 — Where would it break?

**Problem.** Does "pour half the bowl" still work if the recipe is
doubled?

**How to think about it.** *Half of the bowl* is not a fixed amount.
It depends on how full the bowl is. Twice as full means *half* is
twice as much.

**Sample answer.**

The step still pours half the bowl, but that half is now twice the
batter. The pan over-fills, and the pancakes spill over or come out
too big.

A step that ignores fullness would say *pour 200 ml of batter into
the pan*. Doubling the recipe then just means more pancakes from one
bowl — the per-pancake amount stays right.

Programmers have a word for a value that can change: a **variable**,
a name that holds a value. Chapter 4 traces variables on paper, and
Chapter 11 creates them in Python. *Half the bowl* depends on a value
that can change. Half the bowl depends on a value that can change, so
the step gives a different amount when the bowl changes; 200 ml does
not.

**Common mistakes.**

- Answering *yes* or *no* without the why. The question is about what
  *half* depends on, so the answer has to name the bowl's fullness.
- Saying the step is wrong because it is vague. *Half the bowl* is
  exact; the problem is that the amount it gives changes with the bowl.

## Challenge — The sandwich sheet

**Problem.** Write six steps for a sandwich that survive someone
taking every step the silliest possible way.

**How to think about it.** Every word that could be read two ways is
a bug. *Bread* could be any bread, *spread* any thickness,
*sandwich* any shape. Be ridiculously specific, then test it.

**Sample answer.**

```text
1. Take two slices of white bread from the loaf on the kitchen counter.
2. Place both slices flat, side by side, on a clean plate.
3. Using a butter knife, spread one tablespoon of peanut butter
   across the entire top face of the LEFT slice.
4. Using a different butter knife, spread one tablespoon of
   strawberry jam across the entire top face of the RIGHT slice.
5. Pick up the right slice and place it, jam-side DOWN, directly
   on top of the left slice, so the two coated faces meet.
6. Place the finished sandwich on a clean napkin and hand it to me.
```

Hand this to a person and they'll still break it ("you didn't say
which counter"). Smile and add the missing step. Code is like that:
the first version is almost never strict enough.

**Common mistakes.**

- Skipping the test. The sheet only shows its bugs when someone
  follows it literally.
- Words that can be read two ways: *some*, *a bit*, *on top*, *the
  knife*. Replace each with an amount, a side, or a named object.
- Leaving out a step that feels obvious, such as opening the jar.

## Done?

The next chapter introduces **flowcharts**, a picture-based way to
plan your steps before writing them down.
