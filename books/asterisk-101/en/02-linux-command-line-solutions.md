# 02. The Linux command line — Homework solutions

Try every problem on your own first. If a command does not do what you
want, run it in pieces: first the part before the first `|`, then add one
command at a time and look at the output after each step.

## Problem 1 — Missed calls

**Problem.** Print only the calls that were not answered. How many are
there?

**How to think about it.** Printing lines that contain something is
`grep`. The text has a space in it, so it needs quotes. Counting is the
option `-c`.

**Worked solution.**

```bash
grep 'NO ANSWER' exercises/02/calls.log
grep -c 'NO ANSWER' exercises/02/calls.log
```

Output:

    9

**Common mistakes.**

- Leaving out the quotes. `grep NO ANSWER calls.log` looks for `NO` in a
  file called `ANSWER`, and complains that it does not exist.
- Searching for `ANSWER`. That also matches `ANSWERED`.

## Problem 2 — One phone

**Problem.** How many calls did 5503 make?

**How to think about it.** `grep 5503` also finds calls *to* 5503. First
keep only the column you care about, the caller in column 2, then count.

**Worked solution.**

```bash
cut -d';' -f2 exercises/02/calls.log | grep -c 5503
```

Output:

    14

**Common mistakes.** `grep -c 5503` on the whole file gives 23, which is
the calls from 5503 and the calls to 5503 together.

## Problem 3 — A busy day

**Problem.** Count the calls of each date.

**How to think about it.** The date and time are separated by a space,
so `cut` can split there. After that it is the same pattern as before:
sort, then count equal lines.

**Worked solution.**

```bash
cut -d' ' -f1 exercises/02/calls.log | sort | uniq -c
```

Output:

         20 2026-12-07
         20 2026-12-08

**Common mistakes.** Leaving out `sort`. Here it makes no difference,
because the log is in order already. In general, `uniq` only counts equal
lines that are next to each other.

## Challenge — The longest call

**Problem.** Print the line of the call with the most seconds of talking.

**How to think about it.** Sort by column 5 as a number, so that the
longest call is the last line. Then print only the last line.

**Worked solution.**

```bash
sort -t';' -k5 -n exercises/02/calls.log | tail -n 1
```

Output:

    2026-12-08 10:14:17;5501;5504;ANSWERED;390

**Common mistakes.** Leaving out `-n`. Without it, `sort` compares text
character by character, and `92` comes after `390` because 9 is greater
than 3.

## Done?

You can now find your way around a server and take a log file apart.
Next you will build the server itself: continue with
[Chapter 3](03-ubuntu-server.html).
