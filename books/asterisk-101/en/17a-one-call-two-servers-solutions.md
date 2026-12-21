# 17a. One call, two servers — Homework solutions

Try every problem on your own first. For the recordings, start with
`ladder.sh` and open the file only when you need a detail.

## Problem 1 — From the main office only

**Problem.** Explain two failed calls from one side of the trunk.

**How to think about it.** Look only at the lines with 192.168.1.22. Both
end with `404`. Is there a `100 Trying` before it? Then compare the
`Reason` header:

```bash
grep Reason exercises/17/homework/17a-01-call-a.txt
```

**Worked solution.**

| Call | Dialled | `100 Trying` | `Reason` | Meaning |
|---|---|---|---|---|
| A | 5601 | yes | `cause=3` | The extension exists, its phone is not registered |
| B | 5602 | no | `cause=1` | The branch has no extension 5602 |

In call A, somebody at the branch has to look at the phone. In call B, the
caller has the wrong number, or the dialplan of the branch is missing an
extension. The trunk is fine in both calls.

**Common mistakes.** Saying "the trunk is broken" because of `404`. A
broken trunk gives no answer, or `401`.

## Problem 2 — The other direction

**Problem.** Give the branch a message for each kind of failure.

**How to think about it.** The steps are the same. The endpoint is called
`main`, the prefix has four digits, and the context is the one in which
phone 201 starts.

**Worked solution.**

```ini
[office]
exten = _317555XX,1,NoOp(Trunk to the main office: ${DEVICE_STATE(PJSIP/main)})
    same = n,GotoIf($["${DEVICE_STATE(PJSIP/main)}" = "UNAVAILABLE"]?down)
    same = n,Dial(PJSIP/${EXTEN:4}@main,40)
    same = n,NoOp(${EXTEN:4}: ${DIALSTATUS} with cause ${HANGUPCAUSE})
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,GotoIf($["${HANGUPCAUSE}" = "1"]?nonumber)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(busy),Busy(10)
    same = n,Hangup()
    same = n(nonumber),Playback(cannot-complete-as-dialed)
    same = n,Hangup()
    same = n(down),Playback(all-circuits-busy-now)
    same = n,Hangup()
```

5599 is a good test for the missing number: `[from-branch]` includes only
`internal`, and 5599 is not there.

**Common mistakes.** Leaving `${EXTEN:3}` from the example. The branch then
asks for 55501, and every call ends with cause 1.

## Challenge — The first minute

**Problem.** Notice sooner that the other server is gone.

**How to think about it.** Two timers are involved: how often Asterisk
checks, and how long one call waits for an answer.

**Worked solution.**

1. A smaller `qualify_frequency`, for example 15. The state changes after
   15 seconds instead of 60. The disadvantage is more traffic and, on a
   bad line, a trunk that is marked as gone because of a few lost packets.
2. A `Dial` time of more than 32 seconds. After 32 seconds without any
   answer, SIP itself gives up, and the result is `CHANUNAVAIL` with
   cause 18. `Dial` with 30 seconds ends before that and says `NOANSWER`.
   With 40 you can tell the two cases apart. The disadvantage is that the
   caller waits longer.

**Common mistakes.** Setting the check to one second. A trunk is not
checked better by checking it all the time.

## Done?

You can follow a call through two servers. The next trunk goes to a
company whose log you cannot read:
[Chapter 18](18-registering-to-a-provider.html).
