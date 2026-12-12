# 21. Call records — Homework solutions

Try every problem on your own first. Build a query in steps: first select
the rows, look at them, then group and count. All solutions are in
`exercises/21/homework/solutions/reports.sql.txt`.

## Problem 1 — Today

**Problem.** All calls of today, newest first.

**How to think about it.** `CURDATE()` is today at 00:00. Everything that
started at or after that moment is from today.

**Worked solution.**

```sql
-- Problem 1
SELECT start, src, dst, disposition, billsec
FROM cdr
WHERE start >= CURDATE()
ORDER BY start DESC;
```

**Common mistakes.** `WHERE start = CURDATE()`. That finds only calls that
started exactly at midnight.

## Problem 2 — Who calls the most?

**Problem.** Calls per phone, busiest first.

**How to think about it.** "Per phone" is `GROUP BY accountcode`. One call
can have several rows, so count different values of `linkedid`.

**Worked solution.**

```sql
-- Problem 2
SELECT accountcode, COUNT(DISTINCT linkedid) AS calls
FROM cdr
WHERE accountcode <> ''
GROUP BY accountcode
ORDER BY calls DESC;
```

**Common mistakes.** `COUNT(*)`. A call to a ring group with three phones
would count three times.

## Problem 3 — How many are answered?

**Problem.** Calls and the answered share for each day.

**How to think about it.** Count twice: all calls, and only those that a
person answered. A recorded message is `ANSWERED` too, but has no
`dstchannel`. `IF(condition, linkedid, NULL)` gives the number only when the
condition is true, and `COUNT` ignores `NULL`.

**Worked solution.**

```sql
-- Problem 3
SELECT DATE(start) AS day,
       COUNT(DISTINCT linkedid) AS calls,
       ROUND(100 * COUNT(DISTINCT IF(disposition = 'ANSWERED' AND dstchannel <> '',
                                      linkedid, NULL))
                 / COUNT(DISTINCT linkedid), 1) AS answered_percent
FROM cdr
GROUP BY day
ORDER BY day;
```

**Common mistakes.** Checking only `disposition`. Voicemail and the message
"nobody is available" then count as answered, and the result looks much
better than it is.

## Challenge — The busiest hour

**Problem.** Calls for each hour of the day.

**How to think about it.** `HOUR()` takes the hour out of a time. Group by
it.

**Worked solution.**

```sql
-- Challenge
SELECT HOUR(start) AS hour, COUNT(DISTINCT linkedid) AS calls
FROM cdr
GROUP BY hour
ORDER BY hour;
```

**Common mistakes.** Expecting 24 rows. An hour without calls has no row
at all.

## Done?

You know what happened on your phones. Next, the server gets a voice of
its own: [Chapter 22](22-recording-prompts.html).
