# 24. Conference rooms — Homework solutions

Try every problem on your own first. `confbridge show profile user guest`
lists all settings of a profile, including the ones you did not write.

## Problem 1 — Read the profiles

**Problem.** Predict three situations from the profiles.

**How to think about it.** Find the setting that is about the situation,
and read what it says about *this* kind of user.

**Worked solution.**

1. No. With `wait_marked=yes`, each guest waits alone, with music, until
   the host arrives.
2. The guests are disconnected, because of `end_marked=yes`. Asterisk does
   not know whether the host hung up or lost the connection.
3. None. A locked room accepts only administrators. The host has to press
   2 again to open it.

**Common mistakes.** Thinking that the host's PIN protects the host's
rights only. Anybody who knows it can start a meeting at any time.

## Problem 2 — A room that records

**Problem.** A room with at most five people that records itself.

**How to think about it.** Recording is a property of the room, so it
belongs into a bridge profile. The announcement comes before the
`ConfBridge` line.

**Worked solution.**

```ini
; ---- add to confbridge.conf ----
[recorded-room]
type=bridge
max_members=5
record_conference=yes
record_file=/var/spool/asterisk/monitor/training.wav
record_file_timestamp=yes

; ---- copy to extensions.d/hw24-2.conf ----
[services]
exten = 3242,1,Answer()
    same = n,Wait(1)
    same = n,Playback(conf-now-recording)
    same = n,ConfBridge(training,recorded-room,open-user,guest-menu)
    same = n,Hangup()
```

With `record_file_timestamp=yes`, each recording gets the time in its
name, and a new one does not overwrite the last.

**Common mistakes.** Choosing a directory in which Asterisk may not
write. The conference works, and there is no recording. The error is in
`messages.log`.

In many countries you must ask before you record. Telling people gives
them the chance to leave.

## Challenge — Invite somebody

**Problem.** Call phone 103 and put it into room 6105.

**How to think about it.** `Originate` needs to know whom to call and
what to do when they answer. For the second part, an application with its
arguments is enough.

**Worked solution.**

    [services]
    exten = 3243,1,Originate(PJSIP/103,app,ConfBridge,"6105,small-room,open-user,guest-menu",,20)
        same = n,Goto(6105,1)

The second line takes the host into the room as well.

**Common mistakes.** Writing the arguments of `ConfBridge` without quotes.
`Originate` then takes each comma as the beginning of its own next
argument.

## Done?

Many people in one call is solved. The next chapters are about the
opposite: one call that many people could answer. Continue with
[Chapter 25](25-ring-groups.html).
