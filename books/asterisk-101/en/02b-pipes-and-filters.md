# 02b. Pipes and filters

Chapter 2 counted calls with one long line of commands. This page shows how such a
line is built, one piece at a time, and adds what is often missing: exact search
patterns, adding up numbers, and saving the result. Asterisk writes all its logs
as text, so you will use this until the last chapter.

All examples use `exercises/02/calls.log`: date and time, caller, called number,
result, seconds. To type less, go to its directory:

```bash
cd ~/exercises/02
```

## Build it piece by piece

The question: which phone was called how often? Start with the part that finds the
data, and look at the output before you add the next command.

```bash
cut -d';' -f3 calls.log | head -n 4
```

Output:

    5501
    5503
    5501
    5504

This is the right column. Count equal lines:

```bash
cut -d';' -f3 calls.log | uniq -c | head -n 4
```

Output:

          1 5501
          1 5503
          1 5501
          1 5504

5501 appears twice. `uniq` compares a line only with the one before it. So equal
lines have to be next to each other first:

```bash
cut -d';' -f3 calls.log | sort | uniq -c
```

Output:

         10 5501
          9 5502
          9 5503
         12 5504

`head -n 4` at the end of an unfinished line keeps the output short. Remove it when
the line is right. And do a quick check: 10 + 9 + 9 + 12 is 40, and the file has 40
lines. If the sum is wrong, a filter took away too much.

## Search for exactly what you mean

`grep 5501` finds 5501 anywhere in the line. These signs make a pattern exact:

| Sign | Meaning | Example |
|---|---|---|
| `^` | beginning of the line | `^2026-12-08` |
| `$` | end of the line | `;0$` |
| `.` | any one character | `550.` |
| `.*` | anything, also nothing | `;5503;.*BUSY` |
| `[12]` | one of these characters | `550[12]` |

Always put a pattern in single quotes. Otherwise the shell replaces some of these
signs itself.

```bash
grep -c 5501 calls.log
```

Output:

    19

```bash
grep -c ';5501;55' calls.log
```

Output:

    9

The first number counts all lines with 5501. The second counts only those where
another number follows it: calls *from* 5501.

What happened on 8 December between nine and ten?

```bash
grep '^2026-12-08 09:' calls.log
```

Output:

    2026-12-08 09:03:45;5503;5501;ANSWERED;100
    2026-12-08 09:13:17;5503;5504;ANSWERED;179
    ...

With two `grep` commands in a row, both conditions must be true. `grep -E 'a|b'`
means one *or* the other:

```bash
grep '^2026-12-08' calls.log | grep -c ANSWERED
```

Output:

    14

```bash
grep -c -E 'BUSY|NO ANSWER' calls.log
```

Output:

    15

`-B 1` and `-A 1` also print one line before and one after the match. In a log,
the reason is often there:

```bash
grep -B 1 -A 1 ';390$' calls.log
```

Output:

    2026-12-08 10:02:38;5502;5501;ANSWERED;198
    2026-12-08 10:14:17;5501;5504;ANSWERED;390
    2026-12-08 10:23:38;5504;5501;NO ANSWER;0

## Cut by position

Dates have no `;` inside. `cut -c` counts characters instead of columns. The hour
is in characters 12 and 13:

```bash
cut -c12-13 calls.log | sort | uniq -c
```

Output:

         16 08
         16 09
          8 10

And `-f2,3` keeps two columns. Who calls whom the most?

```bash
cut -d';' -f2,3 calls.log | sort | uniq -c | sort -rn | head -n 3
```

Output:

          6 5503;5501
          5 5503;5504
          5 5502;5503

## Calculate with awk

The commands so far can count lines, but not add up seconds. `awk` can. It reads
the file line by line and splits each line into `$1`, `$2` and so on:

```bash
awk -F';' '$5 > 300' calls.log
```

Output:

    2026-12-07 08:12:00;5502;5503;ANSWERED;383
    2026-12-07 08:54:16;5501;5503;ANSWERED;318
    2026-12-07 09:07:17;5502;5504;ANSWERED;346
    2026-12-08 08:18:43;5502;5503;ANSWERED;340
    2026-12-08 10:14:17;5501;5504;ANSWERED;390

`-F';'` is the separator. The part in quotes is a condition, and `awk` prints the
lines where it is true. Braces contain what to do with each line. The part after
`END` runs once, after the last line:

```bash
awk -F';' '{ s += $5 } END { print s }' calls.log
```

Output:

    4760

`s += $5` adds column 5 to `s`. With a condition in front, only some of the lines
count. Number of answered calls, seconds, and the average:

```bash
awk -F';' '$4 == "ANSWERED" { n++; s += $5 } END { print n, s, s/n }' calls.log
```

Output:

    25 4760 190.4

One sum for each caller needs a list, `s[$2]`, with the caller as the key:

```bash
awk -F';' '{ s[$2] += $5 } END { for (p in s) print p, s[p] }' calls.log | sort
```

Output:

    5501 1340
    5502 1759
    5503 1026
    5504 635

Chapter 2 counted the most calls for 5503. The longest time on the phone belongs to
5502. Two questions, two answers.

## Where does the output go?

A program has two outputs: one for results and one for error messages. `>` takes
only the first:

```bash
grep BUSY calls.log nosuch.log > busy.txt
```

Output:

    grep: nosuch.log: No such file or directory

| Written | What it does |
|---|---|
| `> file` | results into a file, replaces it |
| `>> file` | results to the end of a file |
| `2> file` | error messages into a file |
| `2> /dev/null` | throws error messages away |
| `\| tee file` | into a file, and also on to the screen or the next command |

::: warn
Never write to the file that you are reading. `sort calls.log > calls.log` leaves an
**empty file**: the shell empties it before `sort` starts to read. Write to a new
file, or use `sort -o calls.log calls.log`, which reads everything first.
:::

## Keep it

When you need a line for the third time, put it in a file.
`exercises/02/practice/02b-report.sh` contains four lines from this page. `"$1"`
stands for the first word after the name of the script:

```bash
bash practice/02b-report.sh calls.log
```

Output:

    Calls in the file:
    40
    Results:
         25 ANSWERED
          9 NO ANSWER
          6 BUSY
    ...

Without a file name it says how to use it, and stops. Read it with `less`. You know
every command in it.

::: try-this
Print the three longest calls, the longest first, with `sort` and `head`. Then do
the same only for calls from 5502. At which place in the line does the `grep` go,
and does it matter?
:::

## Homework

::: homework
### Problem 1 — One bad hour

Which calls on 8 December between 9:00 and 9:59 did *not* reach anybody?

### Problem 2 — Hard to reach

Count for each *called* number how many calls were not answered, the largest number
first. Who is the hardest to reach?

### Challenge — Minutes per hour

Add up the seconds of talking for each hour of the day. In `awk`,
`substr($1, 12, 2)` takes two characters from the first column, beginning with the
twelfth.
:::

Stuck or finished? Open the
[homework solutions page](02b-pipes-and-filters-solutions.html).
