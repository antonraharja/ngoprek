# 28a. Greetings, folders and options — Homework solutions

Try every problem on your own first. `voicemail show users` shows how many new
messages each mailbox has.

## Problem 1 — What do they hear?

**Problem.** Find the greeting for four situations.

**How to think about it.** Begin with `temp.wav`, then the file for the option,
then the name, then the standard text.

**Worked solution.**

1. `busy.wav`, then the instructions and the tone.
2. There is no `unavail.wav`, so the name from `greet.wav` and "is
   unavailable".
3. `temp.wav`, then the instructions and the tone.
4. Only the tone. Without `u` or `b`, there is no greeting at all.

**Common mistakes.** Recording only one greeting. Many people record
`unavail.wav` and forget that a busy phone then has the standard text.

## Problem 2 — Only if there is something

**Problem.** Look into the mailbox before opening it.

**How to think about it.** `VM_INFO` with `count` and `INBOX` gives the number
of new messages. Compare it with 0.

**Worked solution.**

```ini
[services]
exten = 3285,1,Answer()
    same = n,Wait(1)
    same = n,Set(BOX=${CALLERID(num)}@office)
    same = n,GotoIf($[${VM_INFO(${BOX},count,INBOX)} > 0]?open)
    same = n,Playback(vm-youhave&vm-no&vm-messages)
    same = n,Hangup()
    same = n(open),VoiceMailMain(${BOX})
    same = n,Hangup()
```

**Common mistakes.** Forgetting `@office`. Then Asterisk looks in the voicemail
context `default`, which does not exist.

## Challenge — The morning round

**Problem.** Four mailboxes, one after the other.

**How to think about it.** A loop with a counter, as in
[9a](09a-labels-and-loops.html). The mailbox number itself is the counter.

**Worked solution.**

```ini
exten = 3286,1,Answer()
    same = n,Wait(1)
    same = n,Set(N=5501)
    same = n(next),Set(NEW=${VM_INFO(${N}@office,count,INBOX)})
    same = n,GotoIf($[${NEW} = 0]?skip)
    same = n,SayDigits(${N})
    same = n,Wait(1)
    same = n,SayNumber(${NEW})
    same = n,Wait(1)
    same = n(skip),Set(N=$[${N} + 1])
    same = n,GotoIf($[${N} <= 5504]?next)
    same = n,Hangup()
```

**Common mistakes.** Putting `skip` after the line that adds 1. Then the loop
never leaves the first empty mailbox.

## Done?

Nobody has to miss a call any more, and you know where every message is. If
your phones have a camera, read [Chapter 29](29-video-calls.html). Otherwise, go
directly to the [Part 6 project](project-05-support-desk.html).
