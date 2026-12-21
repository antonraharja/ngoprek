# 09a. Labels, jumps and loops

Chapter 9 used one label and one `GotoIf`. This page looks at both more
closely: how the steps are numbered, the ways to write a jump, a separate
answer for each result of `Dial`, and a loop that stops by itself.

The examples are in `exercises/09/practice/09a-jumps.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/09/practice/09a-jumps.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

::: note
Extensions that start with 4 are for practice: 4, the chapter, a number.
4091 is the first one of Chapter 9.
:::

## What `n` becomes

You write `n`, Asterisk counts. `dialplan show` prints the result:

```bash
sudo asterisk -rx "dialplan show 4092@office"
```

Output:

      '4092' =>         1. Set(TRY=1)
         [ring]         2. NoOp(Attempt ${TRY} of 3)
                        3. Dial(PJSIP/102,8)
                        4. Set(TRY=$[${TRY} + 1])
                        5. GotoIf($[${TRY} > 3]?give-up)
                        6. Playback(pls-hold-while-try)
                        7. Goto(ring)
         [give-up]      8. Playback(vm-nobodyavail)
                        9. Hangup()

The numbers are the ones that the console shows, as in
`[4092@office:3]`. The labels are in square brackets.

You could write `Goto(2)` instead of `Goto(ring)`. Do not. When you add a
line above, the number 2 is another step, and the jump goes to the wrong
place. The label moves with its line.

## Three ways to write a target

| Written | Goes to |
|---|---|
| `Goto(ring)` | a label in the same extension |
| `Goto(4092,ring)` | a label in another extension of the same context |
| `Goto(office,4092,1)` | any step in any context |

The more parts you leave out, the closer the target. The last part is
always a label or a number.

`GotoIf` takes the same kinds of targets, and it can have two:

    GotoIf(condition?yes:no)

| Written | Condition is true | Condition is false |
|---|---|---|
| `GotoIf(...?busy)` | go to `busy` | next line |
| `GotoIf(...?busy:free)` | go to `busy` | go to `free` |
| `GotoIf(...?:free)` | next line | go to `free` |

## An answer for each result

Chapter 9 made a difference only between `BUSY` and everything else.
4091 has an answer for each result:

```ini
exten = 4091,1,NoOp(Each result has its own answer)
    same = n,Dial(PJSIP/102,10)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,GotoIf($["${DIALSTATUS}" = "NOANSWER"]?noanswer)
    same = n,GotoIf($["${DIALSTATUS}" = "CHANUNAVAIL"]?offline)
    same = n,Playback(something-terribly-wrong)
    same = n,Hangup()
    same = n(busy),Playback(extension&is-in-use)
    same = n,Hangup()
    same = n(noanswer),Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(offline),Playback(extension&vm-isunavail)
    same = n,Hangup()
```

The form is always the same:

1. One `GotoIf` for each case.
2. After the last one, what happens when *no* case fits. Never leave this
   out. Here it handles `CONGESTION`.
3. One block for each label, and each block ends with `Hangup()`.

With 102 busy:

    -- Executing [4091@office:2] Dial("PJSIP/101-00000003", "PJSIP/102,10") in new stack
    -- Called PJSIP/102
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [4091@office:3] GotoIf("PJSIP/101-00000003", "1?busy") in new stack
    -- Goto (office,4091,8)
    -- Executing [4091@office:8] Playback("PJSIP/101-00000003", "extension&is-in-use") in new stack

`ANSWER` and `CANCEL` need no block. After an answered call, or when the
caller has hung up, there is nobody left to hear it.

::: try-this
Call 4091 three times: reject the call on 102, let it ring, and switch the
phone off. (Chapter 7 explains why you have to wait two minutes after that.) Write
down the value before the `?` in each `GotoIf` line.
:::

## A loop with a limit

4092 rings phone 102 up to three times. This is the listing from above as
a drawing:

```flowchart
N a action 0 1 TRY = 1
N b action 1 1 Ring 102|for 8 seconds
N c action 2 1 TRY = TRY + 1
N d decision 3 1 TRY > 3?
N f action 4 1 "Please hold|while I try"
N e action 4 2 "Nobody is available"
E a b
E b c
E c d
E d f label=no
E d e label=yes
E f b route=back
```

Every loop needs these four parts:

| Part | In 4092 |
|---|---|
| a start value, **before** the label | `Set(TRY=1)` |
| the label where each round begins | `n(ring)` |
| a change in every round | `Set(TRY=$[${TRY} + 1])` |
| a test that leaves the loop | `GotoIf($[${TRY} > 3]?give-up)` |

The end of the third round:

    -- Executing [4092@office:2] NoOp("PJSIP/101-00000005", "Attempt 3 of 3") in new stack
    -- Executing [4092@office:3] Dial("PJSIP/101-00000005", "PJSIP/102,8") in new stack
    -- Nobody picked up in 8000 ms
    -- Executing [4092@office:4] Set("PJSIP/101-00000005", "TRY=4") in new stack
    -- Executing [4092@office:5] GotoIf("PJSIP/101-00000005", "1?give-up") in new stack
    -- Goto (office,4092,8)

`TRY` is 4 at the end, although the phone rang three times: the test comes
after the addition. When a loop runs once too often or not often enough,
look at the start value and at `>` or `>=`.

::: warn
A loop without an end runs until the caller hangs up. If nothing in it
takes time, it runs thousands of times per second and keeps the processor
busy. A `Wait(1)` in the loop limits the harm. A counter prevents it.
:::

## When the steps run out

4093 has no `Hangup()` before its label, and none at the end:

```ini
exten = 4093,1,GotoIf($["${CALLERID(num)}" = "101"]?desk)
    same = n,Playback(beep)
    same = n(desk),Playback(hello-world)
```

Phone 101 hears only "hello world", because it jumps. Phone 102 hears both:

    -- Executing [4093@office:1] GotoIf("PJSIP/102-0000004e", "0?desk") in new stack
    -- Executing [4093@office:2] Playback("PJSIP/102-0000004e", "beep") in new stack
    -- Executing [4093@office:3] Playback("PJSIP/102-0000004e", "hello-world") in new stack
    -- Auto fallthrough, channel 'PJSIP/102-0000004e' status is 'UNKNOWN'

A label is only a name. It does not stop the steps above it from running
into it. `Auto fallthrough` means: there was no next step, so Asterisk
ended the call. The call is over either way, but write the `Hangup()`. Then
the next reader knows that you meant it.

## A label that does not exist

4094 jumps to `goodbye`, and the label is called `bye`:

    -- Executing [4094@office:2] Goto("PJSIP/101-0000000a", "goodbye") in new stack
    NOTICE[...]: pbx.c: No such label 'goodbye' in extension '4094' in context 'office'
    WARNING[...]: pbx.c: Priority 'goodbye' must be a number > 0, or valid label
      == Spawn extension (office, 4094, 2) exited non-zero on 'PJSIP/101-0000000a'

The caller is cut off. `dialplan reload` did not complain, because
Asterisk looks for a label only when a call gets there. So after a change, call every
branch once, not only the one that you expect.

## Homework

::: homework
### Problem 1 — Busy, try again

3095 rings phone 102. If it is busy, it says `pls-hold-while-try`, waits
five seconds and tries again, four attempts at most.
`exercises/09/homework/09a-01-busy-retry.conf`.

### Problem 2 — A loop that never ends

3096 should say 1, 2, 3 and goodbye. It has two mistakes. Predict what you
will hear before you call. `exercises/09/homework/09a-02-fix-the-loop.conf`.

### Challenge — Turn it around

Write the first `GotoIf` of 4093 so that the beep is played only for
phone 101, without adding a line. The table with `?yes:no` helps.
:::

Stuck or finished? Open the
[homework solutions page](09a-labels-and-loops-solutions.html).
