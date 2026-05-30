# 02. Solving problems on paper first — Homework solutions

The flowcharts below are sample answers. Yours can be drawn with
real shapes on real paper; the printed version here uses brackets so
it can be shown in the browser.

## Problem 1 — Brush your teeth

**Problem.** A straight-line flowchart with no questions and no
loops.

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

- Skipping the boring step (squeezing toothpaste, rinsing). The
  computer would skip it too.
- Combining two actions into one box (*Brush teeth and spit out*).
  A box is one action. If your sentence has *and* in it, it is
  usually two boxes.

## Problem 2 — What to watch

**Problem.** One diamond. The yes-branch loops back; the no-branch
ends with *press play*.

**Sample answer.**

```flowchart
N s oval 0 1 Start
N open action 1 1 Open the streaming app
N pick action 2 1 Pick a show that looks good
N q decision 3 1 Have I seen this episode?
N play action 4 2 Press play
N done oval 5 2 Done
E s open
E open pick
E pick q
E q play label=no
E play done
E q open label=yes route=back
```

The loop arrow goes from the `yes` branch back to *pick a show that
looks good*, so the program tries again.

**Common mistakes.**

- Putting the loop arrow back to *open the app*. The app is already
  open after the first try. The loop should go back to the first
  step that *changes* — which is picking a show, not opening the
  app.

## Problem 3 — What to wear

**Problem.** At least two diamonds. The paths join at the end.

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

There are four possible paths through this flowchart: cold + rainy,
cold + dry, warm + rainy, warm + dry. Each path makes a different
combination of choices, then all four meet at *put it on and
leave*.

**Common mistakes.**

- Forgetting the second diamond's paths join back up. If they do
  not, half the time the program never reaches *put it on and
  leave*. Always check that every arrow eventually reaches an end.

## Challenge — A loop with a counter

**Problem.** Stop exactly after ten press-ups. Needs a counter and a
question.

**How to think about it.** A loop that runs *N* times has the same
shape every time:

1. Set a counter to 0 at the start.
2. Ask: has the counter reached N yet? If yes, stop.
3. Do one round of work.
4. Add 1 to the counter.
5. Go back to step 2.

**Sample answer.**

```flowchart
N s oval 0 1 Start
N set action 1 1 Set counter to 0
N q decision 2 1 Is counter equal to 10?
N done oval 2 2 Done
N do action 3 1 Do one press-up
N add action 4 1 Add 1 to the counter
E s set
E set q
E q done label=yes
E q do label=no
E do add
E add q route=back
```

Trace it: counter starts at 0. Question: is it 10? No. Do a press-up
(that is press-up number 1). Counter becomes 1. Back to the
question. Is it 10? No. Press-up 2. Counter becomes 2. ... When
counter is 10 the question's answer is yes and we stop, having done
exactly ten.

This is the exact pattern of a `for i = 1, 10 do ... end` loop you
will write in Chapter 18. The flowchart is the picture; the code is
the picture written down in Lua.

**Common mistakes.**

- Forgetting the *add 1 to the counter* box. The counter then stays
  at 0 forever and you do press-ups for the rest of your life. This
  is an **infinite loop** — a real bug in real code too.
- Checking *is the counter greater than 10* and stopping when it
  is. With careful counting you can make that work, but it is
  easier to be off by one. Sticking with *equal to 10* and adding
  the 1 *after* the press-up is the cleanest version.

## Done?

The next chapter zooms out to the **three building blocks** you
have already met in these homework problems: doing things in
sequence, asking yes/no questions to choose between paths, and
looping back to repeat work.
