# 07a. Dial in detail

Almost every call in this book goes through one application: `Dial`. Chapter 7 used it with
a phone and a number of seconds. This page looks at what happens around it: several phones
one after the other, a limit for the length of a call, a message for the person who answers,
and what the typical mistakes look like.

The examples are in `exercises/07/practice/07a-dial.conf`. Copy the file, and add one line
to the end of `/etc/asterisk/extensions.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/07/practice/07a-dial.conf /etc/asterisk/
```

```ini
#include "07a-dial.conf"
```

`#include` reads another file at this place. Then reload:

```bash
sudo asterisk -rx "dialplan reload"
```

You need three accounts: 101 calls, 102 and 103 ring. One device is enough for 102 and 103
if you change its account.

## Three parts

    Dial(PJSIP/102,20,g)

| Part | Here | If it is missing |
|---|---|---|
| whom | `PJSIP/102`: driver, slash, endpoint | the call ends |
| how long to ring, in seconds | `20` | it rings until somebody gives up |
| options, each one letter | `g` | no options |

The parts are separated by commas. To leave out the time and still give an option, keep both
commas: `Dial(PJSIP/102,,g)`.

The time counts only the ringing. How long the two talk is a different setting, see below.

## When does the next line run?

This is the most important question about `Dial`:

| What happened | What follows |
|---|---|
| Nobody answered in time, busy, declined, phone off | **the next line** |
| They talked, and one of them hung up | the call is over |
| The caller gave up while it rang | the call is over |

So the lines after `Dial` are for the calls that did not work. 4071 uses that to try one
phone after the other:

```ini
exten = 4071,1,Dial(PJSIP/102,10)
    same = n,Dial(PJSIP/103,10)
    same = n,Dial(PJSIP/102&PJSIP/103,20)
    same = n,Hangup()
```

No test is needed. When line 2 runs, 102 has not answered. The `&` in line 3 rings both at
the same time, and the first one to answer gets the call:

    -- Executing [4071@office:1] Dial("PJSIP/101-00000001", "PJSIP/102,10") in new stack
    -- PJSIP/102-00000002 is ringing
    -- Nobody picked up in 10000 ms
    -- Executing [4071@office:2] Dial("PJSIP/101-00000001", "PJSIP/103,10") in new stack
    -- PJSIP/103-00000003 is ringing
    -- Nobody picked up in 10000 ms
    -- Executing [4071@office:3] Dial("PJSIP/101-00000001", "PJSIP/102&PJSIP/103,20") in new stack

If 102 declines, the store rings at once:

    -- Called PJSIP/102
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [4071@office:2] Dial("PJSIP/101-00000015", "PJSIP/103,10") in new stack

The three numbers after the colon count the phones that were busy, that had no line
(*congestion*), and that were not available. The number before it is the sum.

The caller waits up to 40 seconds here. That is long. Most people hang up after 20 to 30.

## A message for the person who answers

Option `A` plays a sound file to the one who picks up, before the two can hear each other:

```ini
exten = 4072,1,Dial(PJSIP/102,20,A(hello-world))
    same = n,Hangup()
```

    -- PJSIP/102-00000007 answered PJSIP/101-00000006
    -- <PJSIP/102-00000007> Playing 'hello-world.gsm' (language 'en')
    -- Channel PJSIP/102-00000007 joined 'simple_bridge' basic-bridge <3f60612c-...>

The channel before `Playing` tells you who hears it: 102, not the caller. That is useful when
one phone answers for two companies: "Call for the store" lets the person choose the right
greeting. Chapter 22 shows how to record it.

## A limit for the length of a call

Option `L` ends the call after a certain time. All values are **milliseconds**: the limit,
when the warning starts, and how often it is repeated.

```ini
exten = 4073,1,Set(LIMIT_WARNING_FILE=beep)
    same = n,Dial(PJSIP/102,20,L(30000:10000:5000))
    same = n,Hangup()
```

With the time in front of each line (`asterisk -rvvvT`), the console shows:

    [19:21:50]     -- Channel PJSIP/101-0000002e joined 'simple_bridge' basic-bridge <aae85dca-...>
    [19:22:10]     -- <PJSIP/101-0000002e> Playing 'beep.gsm' (language 'en')
    [19:22:15]     -- <PJSIP/101-0000002e> Playing 'beep.gsm' (language 'en')
    [19:22:20]     -- Channel PJSIP/102-0000002f left 'native_rtp' basic-bridge <aae85dca-...>

20 seconds of peace, a beep at 20 and at 25, and the end at 30. Only the caller hears the
beep. `L(3600000)` ends a call after an hour, without a warning. That is a useful safety net
for calls that cost money: a phone that was not
hung up properly does not talk all weekend.

## Go on after the call

Normally the dialplan ends with the call. With option `g`, it goes on when the **called**
person hangs up first:

```ini
exten = 4074,1,Dial(PJSIP/102,20,g)
    same = n,NoOp(${DIALSTATUS}: rang and talked ${DIALEDTIME} s, talked ${ANSWEREDTIME} s)
    same = n,Playback(vm-goodbye)
    same = n,Hangup()
```

    -- Executing [4074@office:2] NoOp("PJSIP/101-0000000a", "ANSWER: rang and talked 5 s, talked 4 s") in new stack
    -- Executing [4074@office:3] Playback("PJSIP/101-0000000a", "vm-goodbye") in new stack

`Dial` leaves its results in variables. Chapter 9 works with the first one, `DIALSTATUS`.
If the caller hangs up first, nothing more runs: there is nobody left to hear it.

::: warn
With `g`, the lines after `Dial` no longer mean "it did not work". In 4071, a `g` in line 1
would ring the store after every finished call with Office Two. Use `g` only where that is
what you want.
:::

## Do not answer first

1000 begins with `Answer()`, because the server itself speaks. A line with `Dial` must not.
We put an `Answer()` in front of it and looked at the phone of the caller while 102 was still
ringing:

| | Phone of the caller |
|---|---|
| `Dial` alone | `Ringing` |
| `Answer()`, then `Dial` | connected, the clock is running |

On a call from outside, that clock costs the caller money although nobody has answered.

## How mistakes look

4075 to 4079 each contain something wrong:

| Written | In the console | Result |
|---|---|---|
| `Dial(102,20)` | `Dial argument takes format (technology/resource)` | The call ends at once. |
| `Dial(SIP/102,20)` | `No channel type registered for 'SIP'` | next line |
| `Dial(PJSIP/105,20)` | `endpoint '105' was not found` | next line |
| `Dial(PJSIP/102,A(hello-world))` | `Invalid answer timeout specified` | It rings without a limit, and the message is not played. |
| `Dial(PJSIP/102, 20, g)` | `Unrecognized option: ' '` | It works. Leave out the spaces anyway. |

The second is the most frequent one. Examples on the internet often use `SIP/`, the name of
an old driver that no longer exists in this version.

::: note
`core show application Dial` in the console lists all options. There are more than forty. This
book uses a few more: `m` for music in place of the ringing tone (Chapter 23) and `c` for
groups (Chapter 25).
:::

::: try-this
Call 4071 and decline on 102. Call again and let it ring. Count the seconds until 103 rings
in both cases.
:::

## Homework

::: homework
### Problem 1 — What is wrong here?

Each line has a problem. What happens on a call?

    Dial(PJSIP/102,30,L(60))
    Dial(PJSIP/102,g)
    Dial(PJSIP/102&103,20)

### Problem 2 — First one, then the other

3075 rings Office Two for 10 seconds, then the store for 15. If the store answers, it first
hears a beep, and the call lasts two minutes at most. If nobody answers, the caller hears
`vm-nobodyavail`. `exercises/07/homework/07a-02-who-answers.conf`.

### Challenge — How long was it?

3076 rings Office Two. After the call, the caller hears how many seconds the two have talked.
In which cases does the caller hear nothing?
`exercises/07/homework/07a-03-how-long.conf`.
:::

Stuck or finished? Open the
[homework solutions page](07a-dial-in-detail-solutions.html).
