# 09. Writing a dialplan — Homework solutions

Try every problem on your own first. If an extension does not work, ask
Asterisk what it has read: `dialplan show 3091@office`.

## Problem 1 — Opening hours

**Problem.** Say "hours", then 8, then 17.

**How to think about it.** There is a recording of the word, so it is a
`Playback`. Numbers are put together from several recordings, and
`SayNumber` does that.

**Worked solution.**

```ini
[office]
exten = 3091,1,Answer()
    same = n,Wait(1)
    same = n,Playback(hours)
    same = n,SayNumber(8)
    same = n,SayNumber(17)
    same = n,Hangup()
```

**Common mistakes.** `SayDigits(17)` says "one seven". `SayNumber(17)`
says "seventeen".

## Problem 2 — Second chance

**Problem.** Ring 102 for ten seconds, then 101 for ten seconds, then play
a message.

**How to think about it.** After an unanswered `Dial`, the call continues
with the next step. So the second attempt is simply the next line. No
condition is needed.

**Worked solution.**

```ini
[office]
exten = 3092,1,NoOp(Second chance)
    same = n,Dial(PJSIP/102,10)
    same = n,Dial(PJSIP/101,10)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

**Common mistakes.** Checking `DIALSTATUS` for `ANSWER` before the second
`Dial`. If the first call was answered, this line is never reached.

## Problem 3 — Fix the dialplan

**Problem.** Find three mistakes in an extension.

**How to think about it.** Start at the first line. Is the first priority
1? Then check each line for the three parts: extension or `same`,
priority, application.

**Worked solution.**

```ini
[office]
exten = 3093,1,Answer()
    same = n,Wait(1)
    same = n,Playback(hello-world)
    same = n,SayNumber(2026)
    same = n,Hangup()
```

1. The first priority was 2. Asterisk looks for 1, does not find it, and
   rejects the call.
2. `hello-world.gsm`: the name is written without the ending.
3. `same = SayNumber(2026)` had no priority.

**Common mistakes.** Finding one mistake, fixing it, and stopping. Each
mistake hides the next one, so test again after each fix.

## Challenge — Countdown

**Problem.** Count from 5 to 1, then beep.

**How to think about it.** Keep the number in a variable. Say it, make it
one smaller, and jump back as long as it is greater than 0.

**Worked solution.**

```ini
[office]
exten = 3094,1,Answer()
    same = n,Wait(1)
    same = n,Set(COUNT=5)
    same = n(again),SayNumber(${COUNT})
    same = n,Set(COUNT=$[${COUNT} - 1])
    same = n,GotoIf($[${COUNT} > 0]?again)
    same = n,Playback(beep)
    same = n,Hangup()
```

`Set(COUNT=5)` gives a variable a value. `$[${COUNT} - 1]` calculates.

**Common mistakes.**

- Forgetting the brackets. `Set(COUNT=${COUNT} - 1)` does not calculate. It
  stores the text `5 - 1`.
- Jumping back to a label *before* `Set(COUNT=5)`. The count starts again
  every time, and the call never ends.

## Done?

You can write an extension, let it decide, and read what it did. Having
one extension for every phone is still a lot of typing.
[Chapter 10](10-patterns-and-variables.html) replaces them with a single
one.
