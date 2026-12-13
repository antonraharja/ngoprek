# 26a. Who rings, and when — Homework solutions

Try every problem on your own first. A console with `core set verbose 3` and a
clock are enough to check each answer.

## Problem 1 — Predict it

**Problem.** When does the caller talk to somebody?

**How to think about it.** Ask for each strategy: who rings first? If it is A,
20 seconds of ringing and 5 seconds of `retry` are lost. Who comes after that?

**Worked solution.**

1. After about 28 seconds: A for 20, a pause of 5, then B answers after 3.
2. After 3 seconds. B and C ring from the beginning.
3. Never, as long as A does not log out. A rings again and again.
4. After 3 seconds. The next one after A is B.

**Common mistakes.** Believing that number 4 stays fast. For the caller after
C, it is the turn of A again, and that caller waits 28 seconds. With
`rrmemory`, one absent person costs time for every third caller.

## Problem 2 — Beginners and an expert

**Problem.** A queue with two beginners, and an expert who comes later.

**How to think about it.** "Rings when both are in a call" is a penalty. "Rings
after 40 seconds" needs a second `Queue`. 40 and 60 seconds are 100.

**Worked solution.**

```ini
; ---- add to queues.conf ----
[night-team](queue-template)
strategy=rrmemory
timeout=12
retry=3
member=PJSIP/102,0,Office Two
member=PJSIP/103,0,Store
member=PJSIP/104,1,Warehouse

; ---- copy to extensions.d/hw26a-2.conf ----
[services]
exten = 3265,1,Answer()
    same = n,Queue(night-team,,,,40)
    same = n,Set(QUEUE_RAISE_PENALTY=1)
    same = n,Queue(night-team,,,,60,,,,1)
    same = n,NoOp(Queue ended with ${QUEUESTATUS})
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

The test with nobody answering:

    [15:33:43] Called PJSIP/102
    [15:34:05] Called PJSIP/103
    [15:34:20] Called PJSIP/102
    [15:34:23] Nobody picked up in 3000 ms
    [15:34:23] Called PJSIP/103
    [15:34:44] Called PJSIP/104
    [15:34:59] Called PJSIP/102
    [15:35:14] Called PJSIP/103
    [15:35:23] ... NoOp("PJSIP/101-000000c2", "Queue ended with TIMEOUT")

After 40 seconds, the first `Queue` ends in the middle of a ring, and the
second one begins at once. It begins not with the expert, but with the next
one in the round. The expert rings 21 seconds later.

**Common mistakes.** Leaving out the position at the end of the second `Queue`.
With other callers in the queue, this one falls back to the last place after
40 seconds. And adding `autopause=yes`: when we tried it, all three
members were paused after one call, the expert after a ring of only three
seconds.

## Challenge — Lost seconds

**Problem.** Full rings in 120 seconds, with and without announcements.

**How to think about it.** Without announcements, one attempt takes 15 + 5 = 20
seconds. Each announcement adds seven.

**Worked solution.**

- With 0: 120 / 20 = 6 rings of 15 seconds each. The measurement agrees:
  phones rang from second 0, 20, 40, 60, 80 and 100.
- With 45: rings begin at second 0, 27, 47, 74 and 94. At 114, a third
  announcement begins, and the time is over before it ends. That is 5 rings.

**Common mistakes.** Switching all announcements off because of that. A caller
who hears only music for two minutes hangs up sooner. Choose a larger number,
such as 90.

## Done?

You know who rings, and when. Next: people who come, go and take breaks, in
[26b](26b-members-and-full-queues.html).
