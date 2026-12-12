# 13. Logic in the dialplan — Homework solutions

Try every problem on your own first. You do not have to wait for lunch to
test problem 1: change the times in the file so that "now" falls into each
range, and reload.

## Problem 1 — Lunch break

**Problem.** Ring 101 in the morning and in the afternoon, play one message
at lunch and another one outside office hours.

**How to think about it.** Draw the day as a line and mark the ranges.
Each range that does something special is one `GotoIfTime`. What is left
over at the end is "closed".

**Worked solution.**

```ini
[services]
exten = 3131,1,NoOp(Office number with a lunch break)
    same = n,GotoIfTime(08:00-11:59,mon-fri,*,*?open)
    same = n,GotoIfTime(12:00-12:59,mon-fri,*,*?lunch)
    same = n,GotoIfTime(13:00-16:59,mon-fri,*,*?open)
    same = n,Playback(ss-noservice)
    same = n,Hangup()
    same = n(lunch),Playback(please-try-call-later)
    same = n,Hangup()
    same = n(open),Gosub(ring-phone,s,1(101,20))
    same = n,Hangup()
```

**Common mistakes.** Writing `08:00-12:00` and `12:00-13:00`. Both contain
12:00. The first line wins for that minute, so nothing terrible happens,
but the ranges say something different than you meant.

## Problem 2 — Do not disturb

**Problem.** Store "do not disturb" for an extension, and respect it.

**How to think about it.** It is the same idea as forwarding. One
extension writes to the database, one deletes, and the call to 5502 reads
before it rings.

**Worked solution.**

```ini
[services]
exten = *78,1,Answer()
    same = n,Set(DB(dnd/${CALLERID(num)})=yes)
    same = n,Wait(1)
    same = n,Playback(do-not-disturb&activated)
    same = n,Hangup()

exten = *79,1,Answer()
    same = n,Set(OLD=${DB_DELETE(dnd/${CALLERID(num)})})
    same = n,Wait(1)
    same = n,Playback(do-not-disturb&de-activated)
    same = n,Hangup()

exten = 3132,1,NoOp(Ring 5502 unless it has do not disturb)
    same = n,GotoIf($["${DB(dnd/5502)}" = "yes"]?quiet)
    same = n,Gosub(ring-phone,s,1(102,20))
    same = n,Hangup()
    same = n(quiet),Playback(do-not-disturb)
    same = n,Hangup()
```

**Common mistakes.** Storing `dnd/${EXTEN}` in the first extension. There,
`EXTEN` is `*78`. The number of the person is in `${CALLERID(num)}`.

## Challenge — Count the calls

**Problem.** Count the calls to 3134 in the database and say the number.

**How to think about it.** Read the old value, add one, store it, say it.
At the first call there is no old value, and `$[ + 1]` is an error.
Putting a `0` in front turns "nothing" into `0`.

**Worked solution.**

```ini
[services]
exten = 3134,1,Answer()
    same = n,Wait(1)
    same = n,Set(VISITS=$[0${DB(counter/visits)} + 1])
    same = n,Set(DB(counter/visits)=${VISITS})
    same = n,SayNumber(${VISITS})
    same = n,Hangup()
```

**Common mistakes.** Testing only the first call, or only the later ones.
Delete the value with `database del counter visits` to test the first call
again.

## Done?

With contexts, conditions, time, and a memory, you have all the tools of
the dialplan. Use them in the
[Part 3 project](project-02-office-phone-system.html).
