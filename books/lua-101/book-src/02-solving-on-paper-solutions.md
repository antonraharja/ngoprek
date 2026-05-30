# 02. Solving problems on paper first — Homework solutions

The flowcharts below are sample answers. Yours can be drawn with
real shapes on real paper; the printed version here uses brackets so
it can be shown in the browser.

## Problem 1 — Brush your teeth

**Problem.** A straight-line flowchart with no questions and no
loops.

**Sample answer.**

```
              ( Start )
                  |
                  v
      [ Pick up the toothbrush ]
                  |
                  v
      [ Run water over the bristles ]
                  |
                  v
      [ Squeeze toothpaste onto the brush ]
                  |
                  v
      [ Brush teeth for two minutes ]
                  |
                  v
      [ Spit out the toothpaste ]
                  |
                  v
      [ Rinse the brush under water ]
                  |
                  v
      [ Put the toothbrush back ]
                  |
                  v
              ( Done )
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

```
                  ( Start )
                      |
                      v
        +----> [ Open the streaming app ]
        |             |
        |             v
        |     [ Pick a show that looks good ]
        |             |
        |             v
        |     { Have I seen this episode? }
        |             |
        |             +---no---> [ Press play ]
        |             |                |
        |            yes               v
        |             |             ( Done )
        +-------------+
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

```
                  ( Start )
                      |
                      v
            { Is it cold? }
              /        \
            yes         no
            /            \
           v              v
   [ Pick warm clothes ]  [ Pick light clothes ]
            \              /
             \            /
              \          /
               v        v
            { Is it raining? }
              /        \
            yes         no
            /            \
           v              v
   [ Add a raincoat ]   [ No raincoat needed ]
            \              /
             \            /
              \          /
               v        v
        [ Put it on and leave ]
                  |
                  v
              ( Done )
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

```
                  ( Start )
                      |
                      v
        [ Set counter to 0 ]
                      |
                      v
        +----> { Is counter equal to 10? }
        |              |
        |              +---yes---> ( Done )
        |              |
        |              no
        |              |
        |              v
        |     [ Do one press-up ]
        |              |
        |              v
        |     [ Add 1 to the counter ]
        |              |
        +--------------+
```

Trace it: counter starts at 0. Question: is it 10? No. Do a press-up
(that is press-up number 1). Counter becomes 1. Back to the
question. Is it 10? No. Press-up 2. Counter becomes 2. ... When
counter is 10 the question's answer is yes and we stop, having done
exactly ten.

This is the exact pattern of a `for i = 1, 10 do ... end` loop you
will write in Chapter 17. The flowchart is the picture; the code is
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
