# 14a. Five complaints and one log — Homework solutions

Try every problem on your own first. Start with the list that `calls.sh` prints,
then look at the single call.

## Problem 1 — The same numbers

**Problem.** Two calls end with `(1:0/0/1)`. Find the difference.

**How to think about it.** The numbers only say "unavailable". Look at the lines
directly before them.

**Worked solution.**

```bash
grep C-00000008 exercises/14/sample-day.log | grep app_dial
```

Output:

    ... app_dial.c: Called PJSIP/103
    ... app_dial.c: Everyone is busy/congested at this time (1:0/0/1)

Here there is a line with `Called PJSIP/103`, so the phone has an address and got
the call. It refused in the same second: somebody pressed "decline", or the phone
does so by itself. In `C-00000002` this line is missing.

**Common mistakes.** Stopping at "unavailable" and sending somebody to the store
to check the cable. To see what the phone answered, you need the SIP messages:
[15a](15a-failed-calls.html).

## Problem 2 — Back again

**Problem.** Find the moment when phone 104 came back.

**How to think about it.** A phone comes back when it registers. Search for its
account, without a call number.

**Worked solution.**

```bash
grep 'Endpoint 104' exercises/14/sample-day.log
```

Output:

    [2026-12-12 10:59:48] ... Endpoint 104 is now Reachable

Since 10:59:48. The first call after that is `C-0000000a` at 11:00:08, and it was
answered.

**Common mistakes.** Taking the time of the call. The phone was already back 20
seconds earlier.

## Problem 3 — Closed

**Problem.** Why does 5500 say that there is no service at 10:59?

**How to think about it.** Read the condition in the first step, and then the
date at the start of the line.

**Worked solution.**

    GotoIfTime("PJSIP/103-0000000c", "08:00-17:00,mon-fri,*,*?open")

12 December 2026 is a Saturday, and the rule says `mon-fri`. There is no `Goto`
after the line, so the condition was false. No fault: the dialplan does what it
was told. If the office is open on Saturdays, the rule has to change.

**Common mistakes.** Checking only the time of day. All four fields must match.

## Challenge — Count the results

**Problem.** How often does each result appear?

**How to think about it.** Keep only the column with the result, leave out the
heading, then sort and count.

**Worked solution.**

```bash
bash exercises/14/calls.sh exercises/14/sample-day.log | tail -n +2 | cut -c58- | sort | uniq -c
```

Output:

          4 -
          3 answered
          2 failed (1:0/0/1)
          1 failed (1:1/0/0)
          1 gave up while ringing
          1 no answer
          1 sound file missing

`tail -n +2` starts with the second line.

**Common mistakes.** Leaving out `sort`. `uniq` only compares lines that stand
next to each other.

## Done?

The log tells you what Asterisk thought. [Chapter 15](15-reading-sip.html) shows
what the phones said.
