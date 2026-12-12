# 26. Queues — Homework solutions

Try every problem on your own first. Keep `queue show` at hand. It tells
you whether the problem is the caller (not in the queue) or the member
(not available).

## Problem 1 — Which strategy?

**Problem.** Choose a strategy for three teams.

**How to think about it.** Does the order of the list matter? Should the
work be equal? Or is speed most important?

**Worked solution.**

1. `linear`, with the students first. A **penalty** does the same more
   precisely: `member=PJSIP/101,1` is only called when everybody with
   penalty 0 is busy.
2. `rrmemory` or `fewestcalls`.
3. `ringall`.

**Common mistakes.** `fewestcalls` for a team where somebody starts late.
The new person has zero calls, and gets every call until they have caught
up.

## Problem 2 — A queue for sales

**Problem.** A queue with people who log in, and a message when nobody is
there.

**How to think about it.** The template covers most of it. "Refuses
callers when nobody is logged in" is `joinempty=no`. If the last person
leaves while somebody waits, `leavewhenempty=yes` ends the waiting.

**Worked solution.**

```ini
; ---- add to queues.conf ----
[sales](queue-template)
strategy=ringall
joinempty=no
leavewhenempty=yes

; ---- copy to extensions.d/hw26-2.conf ----
[services]
exten = 3262,1,Answer()
    same = n,Queue(sales,,,,120)
    same = n,NoOp(Queue ended with ${QUEUESTATUS})
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()

exten = *82,1,Answer()
    same = n,AddQueueMember(sales,PJSIP/${CHANNEL(endpoint)})
    same = n,Playback(agent-loginok)
    same = n,Hangup()

exten = *83,1,Answer()
    same = n,RemoveQueueMember(sales,PJSIP/${CHANNEL(endpoint)})
    same = n,Playback(agent-loggedoff)
    same = n,Hangup()
```

**Common mistakes.** Leaving `joinempty=yes` from the template. The caller
waits for two minutes for nobody.

## Challenge — Important customers first

**Problem.** Put customers from a list at the front.

**How to think about it.** Before `Queue`, look up the caller in the
database. If there is an entry, set a higher priority. Higher numbers come
first.

**Worked solution.**

    exten = 2100,1,Answer()
        same = n,ExecIf($["${DB(vip/${CALLERID(num)})}" != ""]?Set(QUEUE_PRIO=10))
        same = n,Queue(support,,,,300)

Add a customer on the console:
`database put vip 084000000001 yes`.

**Common mistakes.** Setting the variable after `Queue`. At that moment the
waiting is over.

## Done?

Callers now wait in the right order. To get them into the right queue, let
them choose: [Chapter 27](27-voice-menu.html).
