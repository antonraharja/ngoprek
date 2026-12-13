# 09a. Labels, jumps and loops — Homework solutions

Try every problem on your own first. A loop is easier on paper: make a
column for each variable and write its new value in every round.

## Problem 1 — Busy, try again

**Problem.** Ring again while the phone is busy, four attempts at most.

**How to think about it.** There are two reasons to leave the loop: the
result was not "busy", or it was the fourth attempt. Each reason is one
`GotoIf`. Both lead to the same label.

**Worked solution.**

```ini
[office]
exten = 3095,1,Set(TRY=1)
    same = n(ring),Dial(PJSIP/102,10)
    same = n,GotoIf($["${DIALSTATUS}" != "BUSY"]?give-up)
    same = n,Set(TRY=$[${TRY} + 1])
    same = n,GotoIf($[${TRY} > 4]?give-up)
    same = n,Playback(pls-hold-while-try)
    same = n,Wait(5)
    same = n,Goto(ring)
    same = n(give-up),Playback(vm-nobodyavail)
    same = n,Hangup()
```

**Common mistakes.** Placing the test for four attempts after the message.
The caller then hears "please hold" and right after it "nobody is
available".

## Problem 2 — A loop that never ends

**Problem.** Find two mistakes in a loop that should count to three.

**How to think about it.** Follow the first two rounds with a finger and
write down `COUNT`. In the faulty file it is 1 again at the start of every
round, so you hear "one, one, one" until you hang up.

**Worked solution.**

```ini
[office]
exten = 3096,1,Answer()
    same = n,Set(COUNT=1)
    same = n(again),SayNumber(${COUNT})
    same = n,Set(COUNT=$[${COUNT} + 1])
    same = n,GotoIf($[${COUNT} <= 3]?again)
    same = n,Playback(vm-goodbye)
    same = n,Hangup()
```

1. The label was on the line with the start value.
2. With `< 3`, the loop ends after 2. `COUNT` is already one higher than
   the number that was spoken.

**Common mistakes.** Repairing only the first one. The loop then ends, and
nobody notices that the 3 is missing, unless they listen to the end.

## Challenge — Turn it around

**Problem.** Play the beep only for phone 101.

**How to think about it.** The beep is the next line. So the condition
"is 101" must continue, and everybody else must jump. The part before the
colon stays empty.

**Worked solution.**

```ini
exten = 4093,1,GotoIf($["${CALLERID(num)}" = "101"]?:desk)
```

`$["${CALLERID(num)}" != "101"]?desk` does the same and is easier to read.

**Common mistakes.** Forgetting the question mark or the colon. Without
the colon, `desk` is the target for "true" again.

## Done?

The next page reads a whole extension step by step:
[09b](09b-reading-step-by-step.html).
