# 21. Call records

How many calls did we miss last week? Who talked for two hours to another
city? Asterisk writes a **CDR** (call detail record) for every call. In
this chapter you find these records, store them in a database, and ask
questions.

## The file that is already there

Without any configuration, Asterisk writes one line per record to
`/var/log/asterisk/cdr-csv/Master.csv`:

```bash
sudo tail -n 1 /var/log/asterisk/cdr-csv/Master.csv
```

Output:

    "","5501","5502","office","""Front Desk"" <5501>","PJSIP/101-0000000b","PJSIP/102-0000000c","Dial","PJSIP/102,20","2026-12-12 01:58:01",,"2026-12-12 01:58:01",0,0,"BUSY",...

That is enough for a quick look. The times in this file are in UTC, not in
your time zone. For questions, a database is better.

## What a record contains

| Field | Meaning |
|---|---|
| `start`, `answer`, `end` | When it began, was answered, ended. |
| `src`, `dst` | The caller's number and the number dialled. |
| `clid` | Name and number of the caller. |
| `channel`, `dstchannel` | The two legs. |
| `lastapp`, `lastdata` | The last application, for example `Dial`. |
| `duration` | Seconds from start to end. |
| `billsec` | Seconds of talking, from the answer to the end. |
| `disposition` | `ANSWERED`, `NO ANSWER`, `BUSY` or `FAILED`. |
| `accountcode` | A text of your choice that belongs to the phone. |
| `linkedid` | The same for all records that belong to one call. |

Two things surprise most people:

- One call can produce **several records**. If `Dial` rings two phones, there
  is one for each.
- A call answered by *voicemail*, by the echo test or by a recorded message
  is `ANSWERED`. The record tells you that Asterisk answered, not that a
  person did. When a person answered, `dstchannel` is filled in as well.

## Install the database

```bash
sudo apt install mariadb-server odbc-mariadb
```

MariaDB is the database. **ODBC** is the standard connection that Asterisk
uses to reach it.

`exercises/21/cdr.sql.txt` creates the database, one table, and two users:

```sql
-- Asterisk can only add records.
CREATE USER 'asterisk'@'localhost' IDENTIFIED BY 'CHANGE-ME-writer';
GRANT SELECT, INSERT ON asteriskcdr.cdr TO 'asterisk'@'localhost';

-- People and reports can only read them.
CREATE USER 'cdrreader'@'localhost' IDENTIFIED BY 'CHANGE-ME-reader';
GRANT SELECT ON asteriskcdr.cdr TO 'cdrreader'@'localhost';
```

`asterisk` may add records and not delete or change them. `cdrreader` may
only read. If a report has a mistake, it cannot damage anything. Set both
passwords, then run the file:

```bash
nano exercises/21/cdr.sql.txt
```

```bash
sudo mariadb < exercises/21/cdr.sql.txt
```

## Connect Asterisk

Three small files:

1. `exercises/21/odbc.ini` tells ODBC where the database is.

```ini
[asteriskcdr]
Description = Asterisk call records
Driver      = MariaDB Unicode
Server      = localhost
Socket      = /run/mysqld/mysqld.sock
Database    = asteriskcdr
```

2. `exercises/21/res_odbc.conf` gives Asterisk the name, the user and the
   password.

```ini
[asteriskcdr]
enabled => yes
dsn => asteriskcdr
username => asterisk
password => CHANGE-ME-writer
pre-connect => yes
```

3. `exercises/21/cdr_adaptive_odbc.conf` says which table to fill.

```ini
[asteriskcdr]
connection=asteriskcdr
table=cdr
```

*Adaptive* means that Asterisk looks at the columns of the table and fills
those whose names it knows.

```bash
nano exercises/21/res_odbc.conf
```

```bash
sudo install -m 644 exercises/21/odbc.ini /etc/odbc.ini
sudo install -o asterisk -g asterisk -m 640 exercises/21/res_odbc.conf exercises/21/cdr_adaptive_odbc.conf /etc/asterisk/
sudo asterisk -rx "core restart now"
sudo asterisk -rx "odbc show"
```

Output:

    ...
        Number of active connections: 1 (out of 1)

`0` connections and a `Last fail connection attempt` mean that it did not
work. The reason is in `messages.log`. Usually it is the password.

## Who made the call?

For outside calls, Chapter 19 replaced the caller ID with the number of
the office. So `src` is the same for all of them. Give every phone an
**account code**, which no dialplan changes. Add one line to each endpoint
in `/etc/asterisk/pjsip.d/phones.conf`:

    [101](phone)
    context=office
    accountcode=5501
    ...

with 5502 for 102 and so on, then run `pjsip reload`.

## Ask questions

Make a few calls, then open the database. The `-p` asks for the password of
`cdrreader`:

```bash
mariadb -u cdrreader -p asteriskcdr
```

Output:

    SELECT start, src, dst, disposition, duration, billsec FROM cdr;

    +---------------------+-------------+--------------+-------------+----------+---------+
    | start               | src         | dst          | disposition | duration | billsec |
    +---------------------+-------------+--------------+-------------+----------+---------+
    | 2026-12-12 09:00:33 | 5503        | 5501         | ANSWERED    |       11 |       9 |
    | 2026-12-12 09:00:41 | 5501        | 88           | ANSWERED    |        9 |       9 |
    | 2026-12-12 09:00:59 | 02100001000 | 902100009999 | BUSY        |        0 |       0 |
    | 2026-12-12 09:00:50 | 02100001000 | 92000000     | ANSWERED    |       11 |       9 |
    | 2026-12-12 09:01:07 | 5504        | 88           | ANSWERED    |        8 |       8 |
    | 2026-12-12 09:01:15 | 5503        | 2002         | ANSWERED    |       11 |       9 |
    | 2026-12-12 09:01:15 | 5503        | 2002         | NO ANSWER   |        2 |       0 |
    +---------------------+-------------+--------------+-------------+----------+---------+

This is **SQL**, the language of databases. Read it as a sentence: select
these columns from this table. The last two rows are one call to a number
that rang two phones (Chapter 25). One phone answered, the other did not.

| Part | Meaning | Example |
|---|---|---|
| `WHERE` | only these rows | `WHERE disposition = 'NO ANSWER'` |
| `ORDER BY` | sort | `ORDER BY start DESC` (newest first) |
| `LIMIT` | at most this many | `LIMIT 10` |
| `COUNT`, `SUM`, `AVG` | calculate over many rows | `SUM(billsec)` |
| `GROUP BY` | once for each value | `GROUP BY src` |

How long did each phone talk to the outside?

    SELECT accountcode, SUM(billsec) AS seconds
    FROM cdr
    WHERE dstchannel LIKE 'PJSIP/provider%'
    GROUP BY accountcode;

To count *calls* and not rows, count the different values of `linkedid`:

    SELECT COUNT(*) AS rows_found, COUNT(DISTINCT linkedid) AS calls FROM cdr;

::: try-this
Call 5502, let it ring until nobody answers, and look at the
records. There are two: one for the ringing, one for the message. Then
call 88 and hang up after three seconds. Compare `duration` and
`billsec` of both.
:::

::: warn
Call records are personal data. They show who talked to whom and when.
Decide who may read them and when they are deleted, and tell your
colleagues that they exist. Many countries have laws about this.
:::

## More on this chapter

One page goes deeper, with more examples and homework:

- [21a Reports for the office](21a-more-reports.html)

## Homework

Write the queries into `exercises/21/homework/reports.sql.txt` and run the
file:

```bash
mariadb -t -u cdrreader -p asteriskcdr < exercises/21/homework/reports.sql.txt
```

::: homework
### Problem 1 — Today

All calls of today, newest first, with time, caller, number, result and
seconds of talking.

### Problem 2 — Who calls the most?

The number of calls each phone made, the busiest first. Use
`accountcode`.

### Problem 3 — How many are answered?

For each day, the number of calls and the share that was answered, in
percent.

### Challenge — The busiest hour

The number of calls for each hour of the day, 0 to 23.
:::

Stuck or finished? Open the
[homework solutions page](21-call-records-solutions.html).
