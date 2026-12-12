# 25. Ring groups — Homework solutions

Try every problem on your own first. Testing ring groups needs three
phones: one that calls and two that ring.

## Problem 1 — Choose one

**Problem.** Choose a way to ring for three situations.

**How to think about it.** Ask two questions: is one person preferred? How
bad is it if the caller has to wait?

**Worked solution.**

1. First one, then the other (2001). The office only answers when the
   mechanic does not.
2. All at once (2002). Every second counts.
3. First one, then all (2003). The owner gets the first chance, and the
   customer is not kept waiting if the owner is away.

**Common mistakes.** Choosing 2001 for a long list. With five phones and 15
seconds each, the last one rings after a minute. Nobody waits that long.

## Problem 2 — Overlapping

**Problem.** Ring 101 at once and 102 after eight seconds.

**How to think about it.** `Dial` rings all its targets at the same time.
One of them may be a piece of dialplan instead of a phone. A **Local
channel**, `Local/extension@context`, does that. This piece waits for eight
seconds before it rings.

**Worked solution.**

```ini
[services]
exten = 3252,1,NoOp(Overlapping ring group)
    same = n,Dial(PJSIP/101&Local/102@delayed-ring,25)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()

[delayed-ring]
exten = _10X,1,Wait(8)
    same = n,Dial(PJSIP/${EXTEN})
    same = n,Hangup()
```

**Common mistakes.** Two `Dial` lines, one after the other. Then 101 stops
ringing when 102 starts.

## Challenge — Not this one

**Problem.** Leave the calling phone out of the group.

**How to think about it.** Put the list together in a variable, and add
each phone only if it is not the caller. `${CHANNEL(endpoint)}` is the
account of the caller.

**Worked solution.**

    exten = 2002,1,Set(LIST=)
        same = n,ExecIf($["${CHANNEL(endpoint)}" != "101"]?Set(LIST=${LIST}&PJSIP/101))
        same = n,ExecIf($["${CHANNEL(endpoint)}" != "102"]?Set(LIST=${LIST}&PJSIP/102))
        same = n,Dial(${LIST:1},20)
        same = n,Playback(vm-nobodyavail)
        same = n,Hangup()

`${LIST:1}` removes the first `&`.

**Common mistakes.** Comparing with `${CALLERID(num)}`. It works for calls
from inside. An outside caller has no `CHANNEL(endpoint)` of ours, but a
caller ID can be anything.

## Done?

When callers have to wait, use a queue:
[Chapter 26](26-queues.html).
