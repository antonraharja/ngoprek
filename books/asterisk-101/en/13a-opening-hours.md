# 13a. Opening hours and holidays

Chapter 13 opened the office from Monday to Friday. Real offices close on
holidays, open for half a day on Saturday, and have a night shift. This
page builds such a rule step by step and tests it without waiting for
the 17th of August.

The example is in `exercises/13/practice/13a-opening-hours.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/13/practice/13a-opening-hours.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## The four fields

    GotoIfTime(times,weekdays,days of the month,months?label)

A condition is true only if **all four** fields fit. Each field has the
same forms:

| Form | Example | Meaning |
|---|---|---|
| anything | `*` | always fits |
| one value | `sat` | Saturday |
| a range | `mon-fri` | Monday to Friday |
| several | `tue&sun` | Tuesday and Sunday |
| over the end | `22:00-05:59` | from the evening to the next morning |

`&` works for times as well, `08:00-12:00&13:00-18:00`. A range may go over
the end of the day, the week (`sat-mon`) or the year (`nov-jan`).

Two things that go wrong often:

- Times need minutes. `9-17` gives the warning `'9' isn't a valid start
  time`, and the condition is never true. Write `09:00-17:00`.
- The last minute is part of the range. At 17:00:30, `08:00-17:00` still
  says *open*. If the office closes at 17:00 sharp, write `08:00-16:59`.

## The order: special before normal

17 August 2026 is a Monday. `mon-fri` fits, and `17,aug` fits too. The
question that comes first decides. So ask about the exceptions first:

```flowchart
N a action 0 0 4131
N b decision 1 0 Holiday?|Fixed date or database
N f action 2 1 "Try again later"
N d decision 3 0 Mon-Fri 8-17 or|Sat 9-12?
N e action 4 0 Closed
N g action 4 1 Open
E a b
E b d label=no
E b f label=yes
E d e label=no
E d g label=yes
```

```ini
exten = 4131,1,NoOp(Is the office open?)
    same = n,GotoIfTime(*,*,1,jan?holiday)
    same = n,GotoIfTime(*,*,1,may?holiday)
    same = n,GotoIfTime(*,*,17,aug?holiday)
    same = n,GotoIfTime(*,*,25,dec?holiday)
    same = n,GotoIf($["${DB(holiday/${STRFTIME(${TESTTIME},,%Y-%m-%d)})}" != ""]?holiday)
    same = n,GotoIfTime(08:00-16:59,mon-fri,*,*?open)
    same = n,GotoIfTime(09:00-11:59,sat,*,*?open)
    same = n,Playback(ss-noservice)
    same = n,Hangup()
    same = n(holiday),Playback(please-try-call-later)
    same = n,Hangup()
    same = n(open),Playback(hello-world)
    same = n,Hangup()
```

What is left at the end is "closed". You do not have to describe the
night or the Sunday. Everything that is not open is closed. That is the
safe direction: if you forget a case, a caller hears a message, and no
phone rings in an empty office.

## Holidays that move

1 January is always 1 January. Idul Fitri and Nyepi have a different date
each year, and the government adds days. Nobody wants to change the
dialplan for that. Put these dates into AstDB, with the date as the key:

```bash
sudo asterisk -rx "database put holiday 2026-12-28 stocktaking"
sudo asterisk -rx "database show holiday"
```

Output:

    /holiday/2026-12-28                               : stocktaking

The line in the dialplan, from the inside out:

1. `STRFTIME(${TESTTIME},,%Y-%m-%d)` is the date of today as a text, such
   as `2026-12-28`. `TESTTIME` is explained below. Normally it is empty,
   and then the function takes the current time.
2. `DB(holiday/2026-12-28)` reads the value, here `stocktaking`.
3. `!= ""`: if there is any value, today is a holiday. The text itself is
   only for people.

Once a year, take the official list and enter the dates. Old ones do no
harm. `database deltree holiday` removes all of them.

## Test another day

You cannot wait until August. Do not change the clock of the server
either: logs and call records would get wrong times. The function
`TESTTIME` lets **one call** believe that it is another moment:

```ini
exten = _4132XXXXXXXX,1,Set(DAY=2026/${EXTEN:4:2}/${EXTEN:6:2})
    same = n,Set(TESTTIME()=${DAY} ${EXTEN:8:2}:${EXTEN:10:2}:00)
    same = n,NoOp(Pretending that it is ${DAY} ${EXTEN:8:2}:${EXTEN:10:2})
    same = n,Goto(4131,1)
```

After 4132 you dial month, day, hour and minute. 17 August, 10:00 is
`413208171000`:

    -- Executing [413208171000@office:2] Set("PJSIP/101-00000065", "TESTTIME()=2026/08/17 10:00:00") in new stack
    -- Executing [413208171000@office:3] NoOp("PJSIP/101-00000065", "Pretending that it is 2026/08/17 10:00") in new stack
    -- Goto (office,4131,1)
    -- Executing [4131@office:2] GotoIfTime("PJSIP/101-00000065", "*,*,1,jan?holiday") in new stack
    -- Executing [4131@office:3] GotoIfTime("PJSIP/101-00000065", "*,*,1,may?holiday") in new stack
    -- Executing [4131@office:4] GotoIfTime("PJSIP/101-00000065", "*,*,17,aug?holiday") in new stack
    -- Goto (office,4131,11)

`GotoIfTime` does not print `0` or `1`. If no `Goto` follows, the
condition was false.

::: warn
The date needs slashes and belongs after the `=`. With
`2026-08-17`, or with the date inside the parentheses as the built-in
manual of version 22.5.2 describes it, nothing happens and there is no
message. The call then uses the real time. Read the next lines in the
console to be sure that the test time is in use.
:::

Test the edges, not the middle:

| Dial | Moment | Result |
|---|---|---|
| 413208171000 | Monday, a fixed holiday | holiday |
| 413212281000 | Monday, in the database | holiday |
| 413212291659 | Tuesday, the last minute | open |
| 413212291700 | Tuesday, one minute later | closed |
| 413212261000 | Saturday morning | open |
| 413212261300 | Saturday afternoon | closed |

## Use it for the real number

4131 only plays messages. For 5500 in `internal.conf`, take the lines with
the conditions and keep its own last lines:

    same = n(open),Gosub(ring-phone,s,1(101,20))

::: note
The time zone is part of the clock. `timedatectl` shows it. A server that
runs in UTC opens an office in Jakarta seven hours late.
:::

::: try-this
Enter the date of today into the database and call 4131. Remove it with
`database del holiday` and the date, and call again.
:::

## Homework

::: homework
### Problem 1 — Read the conditions

When is each condition true?

1. `*,fri,13,*`
2. `18:00-07:59,mon-thu,*,*`
3. `*,*,1-7,*`
4. `10:00-15:00,sat&sun,*,jun-jul`

### Problem 2 — A shop

3135 plays `hello-world` while the shop is open: Monday to Saturday from
10:00 until 21:00, Sunday from 12:00 until 18:00, never on 1 January. The
starter has an extension for testing.
`exercises/13/homework/13a-01-shop.conf`.

### Challenge — The first Monday

On the first Monday of each month the office opens at 10:00 because of a
meeting. Which condition describes "the first Monday"? Where does the line
go?
:::

Stuck or finished? Open the
[homework solutions page](13a-opening-hours-solutions.html).
