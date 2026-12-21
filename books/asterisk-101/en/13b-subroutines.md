# 13b. Subroutines

The subroutine `ring-phone` in Chapter 13 does something and returns. On
this page, subroutines also **answer questions**, keep their own
variables, and solve a problem that Chapter 13 left open: two phones that
are forwarded to each other.

The examples are in `exercises/13/practice/13b-subroutines.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/13/practice/13b-subroutines.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Goto and Gosub

| | `Goto` | `Gosub` |
|---|---|---|
| Jumps to another place | yes | yes |
| Remembers where it came from | no | yes |
| Hands over arguments | no | yes, `ARG1`, `ARG2`, ... |
| Comes back | no | yes, at `Return()` |

Use `Goto` when the call moves on, for example from the menu to the
queue. Use `Gosub` when you need something done and want to continue.

## A subroutine that answers

```ini
; Returns yes during office hours, otherwise no.
[is-open]
exten = s,1,GotoIfTime(08:00-16:59,mon-fri,*,*?open)
    same = n,Return(no)
    same = n(open),Return(yes)
```

The text in `Return(...)` is stored in the variable `GOSUB_RETVAL`. 4133
uses it:

```ini
exten = 4133,1,Gosub(is-open,s,1)
    same = n,NoOp(is-open returned ${GOSUB_RETVAL})
    same = n,GotoIf($["${GOSUB_RETVAL}" = "yes"]?open)
    same = n,Playback(ss-noservice)
    same = n,Hangup()
    same = n(open),Playback(hello-world)
    same = n,Hangup()
```

In the evening:

    -- Executing [4133@office:1] Gosub("PJSIP/101-00000024", "is-open,s,1") in new stack
    -- Executing [s@is-open:1] GotoIfTime("PJSIP/101-00000024", "08:00-16:59,mon-fri,*,*?open") in new stack
    -- Executing [s@is-open:2] Return("PJSIP/101-00000024", "no") in new stack
    -- Executing [4133@office:2] NoOp("PJSIP/101-00000024", "is-open returned no") in new stack

Now the opening hours are written once. The office number, the voice menu
and the store can all ask `is-open`, and each decides for itself what to
do with a "no".

::: note
The next `Gosub` replaces `GOSUB_RETVAL`. If you need the answer later,
store it in your own variable right away: `Set(OPEN=${GOSUB_RETVAL})`.
:::

## Variables of its own

A subroutine runs in the same call, so it sees and changes the variables
of the caller. That goes wrong when both use the same name. 4134 sets
`COUNT` to 100 and calls a subroutine that also counts with `COUNT`:

```ini
exten = 4134,1,Answer()
    same = n,Set(COUNT=100)
    same = n,Gosub(countdown,s,1(3))
    same = n,NoOp(COUNT is still ${COUNT})
    same = n,Hangup()

[countdown]
exten = s,1,Set(LOCAL(COUNT)=${ARG1})
    same = n(again),SayNumber(${COUNT})
    same = n,Set(COUNT=$[${COUNT} - 1])
    same = n,GotoIf($[${COUNT} > 0]?again)
    same = n,Return()
```

`LOCAL(COUNT)` creates a new `COUNT` that exists only until `Return()`.
After that, the old value is back:

    -- Executing [s@countdown:1] Set("PJSIP/101-00000025", "LOCAL(COUNT)=3") in new stack
    ...
    -- Executing [s@countdown:3] Set("PJSIP/101-00000025", "COUNT=0") in new stack
    -- Executing [s@countdown:5] Return("PJSIP/101-00000025", "") in new stack
    -- Executing [4134@office:4] NoOp("PJSIP/101-00000025", "COUNT is still 100") in new stack

You write `LOCAL()` only where the variable is created. The arguments
`ARG1`, `ARG2` are local by themselves.

Make it a habit: each variable that a subroutine creates for itself gets a
`LOCAL()`. What it gives back goes through `Return()`.

::: try-this
Replace `LOCAL(COUNT)` by `COUNT`, reload, and call 4134 again. Which
number does step 4 show now?
:::

## Follow every forwarding

5502 is forwarded to 5503, and 5503 to 5504. With the dialplan of Chapter
13, a call to 5502 rings 5503, because it looks into the database only
once. If it looked again and again, two phones forwarded to each other
would make it run for ever. A subroutine with a counter solves both:

```ini
; Returns the extension at the end of a chain of forwardings. After five
; steps it is a circle: return the extension that was dialled.
[find-target]
exten = s,1,Set(LOCAL(NUM)=${ARG1})
    same = n,Set(LOCAL(STEPS)=0)
    same = n(again),Set(LOCAL(NEXT)=${DB(forward/${NUM})})
    same = n,GotoIf($["${NEXT}" = ""]?found)
    same = n,Set(STEPS=$[${STEPS} + 1])
    same = n,GotoIf($[${STEPS} > 5]?circle)
    same = n,Set(NUM=${NEXT})
    same = n,Goto(again)
    same = n(found),Return(${NUM})
    same = n(circle),Return(${ARG1})
```

It has two ends, and each has its own `Return`. 4135 and an extension
calls it:

```ini
exten = _4135550[1-4],1,Gosub(find-target,s,1(${EXTEN:4}))
    same = n,Set(TARGET=${GOSUB_RETVAL})
    same = n,NoOp(${EXTEN:4} ends at ${TARGET})
    same = n,Gosub(ring-phone,s,1(1${TARGET:2},20))
    same = n,Hangup()
```

Set up the chain and dial 41355502:

```bash
sudo asterisk -rx "database put forward 5502 5503"
sudo asterisk -rx "database put forward 5503 5504"
```

Output:

    -- Executing [s@find-target:9] Return("PJSIP/101-00000026", "5504") in new stack
    -- Executing [41355502@office:2] Set("PJSIP/101-00000026", "TARGET=5504") in new stack
    -- Executing [41355502@office:3] NoOp("PJSIP/101-00000026", "5502 ends at 5504") in new stack
    -- Executing [41355502@office:4] Gosub("PJSIP/101-00000026", "ring-phone,s,1(104,20)") in new stack

Close the circle with `database put forward 5504 5502` and dial again.
`find-target` goes round until `STEPS` is 6, and then returns 5502, the
number that was dialled. The phone of 5502 rings, as if nothing were
forwarded. Delete the test values afterwards:

```bash
sudo asterisk -rx "database deltree forward"
```

`4135` uses two subroutines one after the other. Each does one thing and
has a name that says what. Compare this with one long extension that does
everything.

## A missing Return

4136 calls a subroutine without `Return()`:

    -- Executing [4136@office:1] Gosub("PJSIP/101-0000002a", "no-return,s,1") in new stack
    -- Executing [s@no-return:1] Playback("PJSIP/101-0000002a", "beep") in new stack
    -- Auto fallthrough, channel 'PJSIP/101-0000002a' status is 'UNKNOWN'

The steps run out inside the subroutine, and the call ends there. The line
after the `Gosub` is never reached. The opposite, a `Return()` that is
reached with a `Goto`, gives `Return without Gosub: stack is unallocated`
and also ends the call.

| Mistake | What you see |
|---|---|
| No `Return()` | `Auto fallthrough` in the context of the subroutine |
| `Goto` instead of `Gosub` | `Return without Gosub` |
| `Gosub(double,s,1,5)` | `ARG1` is empty. Arguments belong in parentheses: `1(5)`. |

## Homework

::: homework
### Problem 1 — Goto or Gosub?

1. A caller presses 1 in a menu and should reach the support team.
2. Before each outside call, the number has to be written into a log.
3. After the opening hours, the call goes to a message that ends it.
4. Three extensions need to know whether today is a holiday.

### Problem 2 — Is it forwarded?

3137 and an extension says "call forwarding activated" or "de-activated".
Write the subroutine `is-forwarded`, which returns `yes` or `no`.
`exercises/13/homework/13b-01-is-forwarded.conf`.

### Challenge — Three mistakes

3138 should say 5, 10, 5. Find three mistakes.
`exercises/13/homework/13b-02-fix-the-subroutine.conf`.
:::

Stuck or finished? Open the
[homework solutions page](13b-subroutines-solutions.html).
