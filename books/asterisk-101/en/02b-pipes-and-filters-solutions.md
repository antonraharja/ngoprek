# 02b. Pipes and filters — Homework solutions

Try every problem on your own first. Build each line from the left, and look at the
output after every piece.

## Problem 1 — One bad hour

**Problem.** Calls of one hour that nobody answered.

**How to think about it.** Two conditions: the time, and "not answered". The time is
at the beginning of the line. `-v` turns a search around.

**Worked solution.**

```bash
grep '^2026-12-08 09:' calls.log | grep -v ANSWERED
```

Output:

    2026-12-08 09:15:56;5502;5503;BUSY;0
    2026-12-08 09:40:05;5503;5501;BUSY;0

**Common mistakes.** `grep 09:` without the date and the `^`. It also finds the calls of
7 December, and it would find 08:09:12, nine minutes past eight.

## Problem 2 — Hard to reach

**Problem.** Missed calls for each called number.

**How to think about it.** First throw away the answered calls, as long as the whole
line is there. Then keep the column, sort and count.

**Worked solution.**

```bash
grep -v ANSWERED calls.log | cut -d';' -f3 | sort | uniq -c | sort -rn
```

Output:

          5 5501
          4 5502
          3 5504
          3 5503

5501, the front desk, missed 5 of its 10 calls.

**Common mistakes.** Putting `cut` before `grep`. After `cut -f3`, only the phone
number is left, and there is no `ANSWERED` to search for.

## Challenge — Minutes per hour

**Problem.** A sum for each hour.

**How to think about it.** It is the line for the callers from this page, with another
key: the hour in place of column 2.

**Worked solution.**

```bash
awk -F';' '{ s[substr($1, 12, 2)] += $5 } END { for (h in s) print h, s[h] }' calls.log | sort
```

Output:

    08 2256
    09 1552
    10 952

For minutes, print `s[h] / 60`.

**Common mistakes.** Leaving out `sort` at the end. `awk` prints the keys of a list in
no particular order.

## Done?

You can question any log file now. Chapter 3 builds the server:
[Ubuntu Server and a fixed address](03-ubuntu-server.html).
