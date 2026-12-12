# 28. Voicemail — Homework solutions

Try every problem on your own first. `voicemail show users` tells you
whether a message has arrived and where.

## Problem 1 — Follow the path

**Problem.** Trace a call from 103 to 5504 that ends in voicemail.

**How to think about it.** Begin with the context of the phone that calls,
and write down the value of each variable when it changes.

**Worked solution.**

1. `[store]` includes `internal`. `_550[1-4]` matches 5504.
2. `TARGET` is 5504. There is no forwarding.
3. `Gosub(ring-phone,s,1(104,20))`: `1${TARGET:2}` is 104.
4. `Dial(PJSIP/104,20)` ends after 20 seconds with `NOANSWER`.
5. `BOX=55${ARG1:1}`: 104 without its first digit is 04, so 5504.
6. `DIALSTATUS` is not `BUSY`, so `VoiceMail(5504@office,u)`.

**Common mistakes.** Writing that the mailbox is `${EXTEN}`. Inside the
subroutine, `EXTEN` is `s`.

## Problem 2 — A mailbox for everybody

**Problem.** Mailbox 5500, one number to leave a message, and one to
listen.

**How to think about it.** `VoiceMail` records, `VoiceMailMain` plays. Both
need the mailbox with its voicemail context.

**Worked solution.**

```ini
; ---- add to [office] in voicemail.conf ----
; 5500 = CHANGE-ME,Office

; ---- copy to extensions.d/hw28-2.conf ----
[services]
exten = 3282,1,Answer()
    same = n,VoiceMail(5500@office,u)
    same = n,Hangup()

exten = 3283,1,Answer()
    same = n,Wait(1)
    same = n,VoiceMailMain(5500@office)
    same = n,Hangup()
```

**Common mistakes.** Adding the option `s` to `VoiceMailMain` in 3283. There,
`s` means *skip the PIN*. Everybody who can dial the number could listen.

## Challenge — Forwarded to a colleague

**Problem.** Use the mailbox of the number that was dialled, also when the
call was forwarded.

**How to think about it.** In the subroutine, the mailbox is calculated from
the phone that rings. After forwarding, that is the wrong one. The caller
asked for 5502. So pass the mailbox as an argument of its own.

**Worked solution.** In `[internal]`:

        same = n,Gosub(ring-phone,s,1(1${TARGET:2},20,${EXTEN}))

and in the subroutine, use `${ARG3}`:

        same = n,Set(BOX=${ARG3})

The call at 5500 needs a third argument as well, `5501`.

**Common mistakes.** Changing only `[internal]`. `[ring-phone]` is used by
5500 too, and with an empty `ARG3` it would look for a mailbox without a
number.

## Done?

No call is lost any more. If your phones have a camera, read
[Chapter 29](29-video-calls.html). Otherwise, go directly to the
[Part 6 project](project-05-support-desk.html).
