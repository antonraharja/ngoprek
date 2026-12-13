# 26b. Members, breaks and full queues — Homework solutions

Try every problem on your own first. `queue show helpdesk` shows the present,
`queue_log` the past.

## Problem 1 — Read the diary

**Problem.** Tell the story of 18 lines.

**How to think about it.** Sort by the second field, not by time. Each
`ENTERQUEUE` is one caller. `NONE` in this field means that the line belongs to
a member and not to a call.

**Worked solution.** Five callers:

1. `...966.396`: 102 (Office Two) rang for 15 seconds without an answer. The
   store was having coffee. The caller gave up after 20 seconds.
2. `...994.401`: the store was back, answered after 4 seconds and talked
   for 31.
3. `...034.404`: Office Two answered after 4 seconds and talked for 11.
4. `...036.406`: came two seconds later, as the second in the line, and gave
   up after 9 seconds. At the end, they were the first.
5. `...070.410`: at Office Two, `RINGNOANSWER` with 0 milliseconds: the
   phone refused at once, because it was busy. The store rang for 5.5 seconds,
   then the caller hung up.

Two of five talked to somebody.

**Common mistakes.** Counting the two lines `CONNECT` and `COMPLETEAGENT` as two
callers. And blaming Office Two for the first caller. 102 rang, but the
real problem was the break at the store: only one member was left.

## Problem 2 — The team leader

**Problem.** Three numbers about the queue, spoken and logged.

**How to think about it.** `core show function QUEUE_MEMBER` lists the options:
`count` for all members, `free` for those who could take a call now.

**Worked solution.**

```ini
[services]
exten = 3266,1,Answer()
    same = n,Wait(1)
    same = n,Set(LOGGED=${QUEUE_MEMBER(helpdesk,count)})
    same = n,Set(FREE=${QUEUE_MEMBER(helpdesk,free)})
    same = n,Set(WAITING=${QUEUE_WAITING_COUNT(helpdesk)})
    same = n,Log(NOTICE,helpdesk: ${LOGGED} logged in, ${FREE} free, ${WAITING} waiting)
    same = n,SayNumber(${LOGGED})
    same = n,Wait(1)
    same = n,SayNumber(${FREE})
    same = n,Wait(1)
    same = n,SayNumber(${WAITING})
    same = n,Hangup()
```

We called it from 103, with three callers in the queue and 102 ringing:

    NOTICE[4772][C-00000052] Ext. 3266: helpdesk: 2 logged in, 0 free, 3 waiting

**Common mistakes.** Wondering about `0 free`. If you dial 3266 from the phone
of a member, this member is in a call, with the server.

## Challenge — Lights out

**Problem.** Log out everybody.

**How to think about it.** A list with commas and a loop: the function `SHIFT`
returns the first element and removes it from the list. When the list is empty,
the loop ends.

**Worked solution.**

```ini
exten = 3267,1,Answer()
    same = n,Wait(1)
    same = n,Set(LIST=${QUEUE_MEMBER_LIST(helpdesk)})
    same = n(next),GotoIf($["${LIST}" = ""]?done)
    same = n,Set(MEMBER=${SHIFT(LIST)})
    same = n,RemoveQueueMember(helpdesk,${MEMBER})
    same = n,Log(NOTICE,${MEMBER} logged out of helpdesk by ${CALLERID(num)})
    same = n,Goto(next)
    same = n(done),Playback(agent-loggedoff)
    same = n,Hangup()
```

**Common mistakes.** Trying it with `support`. Its members are written in
`queues.conf`, and `RemoveQueueMember` refuses: `is not a dynamic member`. And
think about who may dial this number: `[services]` is open to every phone of
the office and the store.

## Done?

Your queue knows who is there. To lead callers to it, you need a menu:
[Chapter 27](27-voice-menu.html).
