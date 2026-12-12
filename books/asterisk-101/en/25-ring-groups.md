# 25. Ring groups

A customer calls, and anybody in the office can help. Which phone should
ring? A **ring group** is one number for several phones. You do not need
anything new for it. `Dial` can do it all.

## Three ways to ring

`exercises/25/extensions.d/ringgroups.conf`:

```ini
[services]
; 2001: one phone after the other, 15 seconds each.
exten = 2001,1,NoOp(Ring group: one by one)
    same = n,Dial(PJSIP/101,15)
    same = n,Dial(PJSIP/102,15)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()

; 2002: both phones at once, 20 seconds.
exten = 2002,1,NoOp(Ring group: all at once)
    same = n,Dial(PJSIP/101&PJSIP/102,20)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()

; 2003: the front desk first, then everyone.
exten = 2003,1,NoOp(Ring group: front desk, then everyone)
    same = n,Dial(PJSIP/101,10)
    same = n,Dial(PJSIP/101&PJSIP/102&PJSIP/103,20)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

| Number | Order | Good for |
|---|---|---|
| 2001 | one after the other | one person is responsible, the others help out |
| 2002 | all at once | the caller should wait as short as possible |
| 2003 | first one, then all | the front desk answers most calls, nobody is forgotten |

`&` between two endpoints rings both. The first to answer gets the call,
and the others stop ringing:

    -- Executing [2002@store:2] Dial("PJSIP/103-00000000", "PJSIP/101&PJSIP/102,20") in new stack
    -- Called PJSIP/101
    -- Called PJSIP/102
    -- PJSIP/101-00000001 answered PJSIP/103-00000000

Install it and try all three:

    $ sudo install -o asterisk -g asterisk -m 640 exercises/25/extensions.d/ringgroups.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "dialplan reload"

::: try-this
Call 2002 and reject the call on one of the two phones. Does the other one
keep ringing? Then reject it on both.
:::

## What the others see

When one phone answers, Asterisk tells the others that the call was
"answered elsewhere", so that they do not list it as missed. If the
*caller* gives up, all phones show a missed call. With ten callers a day,
that is ten entries on every phone. The option `c` sends "answered
elsewhere" in this case as well:

    Dial(PJSIP/101&PJSIP/102,20,c)

Whether the phone pays attention to it depends on the phone.

## Pick up a colleague's call

The phone of a colleague rings and nobody is there. With **call pickup**
you take the call from your own desk. Add to the endpoints that form a
group:

    call_group=1
    pickup_group=1

`call_group` is the group the phone belongs to, `pickup_group` the groups
whose calls it may take. While a phone of the group rings, dial `*8` on
another one. The number is set in `features.conf`.

`*8` works without an extension in the dialplan, as long as no pattern in
the context of the phone matches it.

## A ring group is not a queue

In a ring group, every caller rings at the phones at the same moment. If
everybody is busy, the next caller is lost. There is no waiting, no order,
and no music. If that happens often, you need a queue. That is the next
chapter.

| | Ring group | Queue |
|---|---|---|
| Who is called | fixed in the dialplan | people can join and leave |
| Everybody is busy | the call ends | the caller waits |
| Set up in | one line | its own file |
| Good for | a few calls | many calls |

## Homework

::: homework
### Problem 1 — Choose one

Which of the three ways fits best, and why?

1. A workshop with one mechanic and an answering office next door.
2. An emergency number in a hospital ward with four phones.
3. A shop where the owner wants to speak to every customer personally, if
   possible.

### Problem 2 — Overlapping

3252 rings phone 101 at once. Phone 102 joins after eight seconds, while
101 keeps ringing. `exercises/25/homework/01-overlap.conf`.

### Challenge — Not this one

A call from 101 to 2002 also rings 101, the phone that is calling. Change
2002 so that the caller's own phone is left out.
:::

Stuck or finished? Open the
[homework solutions page](25-ring-groups-solutions.html).
