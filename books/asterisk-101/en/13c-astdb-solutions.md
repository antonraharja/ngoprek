# 13c. A memory for the dialplan — Homework solutions

Try every problem on your own first. `database show` tells you at any time
what your dialplan has stored.

## Problem 1 — Which kind?

**Problem.** Choose the place for four values.

**How to think about it.** Ask how long the value has to live, and who
changes it.

**Worked solution.**

1. Channel variable. It is worthless when the call ends.
2. AstDB. It is set by one call and read by another one.
3. Global variable. It is the same for all calls, and only you change it.
4. Channel variable. `Set(CALLED=${EXTEN})` before the `Gosub` is enough.

**Common mistakes.** Choosing a global variable for number 2. The dialplan
can change one, but it is gone after a restart.

## Problem 2 — Call back

**Problem.** Remember the last caller of each extension and call them.

**How to think about it.** There are two people. When 5502 calls 5501, the
value is stored *for 5501*. When 5501 calls back, their own number is the
key. So the key is `EXTEN` in one case and `CALLERID(num)` in the other.

**Worked solution.**

```ini
[services]
exten = _3139550[1-4],1,NoOp(Call with memory)
    same = n,Set(DB(last/${EXTEN:4})=${CALLERID(num)})
    same = n,Goto(internal,${EXTEN:4},1)

exten = 3139,1,NoOp(Call back)
    same = n,Set(TARGET=${DB(last/${CALLERID(num)})})
    same = n,GotoIf($["${TARGET}" = ""]?nobody)
    same = n,Goto(internal,${TARGET},1)
    same = n(nobody),Playback(im-sorry)
    same = n,Hangup()
```

To use it for every call, put the line with `last/` into `internal`, with
`${EXTEN}` instead of `${EXTEN:4}`.

**Common mistakes.** Storing the value after the `Goto`. That line is never
reached.

## Challenge — Open again by itself

**Problem.** "Closed" is valid only today.

**How to think about it.** Do not ask whether a value exists, but whether
it is the date of today. Yesterday's value then simply does not fit any
more, and nobody has to delete it.

**Worked solution.**

```ini
exten = *74,1,Answer()
    same = n,Wait(1)
    same = n,Set(TODAY=${STRFTIME(,,%Y-%m-%d)})
    same = n,GotoIf($["${DB(office/closed)}" = "${TODAY}"]?reopen)
    same = n,Set(DB(office/closed)=${TODAY})
    same = n,Playback(activated)
    same = n,Hangup()
    same = n(reopen),Set(OLD=${DB_DELETE(office/closed)})
    same = n,Playback(de-activated)
    same = n,Hangup()

exten = 4137,1,GotoIf($["${DB(office/closed)}" = "${STRFTIME(,,%Y-%m-%d)}"]?closed)
    same = n,Goto(internal,5500,1)
    same = n(closed),Playback(ss-noservice)
    same = n,Hangup()
```

**Common mistakes.** Changing only one of the two extensions. Both must
agree on what the value means.

## Done?

With contexts, time, subroutines and a memory you can build the
[Part 3 project](project-02-office-phone-system.html).
