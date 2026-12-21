# 21a. Reports for the office

Chapter 21 ended with single questions. The office asks for something else:
a list of customers who were missed, the cost of each phone, the hour at
which nobody answers. This page builds these reports from one common step,
and turns them into files that other people can open.

## Records to practise on

Your own database has only a few test calls. `21a-sample-calls.sql.txt` has
made-up records for November 2026, 316 calls in an office like ours. They go
into a separate database, `cdrpractice`:

```bash
cd exercises/21/practice
sudo mariadb < 21a-sample-calls.sql.txt
sudo mariadb cdrpractice < 21a-calls-view.sql.txt
mariadb -u cdrreader -p cdrpractice
```

The second file is explained below. All queries on this page are also in
`exercises/21/practice/21a-reports.sql.txt`.

## Look at single calls first

Before you count, look at a few rows. One call to the ring group 2002, and
one customer whom nobody answered:

    SELECT start, src, dst, dstchannel, lastapp, disposition, billsec FROM cdr WHERE ...

    | 2026-11-02 10:35:31 | 5503         | 2002 | PJSIP/101-00000097 | Dial     | ANSWERED  |  56 |
    | 2026-11-02 10:35:31 | 5503         | 2002 | PJSIP/102-00000099 | Dial     | NO ANSWER |   0 |
    | 2026-11-19 12:04:11 | 084000000012 | 5500 | PJSIP/101-0000058b | Dial     | NO ANSWER |   0 |
    | 2026-11-19 12:04:31 | 084000000012 | 5500 |                    | Playback | ANSWERED  |   2 |

Two calls, four rows. The first call was answered, although one row says
`NO ANSWER`. The second was missed, although one row says `ANSWERED`: that is
only the recorded message. Every report has to deal with this. So do it
once, in one place.

## One row for each call

A **view** is a query with a name. It looks like a table, but it stores
nothing. `21a-calls-view.sql.txt` creates the view `calls`:

```sql
CREATE OR REPLACE VIEW calls AS
SELECT linkedid,
       MIN(start)       AS start,
       MAX(end)         AS end,
       MIN(src)         AS src,
       MIN(dst)         AS dst,
       MIN(accountcode) AS phone,
       CASE
           WHEN MIN(channel)    LIKE 'PJSIP/provider%' THEN 'in'
           WHEN MAX(dstchannel) LIKE 'PJSIP/provider%' THEN 'out'
           ELSE 'internal'
       END AS direction,
       MAX(disposition = 'ANSWERED' AND dstchannel <> '')                  AS talked,
       MAX(IF(dstchannel <> '', duration - billsec, 0))                    AS ring_seconds,
       MAX(IF(disposition = 'ANSWERED' AND dstchannel <> '', billsec, 0))  AS talk_seconds
FROM cdr
GROUP BY linkedid;
```

- `GROUP BY linkedid` puts all rows of a call together. `MIN` and `MAX`
  choose one value from them.
- `CASE` takes the first line that is true. A call is *in* if it began on the
  channel of the provider, and *out* if it was sent there.
- A comparison is 1 when it is true and 0 when not. So `talked` is 1 if **any**
  row was answered by a phone.
- `duration - billsec` is the time before the answer: the ringing.

If your trunk has another name, change `provider` in this file. Now the first
report is short:

    SELECT direction, COUNT(*) AS calls, SUM(talked) AS talked,
           ROUND(100 * SUM(talked) / COUNT(*)) AS percent,
           SEC_TO_TIME(SUM(talk_seconds)) AS talk_time
    FROM calls GROUP BY direction;

    +-----------+-------+--------+---------+-----------+
    | direction | calls | talked | percent | talk_time |
    +-----------+-------+--------+---------+-----------+
    | in        |   128 |     98 |      77 | 04:41:23  |
    | internal  |   110 |     90 |      82 | 01:48:45  |
    | out       |    78 |     65 |      83 | 03:15:09  |
    +-----------+-------+--------+---------+-----------+

## Whom do we have to call back?

30 customers were missed. Most of them are no longer waiting: somebody
called them back, or they tried again and got through. Interesting are the
others.

```sql
SELECT src AS customer, COUNT(*) AS missed, MAX(start) AS last_try
FROM calls AS missed
WHERE direction = 'in'
  AND NOT talked
  AND NOT EXISTS (SELECT 1
                  FROM calls AS later
                  WHERE later.talked
                    AND later.start > missed.start
                    AND (later.dst = CONCAT('9', missed.src)
                         OR (later.direction = 'in' AND later.src = missed.src)))
GROUP BY src
ORDER BY missed DESC, last_try DESC;
```

`NOT EXISTS` means: keep this call only if the query inside finds nothing.
The inner query searches for a *later* conversation with the same number, in
either direction. `CONCAT('9', ...)` adds the 9 that we dial for an outside
line.

    +--------------+--------+---------------------+
    | customer     | missed | last_try            |
    +--------------+--------+---------------------+
    | 084000000012 |      3 | 2026-11-20 12:09:03 |
    | 02100002004  |      1 | 2026-11-24 15:23:01 |
    +--------------+--------+---------------------+

Somebody tried three times in two days and never reached anyone. This list is
worth reading every evening.

## When do we miss them?

```sql
SELECT HOUR(start) AS hour,
       COUNT(*) AS calls,
       SUM(NOT talked) AS missed,
       REPEAT('#', SUM(NOT talked)) AS picture
FROM calls
WHERE direction = 'in'
GROUP BY hour
ORDER BY hour;
```

    | hour | calls | missed | picture        |
    |    8 |    12 |      4 | ####           |
    |    9 |    26 |      1 | #              |
    |   10 |    22 |      4 | ####           |
    |   11 |     6 |      0 |                |
    |   12 |    16 |     14 | ############## |
    |   13 |     9 |      2 | ##             |

The front desk has lunch at twelve, and so do the customers who call then.
If 5500 rang a second phone from 12 to 13, some of these calls would be answered.

Report 3 in the file shows how long the others waited: 20 of the 98 answered
calls rang for more than ten seconds.

## What does each phone cost?

A provider has a price for each kind of number, and most count every minute
that has begun. `CEIL` rounds up: a call of 61 seconds is two minutes.

```sql
SELECT phone,
       CASE
           WHEN dst LIKE '900%' THEN 'international'
           WHEN dst LIKE '908%' THEN 'mobile'
           WHEN dst LIKE '90%'  THEN 'long distance'
           ELSE 'local'
       END AS kind,
       COUNT(*) AS calls,
       SUM(CEIL(talk_seconds / 60)) AS minutes
FROM calls
WHERE direction = 'out' AND talked
GROUP BY phone, kind
ORDER BY phone, minutes DESC;
```

The order in `CASE` matters: `90%` also fits `900...` and `908...`, so it
comes after them. Compare the sum of the minutes with the bill of the
provider once a month. A small difference is normal. A large one means
calls that did not pass through your dialplan, or a wrong count.

::: warn
A list of calls for each person is a tool for control. In many countries
you may not use it like that without telling people, or without their
agreement. Ask before you send report 5 to anybody.
:::

## Give it to other people

`mariadb` draws a table only on the screen. With `>` it writes columns that
are separated by tabs. Every spreadsheet program opens such a file:

```bash
mariadb -u cdrreader -p cdrpractice -e "SELECT * FROM calls WHERE direction = 'in'" > incoming.tsv
```

In the import window, set the columns `src` and `dst` to *text*. Otherwise
the program takes `084000000012` for a number and removes the 0.

For the real records, create the view there as well:

```bash
sudo mariadb asteriskcdr < 21a-calls-view.sql.txt
```

## Delete old records

`cdrreader` and `asterisk` cannot delete anything, so an administrator has to
do it. Decide first how long the records are needed. Look before you delete,
for example with twelve months:

```bash
sudo mariadb asteriskcdr -e "SELECT COUNT(*) FROM cdr WHERE start < NOW() - INTERVAL 12 MONTH"
sudo mariadb asteriskcdr -e "DELETE FROM cdr WHERE start < NOW() - INTERVAL 12 MONTH"
```

Both lines have the same condition. Remember `Master.csv`: it contains the
same data and is not affected by this.

::: try-this
Run `21a-reports.sql.txt` for your own records, with `asteriskcdr` in place of
`cdrpractice`. Call 5502 without an answer. Which of the numbers change?
:::

## Homework

::: homework
### Problem 1 — What happened?

Read these rows of one database. How many calls are they, and what did the
caller experience?

    | linkedid | src          | dst           | dstchannel        | lastapp  | disposition | duration | billsec |
    | ...1200  | 02100001000  | 9084000000003 | PJSIP/provider-a1 | Dial     | BUSY        |        0 |       0 |
    | ...1204  | 5503         | 2002          | PJSIP/101-a5      | Dial     | NO ANSWER   |        6 |       0 |
    | ...1204  | 5503         | 2002          | PJSIP/102-a6      | Dial     | ANSWERED    |       40 |      34 |
    | ...1209  | 084000000004 | 5500          | PJSIP/101-aa      | Dial     | NO ANSWER   |       11 |       0 |
    | ...1213  | 5501         | 5504          | PJSIP/104-ae      | Dial     | NO ANSWER   |       20 |       0 |
    | ...1213  | 5501         | 5504          |                   | Playback | ANSWERED    |        3 |       3 |

### Problem 2 — Monday

For each day of the week, beginning with Monday: the number of calls from
customers, and the share that was missed.
`exercises/21/homework/21a-02-queries.sql.txt`.

### Problem 3 — Who is never at the desk?

For internal calls that nobody answered: how many for each number that was
dialled?

### Challenge — Enough lines?

What is the largest number of outside lines that were in use at the same
time? Compare it with `MAX_OUTSIDE_CALLS` from Chapter 19.
:::

Stuck or finished? Open the
[homework solutions page](21a-more-reports-solutions.html).
