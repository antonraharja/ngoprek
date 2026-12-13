# 09. Writing a dialplan

The dialplan decides what happens to every call. You have used two small
ones. This chapter explains the form of a line, adds steps that depend on
how a call ended, and splits the dialplan into several files.

## One line, word by word

    exten = 1000,1,Answer()
        same = n,Wait(1)

| Part | Name | Meaning |
|---|---|---|
| `exten =` | | Here starts an extension. |
| `1000` | extension | The number that was dialled. |
| `1` | priority | The number of the step. The first one must be 1. |
| `Answer()` | application | What to do. |
| `same =` | | The same extension as the line above. |
| `n` | priority | *next*: the previous number plus one. |
| `Wait(1)` | | An application with an argument in parentheses. |

You will also see `exten =>` instead of `exten =`. Both are the same. The
indentation is for the reader, Asterisk ignores it.

The steps run in order, 1, 2, 3, until the call ends or there is no next
step.

## The applications used so far

| Application | What it does |
|---|---|
| `Answer()` | Answers the call. Before that, the call is not connected yet. |
| `Wait(1)` | Waits one second. After `Answer`, this gives the sound time to start, so that the first word is not cut off. |
| `Playback(name)` | Plays a sound file. |
| `Dial(PJSIP/101,20)` | Calls an endpoint and connects it, for at most 20 seconds of ringing. |
| `Echo()` | Sends everything back to the caller. |
| `Busy(10)` | Plays the busy tone, for up to 10 seconds. |
| `Hangup()` | Ends the call. |
| `NoOp(text)` | Does nothing. The text appears in the console, which is useful for finding problems. |

## How did the call end?

In Chapter 7, the caller heard nothing when 102 was busy. `Dial` stores
its result in the variable `DIALSTATUS`:

| Value | Meaning |
|---|---|
| `ANSWER` | The call was answered. |
| `BUSY` | The phone was busy. |
| `NOANSWER` | It rang until the time was over. |
| `CHANUNAVAIL` | The phone is not connected, or it refused the call. |
| `CONGESTION` | The call could not be completed. |
| `CANCEL` | The caller hung up while it was ringing. |

What happens when somebody *rejects* a call depends on the phone. Some
answer "busy here", which gives `BUSY`. Others answer "declined", which gives
`CHANUNAVAIL`.

When a call is answered and then ends, Asterisk ends both legs and does not
go on to the next step. The steps after `Dial` only run when
nobody answered:

```ini
exten = 102,1,NoOp(Call from ${CALLERID(num)} to 102)
    same = n,Dial(PJSIP/102,20)
    same = n,NoOp(Dial ended with ${DIALSTATUS})
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(busy),Busy(10)
    same = n,Hangup()
```

`${NAME}` is replaced by the value of a variable. `GotoIf` jumps when a
condition is true:

    GotoIf(condition?label)

The condition is written as `$[ ... ]`. It compares two texts, both in
quotes so that an empty value does not break the line. `(busy)` after a
priority is a **label**, a name for this step. Without a jump, the call
simply continues with the next line.

With 102 busy, the console shows:

    -- Executing [102@office:2] Dial("PJSIP/101-00000000", "PJSIP/102,20") in new stack
    -- Called PJSIP/102
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [102@office:3] NoOp("PJSIP/101-00000000", "Dial ended with BUSY") in new stack
    -- Executing [102@office:4] GotoIf("PJSIP/101-00000000", "1?busy") in new stack
    -- Goto (office,102,7)
    -- Executing [102@office:7] Busy("PJSIP/101-00000000", "10") in new stack

`1?busy` means the condition was true. A false one shows `0?busy`.

## Split the dialplan into files

A dialplan grows. Instead of one long file, this book uses a short main
file, `exercises/09/extensions.conf`:

```ini
[general]
static=yes
writeprotect=no
clearglobalvars=no

[globals]

; Everything else is in its own file in /etc/asterisk/extensions.d/
#include "extensions.d/*.conf"
```

`#include` reads other files as if their text were in this place. The
path is relative to `/etc/asterisk`. `#` does not start a comment here.

- `[general]` and `[globals]` are special sections. `[globals]` holds
  variables for the whole dialplan. It is empty for now.
- `static=yes` and `writeprotect=no` are the usual settings.
  `clearglobalvars=no` keeps global variables during a reload.

Install the new files. The first one replaces your old dialplan:

    $ sudo install -o asterisk -g asterisk -m 640 exercises/09/extensions.conf /etc/asterisk/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/09/extensions.d/09-basics.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "dialplan reload"

::: warn
There must always be at least one file that matches
`extensions.d/*.conf`. If the directory is empty, Asterisk refuses to
read the whole dialplan and says that the include "does not exist".
:::

The same context can appear in several files. Asterisk puts the parts
together. The homework uses that: each starter file adds one extension to
`[office]`.

::: try-this
Dial 1001, the echo test, and speak. You hear yourself with a short delay.
That is the time your voice needs to go to the server and back. Press `#`
to leave. The echo test tells you whether sound works in *both*
directions, so it is the first thing to try when somebody complains about
sound.
:::

## Reading a dialplan of somebody else

Read it like a program: find the context of the phone, find the number,
and follow the steps with your finger. When a condition comes, decide
which value it has and jump. Then compare with the console. If they
differ, look at the last step where they agreed.

## More on this chapter

Two pages go deeper, with more examples and homework. Read them after the
homework below, or come back to them later:

- [09a Labels, jumps and loops](09a-labels-and-loops.html)
- [09b Reading a dialplan step by step](09b-reading-step-by-step.html)

## Homework

Copy each file to `/etc/asterisk/extensions.d/` under the name in its
first lines, and reload.

::: homework
### Problem 1 — Opening hours

3091 answers, waits a second, says "hours", then 8, then 17.
`exercises/09/homework/01-shop-hours.conf`.

### Problem 2 — Second chance

3092 rings phone 102 for ten seconds, then 101 for ten seconds. If nobody
answers, it plays `vm-nobodyavail`. If you call from 101, your own phone
rings in the second half. That is fine for a test.
`exercises/09/homework/02-second-chance.conf`.

### Problem 3 — Fix the dialplan

3093 should say "hello world" and the number 2026. It has three mistakes.
`exercises/09/homework/03-fix-the-dialplan.conf`.

### Challenge — Countdown

3094 counts from 5 down to 1 and then beeps, with a label and a jump
backwards. `exercises/09/homework/04-countdown.conf`.
:::

Stuck or finished? Open the
[homework solutions page](09-writing-a-dialplan-solutions.html).
