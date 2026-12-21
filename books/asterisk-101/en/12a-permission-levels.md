# 12a. Permission levels for a larger office

Three groups with two or three includes are easy to read. With ten groups
and eight includes, nobody can say any more what the phone in the lobby
may dial. This page builds the same thing from levels, shows the mistake
that nested includes invite, and checks the result with a script.

Everything is in `exercises/12/practice/12a-levels.conf`. No phone
uses it yet:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/12/practice/12a-levels.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Start with a table

Write down who may dial what before you write any context:

| | Front desk | Colleagues | Services |
|---|---|---|---|
| Lobby | yes | | |
| Warehouse | yes | yes | |
| Store | yes | yes | during office hours |
| Office | yes | yes | yes |

The rows are groups of phones, the columns are contexts with extensions.
In this table each row has everything that the row above has, and
something more. When a table looks like this, you can use **levels**.

## Levels

```ini
[level-1]
include = front-desk

[level-2]
include = level-1
include = internal

[level-3]
include = level-2
include = services
```

A context that is included can have includes itself. `level-3` contains
`level-2`, which contains `level-1`. The groups then need one level and
`invalid`:

```ini
[big-lobby]
include = level-1
include = invalid

[big-warehouse]
include = level-2
include = invalid

[big-office]
include = level-3
include = invalid
```

When you add a service, you add it to one level, and every group with this
level or a higher one gets it. In Chapter 12 you would have to find every
group by hand.

| | Includes per group (Chapter 12) | Levels |
|---|---|---|
| Easy to read | with few groups | with many groups |
| A group that differs | simple | needs an extra include |
| A new service | several places | one place |

Levels are not better in general. The book keeps the simple form, because
it has three groups.

## One number out of many

The lobby may only call 5501. `internal` contains all phones, so it is too
much. A small context lends out exactly one number:

```ini
[front-desk]
exten = 5501,1,Goto(internal,5501,1)
```

`Goto` jumps to the real extension. If you change how phones ring in
`internal`, it changes here too. Copying the `Dial` line would create a
second version that somebody forgets.

A `Goto` into a context does not open the rest of it. The caller cannot
dial anything else from there.

## `invalid` belongs to the group, not to the level

It is tempting to put `invalid` into the level, because every group needs
it:

```ini
[wrong-level]
include = internal
include = invalid

[wrong-office]
include = wrong-level
include = services
```

Ask for 88:

```bash
sudo asterisk -rx "dialplan show 88@wrong-office"
```

Output:

    [ Included context 'invalid' created by 'pbx_config' ]
      '_X.' =>          1. NoOp(${CALLERID(num)} may not dial ${EXTEN}, or it does not exist)
    ...
    [ Included context 'services' created by 'pbx_config' ]
      '88' =>           1. Answer()
    ...

Asterisk goes through `wrong-level` **completely**, with everything that it
includes, before it looks at the next include:

```flowchart
N a action 0 0 wrong-office
N b action 1 0 wrong-level
N c action 1 1 internal|no match for 88
N d action 1 2 invalid|matches, stop
N e action 2 0 services|never reached
E a b
E b c route=down
E c d route=down
E b e
```

So the rule from Chapter 12, "`invalid` is last", has a second half: it is
last **in the context of the phone**, and nowhere else.

## An include with a time

An include can be valid only at certain times:

```ini
[big-store]
include = level-2
include = services,08:00-17:00,mon-fri,*,*
include = invalid
```

The four parts are times, weekdays, days and months. Chapter 13 explains
how to write them. Outside of these hours it is as if the line did not
exist. A call from the store to 88 on a Saturday evening:

    -- Executing [88@big-store:1] NoOp("PJSIP/104-0000001b", "5504 may not dial 88, or it does not exist") in new stack

`dialplan show 88@big-store` also pays attention to the clock. In the
evening it shows only `invalid`. If a number works in the morning and not
in the afternoon, look for includes with a time.

## Check the plan with a script

You changed a level. Is the lobby still closed? With four groups and five
numbers that is twenty calls, or one script. `exercises/12/plan.txt`
contains the table from the beginning in a form that a program can read:

    # group         number  context that must answer
    big-lobby       5501    front-desk
    big-lobby       5502    invalid
    big-office      88      services
    wrong-office    88      services

`exercises/12/check-plan.sh` asks `dialplan show` for each line and
compares the first context with the third column. This is the part that
does the work:

```bash
    found=$(asterisk -rx "dialplan show $number@$group" < /dev/null \
        | grep -o "ontext '[^']*'" | head -n 1 | cut -d "'" -f 2) || true
```

`grep -o` finds `ontext 'services'`, `head` keeps the first one, and `cut`
takes the text between the quotes. The C is missing on purpose: the
output contains both `Context` and `Included context`.

```bash
sudo bash exercises/12/check-plan.sh exercises/12/plan.txt
```

Output:

    ok     big-lobby 5501 front-desk
    ok     big-lobby 5502 invalid
    ok     big-lobby 88 invalid
    ok     big-warehouse 5501 front-desk
    ok     big-warehouse 5502 internal
    ok     big-warehouse 88 invalid
    ok     big-office 5503 internal
    ok     big-office 88 services
    ok     big-office 12345 invalid
    WRONG  wrong-office 88: expected services, found invalid
    1 wrong

The line with `WRONG` is the mistake from above. Write down the numbers that must
be **refused** as well. A missing permission is reported by a colleague
within the hour. One permission too many is reported by the telephone
bill.

::: try-this
Put phone 104 into `big-lobby`: change `context=` in
`/etc/asterisk/pjsip.d/phones.conf`, and run `pjsip reload`. Call 5501,
5502 and 88. Then change it back to `warehouse`.
:::

## Homework

::: homework
### Problem 1 — Read the levels

Answer from the file, then check with `dialplan show`.

1. Which contexts does a call from `big-office` to 5502 pass, in which
   order, until it finds a match?
2. `front-desk` and `internal` both contain 5501. Which one does
   `big-warehouse` use? Does the caller notice?
3. You add `include = services` to `level-1`. Which groups change?

### Problem 2 — The meeting room

The phone in the meeting room can call every colleague and the echo test
86, but no other service.
`exercises/12/homework/12a-01-meeting-room.conf`.

### Challenge — Your own plan

Write a `plan.txt` for the real contexts `office`, `store` and
`warehouse`, with at least one refused number for each. Let the script
check it.
:::

Stuck or finished? Open the
[homework solutions page](12a-permission-levels-solutions.html).
