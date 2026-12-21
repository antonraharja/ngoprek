# 02. Solving problems on paper — Homework solutions

The flowcharts below are sample answers. Yours can be drawn by hand
with the same shapes — ovals, rectangles, diamonds, arrows.

## Problem 1 — Brush your teeth

**Problem.** A straight-line flowchart with no questions and no
loops.

**How to think about it.** Do the routine in your head, or for real,
and list what your hands do, in order. Each thing your hands do is
one box. If a box needs the word *and*, split it.

**Sample answer.**

```flowchart
N s oval 0 0 Start
N a action 1 0 Pick up the toothbrush
N b action 2 0 Run water over the bristles
N c action 3 0 Squeeze toothpaste|onto the brush
N d action 4 0 Brush teeth for two minutes
N e action 5 0 Spit out the toothpaste
N f action 6 0 Rinse the brush under water
N g action 7 0 Put the toothbrush back
N h oval 8 0 Done
E s a
E a b
E b c
E c d
E d e
E e f
E f g
E g h
```

**Common mistakes.**

- Skipping a boring step (squeezing toothpaste, rinsing). The
  computer skips it too.
- Combining two actions into one box (*Brush teeth and spit out*).
  A box is one action. An *and* usually means two boxes.

## Problem 2 — What to watch

**Problem.** One diamond. The yes-branch loops back; the no-branch
ends with *press play*.

**How to think about it.** Ask which step has to happen again when
the answer is *yes*. You do not open the app again; you pick another
episode. That step is where the back arrow points.

**Sample answer.**

```flowchart
N s oval 0 1 Start
N open action 1 1 Open the streaming app
N pick action 2 1 Pick an episode
N q decision 3 1 Have I seen this|episode before?
N play action 4 2 Press play
N done oval 5 2 Done
E s open
E open pick
E pick q
E q play label=no
E play done
E q pick label=yes route=back
```

The `yes` branch loops back to *pick an episode*, so the program tries
again.

**Common mistakes.**

- Looping back to *open the app*. It is already open. The loop should
  return to the first step that *changes* — picking an episode, not
  opening the app.

## Problem 3 — What to wear

**Problem.** At least two diamonds. The paths join at the end.

**How to think about it.** Each diamond splits the path in two. Both
paths have to join again before the next question, so the second
question is asked whichever way the first one went.

**Sample answer.**

```flowchart
N s oval 0 1 Start
N q1 decision 1 1 Is it cold?
N warm action 2 0 Pick warm clothes
N light action 2 2 Pick light clothes
N q2 decision 3 1 Is it raining?
N coat action 4 0 Add a raincoat
N nocoat action 4 2 No raincoat needed
N put action 5 1 Put it on and leave
N done oval 6 1 Done
E s q1
E q1 warm label=yes
E q1 light label=no
E warm q2
E light q2
E q2 coat label=yes
E q2 nocoat label=no
E coat put
E nocoat put
E put done
```

Four paths run through it: cold + rainy, cold + dry, warm + rainy,
warm + dry. Each makes different choices, then all four meet at *put
it on and leave*.

**Common mistakes.**

- Forgetting the second diamond's paths join back up. If they do
  not, half the time the program never reaches *put it on and leave*.
  Check that every arrow eventually reaches an end.

## Challenge — A loop with a counter

**Problem.** Stop exactly after ten push-ups. Needs a counter and a
question.

**How to think about it.** A loop that runs *N* times has this shape:

1. Set a counter to 0.
2. Has the counter reached N? If yes, stop.
3. Do one round of work.
4. Add 1 to the counter.
5. Go back to step 2.

**Sample answer.**

```flowchart
N s oval 0 1 Start
N set action 1 1 Set counter to 0
N q decision 2 1 Is counter 10?
N done oval 2 2 Done
N do action 3 1 Do one push-up
N add action 4 1 Add 1 to counter
E s set
E set q
E q done label=yes
E q do label=no
E do add
E add q route=back
```

Trace it: counter starts at 0. Is it 10? No. Push-up 1, counter
becomes 1. Is it 10? No. Push-up 2, counter becomes 2. ... After
push-up 10 the counter becomes 10, the answer is yes, and we stop at
exactly ten.

The counter is 0 during the first push-up and 9 during the last one.
That is the pattern of the Python loop `for i in range(10):`, which
you will write in Chapter 18: it runs ten times, with `i` counting 0,
1, 2, and so on up to 9. The flowchart is the picture; the Python code
is that picture written down.

**Common mistakes.**

- Forgetting the *add 1 to counter* box. The counter stays at 0
  forever and you do push-ups for the rest of your life — an
  **infinite loop**, a real bug in real code.
- Asking *is the counter greater than 10?* instead. After the tenth
  push-up the counter is 10, which is not greater than 10, so you do
  an eleventh push-up before the loop stops. A loop that runs one time
  too many (or too few) has an **off-by-one** bug. *Is counter 10?*,
  with the add 1 *after* the push-up, stops at exactly ten.

## Done?

The next chapter zooms out to the **three building blocks** you have
already met here: doing things in sequence, asking yes/no questions to
pick a path, and looping back to repeat work.
