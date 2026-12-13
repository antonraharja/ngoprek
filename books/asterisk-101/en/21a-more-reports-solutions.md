# 21a. Reports for the office — Homework solutions

Try every problem on your own first. The queries are in
`exercises/21/homework/solutions/21a-02-queries.sql.txt`. The results below
are from the practice database.

## Problem 1 — What happened?

**Problem.** Read six rows.

**How to think about it.** Rows with the same `linkedid` are one call. Then
look at `dstchannel`: if it is empty, Asterisk itself answered.

**Worked solution.** Four calls:

1. `1200`: somebody in the office called a mobile number, and it was busy.
   `src` is the number of the office. Only `accountcode` would tell which
   phone it was.
2. `1204`: the store called the ring group. 101 and 102 rang for six
   seconds, then 102 answered and they talked for 34.
3. `1209`: a customer hung up after eleven seconds of ringing. There is no
   second row, because they did not wait for the message.
4. `1213`: 5501 called the warehouse. Nobody answered for 20 seconds, and the
   caller heard the message for three.

**Common mistakes.** Counting `1209` and `1213` as the same kind. In the first
one, the caller gave up. In the second, we did.

## Problem 2 — Monday

**Problem.** Calls and the missed share for each day of the week.

**How to think about it.** `DAYNAME` gives the name, but sorting by it puts
Friday first. `WEEKDAY` gives 0 for Monday to 6 for Sunday.

**Worked solution.**

```sql
SELECT DAYNAME(start) AS day,
       COUNT(*) AS calls,
       ROUND(100 * SUM(NOT talked) / COUNT(*)) AS missed_percent
FROM calls
WHERE direction = 'in'
GROUP BY WEEKDAY(start), day
ORDER BY WEEKDAY(start);
```

    +-----------+-------+----------------+
    | day       | calls | missed_percent |
    +-----------+-------+----------------+
    | Monday    |    31 |             16 |
    | Tuesday   |    24 |             29 |
    | Wednesday |    23 |             22 |
    | Thursday  |    27 |             30 |
    | Friday    |    23 |             22 |
    +-----------+-------+----------------+

**Common mistakes.** Reading too much into it. With about 25 calls a day of
the week, two missed calls more or less change the share by eight percent.

## Problem 3 — Who is never at the desk?

**Problem.** Missed internal calls for each number.

**How to think about it.** "Internal" and "nobody answered" are two columns of
the view. The number that was dialled is `dst`.

**Worked solution.**

```sql
SELECT dst, COUNT(*) AS not_answered
FROM calls
WHERE direction = 'internal' AND NOT talked
GROUP BY dst
ORDER BY not_answered DESC;
```

    +------+--------------+
    | dst  | not_answered |
    +------+--------------+
    | 5502 |            7 |
    | 5504 |            6 |
    | 5503 |            4 |
    | 5501 |            3 |
    +------+--------------+

**Common mistakes.** Forgetting that `NOT talked` includes busy calls. A busy
phone has somebody at the desk. Add `AND ring_seconds > 0` to leave them out.

## Challenge — Enough lines?

**Problem.** The largest number of outside calls at one moment.

**How to think about it.** The number only grows when a call begins. So it is
enough to look at those moments: for each call, count the calls that had
already begun and had not ended. A table can be joined with itself, under
two names.

**Worked solution.**

```sql
SELECT MAX(at_once) AS lines_in_use
FROM (SELECT this.linkedid, COUNT(*) AS at_once
      FROM calls AS this
      JOIN calls AS other
        ON other.start <= this.start AND other.end > this.start
      WHERE this.direction <> 'internal' AND other.direction <> 'internal'
      GROUP BY this.linkedid) AS moments;
```

The result is 2. That is also the limit for calls to the outside. But calls
from customers use a line as well, and the limit in Chapter 19 does not count
them. Ask the provider how many calls at once your contract allows.

**Common mistakes.** Writing `other.start < this.start`. Then a call does not
count itself, and the result is one too small.

## Done?

You can answer questions that nobody has asked yet. Next, the server gets a
voice of its own: [Chapter 22](22-recording-prompts.html).
