# 13a. Opening hours and holidays — Homework solutions

Try every problem on your own first. For problem 2, test the minute before
and after each change.

## Problem 1 — Read the conditions

**Problem.** Say in words when each condition is true.

**How to think about it.** Read the four fields one by one. All of them
must fit at the same moment.

**Worked solution.**

1. On every Friday that is the 13th day of a month.
2. From 18:00 until midnight and from midnight until 07:59, on days that
   are Monday, Tuesday, Wednesday or Thursday.
3. In the first seven days of every month.
4. On Saturdays and Sundays in June and July, from 10:00 until 15:00
   including that minute.

**Common mistakes.** Reading number 2 as "four nights". The weekday is the
one at the moment of the call. On Friday at 02:00 it is Friday, so the
night from Thursday to Friday ends at midnight. On Monday at 02:00 the
condition is true, although this is the end of the Sunday night.

## Problem 2 — A shop

**Problem.** Two different kinds of days and one holiday.

**How to think about it.** The holiday first, because 1 January can be any
day of the week. Then one line for each kind of day. The rest is closed.

**Worked solution.**

```ini
[services]
exten = 3135,1,NoOp(Is the shop open?)
    same = n,GotoIfTime(*,*,1,jan?closed)
    same = n,GotoIfTime(10:00-20:59,mon-sat,*,*?open)
    same = n,GotoIfTime(12:00-17:59,sun,*,*?open)
    same = n(closed),Playback(ss-noservice)
    same = n,Hangup()
    same = n(open),Playback(hello-world)
    same = n,Hangup()
```

| Dial | Result |
|---|---|
| 313501011200 | closed |
| 313512282059 | open |
| 313512282100 | closed |
| 313512271130 | closed, a Sunday |
| 313512271200 | open |

**Common mistakes.** Writing `10:00-21:00`. The shop is then open for one
minute too long.

## Challenge — The first Monday

**Problem.** Describe the first Monday of a month.

**How to think about it.** Every month has exactly one Monday among its
first seven days.

**Worked solution.**

```ini
    same = n,GotoIfTime(08:00-09:59,mon,1-7,*?closed)
```

with the label `closed` at the line that plays `ss-noservice`. It belongs
after the holidays and before the line with `08:00-16:59,mon-fri`.

**Common mistakes.** Placing it after the normal hours. At 08:30 on that
Monday the normal line fits first, and the exception is never asked.

## Done?

The question "are we open?" is needed in more than one place. The next
page turns such a question into a subroutine:
[13b](13b-subroutines.html).
