# 09b. Reading a dialplan step by step

You will read more dialplans than you write: your own from last year, or
one that a colleague left behind. This page shows a method with a table,
uses it on one extension three times, and then finds a mistake with it.

The examples are in `exercises/09/practice/09b-reading.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/09/practice/09b-reading.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## The extension

```ini
exten = 4095,1,NoOp(Reception, call from ${CALLERID(num)})
    same = n,Set(ROUND=1)
    same = n(start),Dial(PJSIP/102,5)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?second)
    same = n,GotoIf($[${ROUND} >= 2]?nobody)
    same = n,Set(ROUND=$[${ROUND} + 1])
    same = n,Goto(start)
    same = n(second),Dial(PJSIP/103,5)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?all-busy)
    same = n(nobody),Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(all-busy),Playback(tt-allbusy)
    same = n,Hangup()
```

Before you follow any call, do two things:

1. **Number the steps**, or let `dialplan show 4095@office` do it.
2. **Mark the labels**: `start` is 3, `second` is 8, `nobody` is 10,
   `all-busy` is 12.

Then say in one sentence what it is for: it rings 102 twice, or 103 if
102 is busy. If you cannot say it yet, the tables below will tell you.

## The table

One row for each step that runs. The columns are the step, what it does,
and the variables that change. You decide what the phones do.

**Call A: 102 is busy, 103 does not answer.**

| Step | What happens | `ROUND` | `DIALSTATUS` |
|---|---|---|---|
| 1, 2 | start | 1 | |
| 3 | 102 is busy | 1 | `BUSY` |
| 4 | is it `BUSY`? yes, go to 8 | 1 | `BUSY` |
| 8 | 103 rings for 5 seconds | 1 | `NOANSWER` |
| 9 | is it `BUSY`? no | 1 | `NOANSWER` |
| 10, 11 | "nobody is available", end | 1 | `NOANSWER` |

Step 8 gives `DIALSTATUS` a new value. The old one is gone. This is a
frequent source of mistakes: after the second `Dial`, you cannot ask any
more how the first one ended.

**Call B: 102 does not answer.**

| Step | What happens | `ROUND` | `DIALSTATUS` |
|---|---|---|---|
| 1, 2 | start | 1 | |
| 3 | 102 rings for 5 seconds | 1 | `NOANSWER` |
| 4 | is it `BUSY`? no | 1 | `NOANSWER` |
| 5 | is 1 >= 2? no | 1 | `NOANSWER` |
| 6, 7 | add one, go to 3 | 2 | `NOANSWER` |
| 3 | 102 rings for 5 seconds | 2 | `NOANSWER` |
| 4 | is it `BUSY`? no | 2 | `NOANSWER` |
| 5 | is 2 >= 2? yes, go to 10 | 2 | `NOANSWER` |
| 10, 11 | "nobody is available", end | 2 | `NOANSWER` |

Phone 103 never rings. Perhaps that is intended, perhaps the author
forgot it. The table does not tell you what is right. It tells you what
happens, so that you can ask.

**Call C: both are busy.** Steps 1, 2, 3, 4, 8, 9, 12, 13. Write this
table yourself before you go on.

## Compare with the console

This is call C:

    -- Executing [4095@office:1] NoOp("PJSIP/101-00000011", "Reception, call from 101") in new stack
    -- Executing [4095@office:2] Set("PJSIP/101-00000011", "ROUND=1") in new stack
    -- Executing [4095@office:3] Dial("PJSIP/101-00000011", "PJSIP/102,5") in new stack
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [4095@office:4] GotoIf("PJSIP/101-00000011", "1?second") in new stack
    -- Goto (office,4095,8)
    -- Executing [4095@office:8] Dial("PJSIP/101-00000011", "PJSIP/103,5") in new stack
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [4095@office:9] GotoIf("PJSIP/101-00000011", "1?all-busy") in new stack
    -- Goto (office,4095,12)
    -- Executing [4095@office:12] Playback("PJSIP/101-00000011", "tt-allbusy") in new stack

The console is your table, written by Asterisk. Three things to look for:

| In the console | Tells you |
|---|---|
| the number after the last colon, `:8]` | which step runs |
| `1?` or `0?` in a `GotoIf` | whether the condition was true |
| the text in quotes | the line **after** the variables were replaced |

In the file it says `Set(ROUND=$[${ROUND} + 1])`, in the console
`ROUND=2`. If the console shows a value that you did not expect, go up to
the line that set it.

## Find a mistake

4096 should do the same as 4095. People report: "When 102 is busy, 103
does not ring." Your table for this call says 1, 2, 3, 4, **8**. The
console says:

    -- Executing [4096@office:3] Dial("PJSIP/101-00000014", "PJSIP/102,5") in new stack
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [4096@office:4] GotoIf("PJSIP/101-00000014", "0?second") in new stack
    -- Executing [4096@office:5] GotoIf("PJSIP/101-00000014", "0?nobody") in new stack
    -- Executing [4096@office:6] Set("PJSIP/101-00000014", "ROUND=2") in new stack

The last step that fits is 3. So the mistake is in step 4, and you do not
have to read any other line. The condition gave `0` although the phone was
busy. Step 4 in the file:

    same = n,GotoIf($["${DIALSTATUS}" = "Busy"]?second)

`Busy` and `BUSY` are different texts.

If you cannot see why a condition fails, print both sides right before it
and reload:

    same = n,NoOp(DIALSTATUS is [${DIALSTATUS}])

The square brackets are only there to make an empty value or a space
visible. `[]` and `[BUSY ]` are easy to see, an empty line is not.

::: try-this
Correct 4096, reload, and call it again with 102 busy. Then put `NoOp`
lines with both variables before steps 4 and 5, and look at call B. You
have built the table into the dialplan.
:::

## The method in short

1. Number the steps and mark the labels.
2. Choose one call: who dials, and what does each phone do?
3. Write the table until the call ends.
4. Make the same call and compare with the console.
5. The mistake is in the first step that differs, or in the line that set
   its variable.

## Homework

::: homework
### Problem 1 — On paper

Write the table for a call to 4095 with these results: 102 does not
answer the first time, is busy the second time, and 103 is switched off
(`CHANUNAVAIL`). What does the caller hear?

### Problem 2 — Three mistakes

3097 should play one of two messages. Read it first and write down what
you find. Then call it and check.
`exercises/09/homework/09b-01-three-mistakes.conf`.

### Challenge — Explain it to somebody

Draw 4095 as a flowchart. Then ask somebody who has not read this book to
tell you, from your drawing, what the caller hears when nobody is there.
:::

Stuck or finished? Open the
[homework solutions page](09b-reading-step-by-step-solutions.html).
