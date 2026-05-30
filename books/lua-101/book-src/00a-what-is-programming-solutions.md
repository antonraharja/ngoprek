# 0A. What is programming? — Homework solutions

Part 0 homework has no `.lua` files. The walkthroughs below describe
example answers; yours will look different in the details. What
matters is that you noticed the same kinds of things.

## Problem 1 — Spot the vague step

**Problem.** Find three vague steps in the tea recipe.

**How to think about it.** Ask, at each step, *what would the
computer not know?* A computer cannot guess amounts, durations, or
preferences.

**Sample answer.**

- **Step 1: "Boil some water."** *Some* is vague. The computer does
  not know how much water. A cup? A litre?
- **Step 4: "Make it the right strength."** *Right* is vague. The
  computer does not know how long to leave the tea bag in. Thirty
  seconds? Three minutes?
- **Step 5: "Add milk if you want."** *If you want* is vague. The
  computer has no wants. It needs a yes/no question it can answer,
  like *is milk on the request list?*

Any three vague steps are fine. Step 2 ("Get a tea bag") and step 3
("Put it in a mug") are tighter, but you could argue they are vague
too — *which* tea bag, *which* mug — and you would be right.

## Problem 2 — Be the computer

**Problem.** Turn "Tidy your room" into 5-10 specific steps.

**How to think about it.** You are translating one large fuzzy goal
into many small clear ones. The trick is to ask, after every step,
*could the computer do that without asking a question?* If the
answer is no, the step is still too big.

**Sample answer.**

    1. Pick up every item of clothing from the floor.
    2. Sort the clothes into two piles: dirty and clean.
    3. Put every dirty item in the laundry basket.
    4. Fold every clean item and put it in the wardrobe.
    5. Pick up every book from the floor.
    6. Put each book on the bookshelf.
    7. Throw away every piece of paper that is not a school book.
    8. Wipe the desk with a cloth.
    9. Run the vacuum over the floor once.
    10. Open the curtains.

Notice that each step starts with a verb (pick up, sort, put, fold,
wipe, run, open). That is a good habit. Vague nouns like
*organisation* and *tidiness* are not steps.

## Problem 3 — Where would it break?

**Problem.** Does "pour half the bowl" still work if the recipe is
doubled?

**How to think about it.** *Half of the bowl* is not a fixed amount.
It depends on how full the bowl is. If the bowl is twice as full,
*half* is twice as much.

**Sample answer.**

The step would still pour half the bowl, but that half is now twice
as much batter as before. The pan would be over-filled and the
pancakes would be too big or spill over.

A step that does not depend on how full the bowl is would say
something like *pour 200 ml of batter into the pan*. Now the doubled
recipe just means more pancakes from one bowl — the per-pancake
amount stays right.

This is the same idea as a variable in a program. *Half the bowl*
depends on a value that can change. *200 ml* does not. The first
shape is more flexible; the second shape is more predictable.

## Challenge — The sandwich sheet

**Problem.** Write six steps for a sandwich that survive an adult
trying to take every shortcut.

**How to think about it.** Every English word that could be
interpreted two ways is a bug. *Bread* could be any bread. *Spread*
could be any thickness. *Sandwich* assumes a final shape. Be
ridiculously specific. Then test it.

**Sample answer.**

    1. Take two slices of white bread from the loaf on the kitchen counter.
    2. Place both slices flat, side by side, on a clean plate.
    3. Using a butter knife, spread one tablespoon of peanut butter
       across the entire top face of the LEFT slice.
    4. Using a different butter knife, spread one tablespoon of
       strawberry jam across the entire top face of the RIGHT slice.
    5. Pick up the right slice and place it, jam-side DOWN, directly
       on top of the left slice, so the two coated faces meet.
    6. Place the finished sandwich on a clean napkin and hand it to me.

When you hand a list like this to a person, they will still find a
way to break it ("you didn't say which counter"). Smile and add the
missing step. That is what writing code is like. The first version
is almost never strict enough.

## Done?

The next chapter introduces **flowcharts**, which give you a
picture-based way to plan a list of steps before you write it down.
