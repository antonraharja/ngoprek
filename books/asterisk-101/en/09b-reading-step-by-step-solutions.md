# 09b. Reading a dialplan step by step — Homework solutions

Try every problem on your own first. If your table and this page differ,
look for the first row that differs.

## Problem 1 — On paper

**Problem.** Follow a call to 4095: 102 does not answer, then is busy, and
103 is switched off.

**How to think about it.** Write one row for each step. `DIALSTATUS`
changes in steps 3 and 8 and nowhere else.

**Worked solution.**

| Step | What happens | `ROUND` | `DIALSTATUS` |
|---|---|---|---|
| 1, 2 | start | 1 | |
| 3 | 102 rings for 5 seconds | 1 | `NOANSWER` |
| 4 | is it `BUSY`? no | 1 | `NOANSWER` |
| 5 | is 1 >= 2? no | 1 | `NOANSWER` |
| 6, 7 | add one, go to 3 | 2 | `NOANSWER` |
| 3 | 102 is busy | 2 | `BUSY` |
| 4 | is it `BUSY`? yes, go to 8 | 2 | `BUSY` |
| 8 | 103 is not connected | 2 | `CHANUNAVAIL` |
| 9 | is it `BUSY`? no | 2 | `CHANUNAVAIL` |
| 10, 11 | "nobody is available", end | 2 | `CHANUNAVAIL` |

The caller hears the ringing tone for five seconds and then "nobody is
available".

**Common mistakes.** Going to step 5 after the second `Dial`, because
`ROUND` is 2. Step 4 comes first, and it jumps.

## Problem 2 — Three mistakes

**Problem.** Find three mistakes in 3097.

**How to think about it.** With 102 busy, the console shows `0?bussy` and
then *both* messages. The `0` leads to the condition, the two messages
lead to a missing `Hangup()`. The third mistake only shows when you have
repaired the first one.

**Worked solution.**

```ini
[office]
exten = 3097,1,NoOp(Three mistakes)
    same = n,Dial(PJSIP/102,5)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(busy),Playback(tt-allbusy)
    same = n,Hangup()
```

1. `{DIALSTATUS}` without `$` is only a text. It is never equal to `BUSY`.
2. The label is `busy`, the jump went to `bussy`.
3. Without `Hangup()` before the label, the first message runs into the
   second one.

**Common mistakes.** Testing only once after the first repair. One mistake
can hide another.

## Challenge — Explain it to somebody

There is no single right drawing. Check yours:

- Every question has exactly two ways out.
- One arrow goes back to the first `Dial`.
- "Nobody is available" has two arrows that lead to it: from the question
  about `ROUND` and from the question about 103.

## Done?

You can read any dialplan now, as long as you know its numbers. With
patterns, one line handles many of them. That is the topic of
[Chapter 10](10-patterns-and-variables.html).
