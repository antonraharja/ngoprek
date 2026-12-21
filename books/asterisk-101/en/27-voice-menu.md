# 27. A voice menu

"Press 1 for support." A voice menu, also called **IVR** (interactive
voice response), lets callers choose where they want to go. For Asterisk,
a key that is pressed is simply a very short extension.

## How it works

`Background` plays a sound like `Playback`, with one difference: it listens
for keys at the same time. When the caller presses 1, Asterisk looks for
the extension `1` in the current context and continues there.

So a menu is a context with the extensions 1, 2, 0, and three special
ones:

| Extension | When |
|---|---|
| `s` | The start. |
| `i` | *invalid*: the caller pressed something that does not exist. |
| `t` | *timeout*: the caller pressed nothing. |

`exercises/27/extensions.d/ivr.conf`:

```ini
[ivr-main]
exten = s,1,Answer()
    same = n,Wait(1)
    same = n,Set(TRIES=0)
    same = n(menu),Set(TRIES=$[${TRIES} + 1])
    same = n,GotoIf($[${TRIES} > 3]?bye)
    same = n,Background(recordings/prompt-01)
    same = n,WaitExten(5)
    same = n(bye),Playback(vm-goodbye)
    same = n,Hangup()

exten = 1,1,Goto(services,2100,1)

; Ask for a room number and join that open room.
exten = 2,1,Read(ROOM,conf-getconfno,2,,2,10)
    same = n,GotoIf($[${LEN(${ROOM})} != 2]?s,menu)
    same = n,Goto(services,61${ROOM},1)

exten = 0,1,Goto(internal,5501,1)

; A caller who knows the extension can dial it straight away.
include = internal

; i: the caller pressed something else. t: the caller pressed nothing.
exten = i,1,Playback(invalid)
    same = n,Goto(s,menu)
exten = t,1,Goto(s,menu)
```

Step by step:

1. `TRIES` counts how often the menu was played. After three times, the
   call ends. Without a limit, a call from a machine would occupy the line
   for ever.
2. `Background` plays prompt 01, and `WaitExten(5)` gives the caller five
   more seconds after the end.
3. `1` goes to the support queue.
4. `2` asks for a room with `Read`, which waits for two digits and puts
   them into `ROOM`. Then the call joins the room 61XX.
5. `0` goes to the front desk.
6. `include = internal`: somebody who knows the extension of a colleague
   can dial it directly.

Because of number 6, Asterisk waits a moment after some keys. If a caller
presses 5, it could be the beginning of 5501. After 1 nothing else is
possible, so it continues immediately.

```flowchart
N a oval 0 1 Call arrives
N b action 1 1 Play the menu
N c decision 2 1 Key?
N d action 3 0 1: support queue
N e action 3 1 2: conference room
N f action 3 2 0: front desk
E a b
E b c
E c d
E c e
E c f
```

A wrong key, or none, plays the menu again, three times at most.

::: warn
Only include contexts in a menu that a stranger may use. `internal` is
fine. `services` would let every caller log in to the queue with `*80`.
The outside contexts must never appear here: the caller could press 9 and
make calls at your expense.
:::

`Goto(services,2100,1)` is safe. It jumps to exactly one extension and does
not make the others available. But the *conference* line needs a thought:
anybody who calls can enter an open room. If you do not want that, send
them to 6000, which asks for a PIN.

## Install and connect

You recorded prompt 01 in Chapter 22. If not, dial 7501 now.

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/27/extensions.d/ivr.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

Dial 70 to try it from inside. When it works, let outside calls arrive
there. Change one line in `/etc/asterisk/extensions.d/incoming.conf`:

    exten = 02100001000,1,NoOp(Outside call from ${CALLERID(num)} to ${EXTEN})
        same = n,Goto(ivr-main,s,1)

::: try-this
Dial 70 and press 7. Then dial 70 and press nothing at all. Follow in the
console how `TRIES` changes, and what happens after the third time.
:::

## A menu people like

- At most four choices. Nobody remembers the first one after the sixth.
- The most frequent choice first.
- 0 always reaches a person.
- Two levels at most.
- No "please listen carefully, as our options have changed".
- Call your own number once a month and listen.

## When it does not work

| What you see | What to check |
|---|---|
| Keys do nothing, the console shows no `DTMF` | The phone sends the keys as sound. Set it to *RFC 2833* or *RFC 4733*. |
| Every key counts as wrong | The extensions are in another context than `Background`. |
| The menu starts in the middle of the sentence | `Wait(1)` after `Answer()` is missing. |
| The call ends directly after the prompt | `WaitExten` is missing. |

## More on this chapter

One page goes deeper, with more examples and homework:

- [27a Two levels, opening hours and wrong keys](27a-menus-and-opening-hours.html)

## Homework

::: homework
### Problem 1 — Draw your own

Draw the menu for your office plan as a flowchart, with every key, the
wrong key and no key. How many seconds does a caller need to reach a
person?

### Problem 2 — Two levels

3272 opens a menu: 1 says the opening hours, 2 opens a second menu with
two offices, and `*` goes back.
`exercises/27/homework/01-two-menus.conf`.

### Challenge — Closed

Outside office hours, the caller should hear "we are closed" and then only
be able to leave a message (Chapter 28) or reach the emergency contact, phone
101. Where in the menu do you check the time, and why not at 5500?
:::

Stuck or finished? Open the
[homework solutions page](27-voice-menu-solutions.html).
