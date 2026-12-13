# 15a. Failed calls — Homework solutions

Try every problem on your own first. Begin with the ladder. Open the file itself
only when you know which message you want to read.

## Problem 1 — What did the phone say?

**Problem.** Read a call that ended without a conversation.

**How to think about it.** Leave out the first four lines. Look at the second leg,
the one with 192.168.1.104.

**Worked solution.**

    192.168.1.104   <-- server  INVITE 104                  11394 INVITE
    192.168.1.104   --> server  480 Temporarily Unavailable 11394 INVITE
    192.168.1.104   <-- server  ACK 104                     11394 ACK
    192.168.1.101   <-- server  200 OK                      27011 INVITE

The answer is `480`, and it came without `180 Ringing`, so the phone did not ring.
Many phones answer like this while "do not disturb" is on. `DIALSTATUS` is
`NOANSWER`. The caller hears `vm-nobodyavail`: that is the `200 OK` on the first
leg.

**Common mistakes.** Telling the caller that nobody was at the desk. `NOANSWER`
does not mean that the phone rang.

## Problem 2 — A refusal

**Problem.** Find the reason for the failure, and the proof.

**How to think about it.** The phone answers `488 Not Acceptable Here`. That is
about the sound, so look at the SDP in the `INVITE` before it.

**Worked solution.** The server offers phone 104 these codecs:

    m=audio ... RTP/AVP 9 0 8 101

That is G722, ulaw and alaw. The phone accepts none of them. Either allow one of
the three in the settings of the phone, or add a codec that the phone knows to
`allow` on the server.

**Common mistakes.** Reading the SDP of the first leg. That is the offer of phone
101, and the server accepted it.

## Challenge — Say the reason

**Problem.** Tell "declined" from "not connected".

**How to think about it.** Print `HANGUPCAUSE` first and make both calls. Declined
gives 21. A phone that is not registered gives 3, as in the log of page 14a.

**Worked solution.**

```ini
[services]
exten = 3155,1,NoOp(Call 102 and say the reason)
    same = n,Dial(PJSIP/102,15)
    same = n,NoOp(${DIALSTATUS} with cause ${HANGUPCAUSE})
    same = n,GotoIf($["${HANGUPCAUSE}" = "21"]?declined)
    same = n,GotoIf($["${DIALSTATUS}" = "CHANUNAVAIL"]?offline)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(declined),Playback(im-sorry)
    same = n,Hangup()
    same = n(offline),Playback(extension&vm-isunavail)
    same = n,Hangup()
```

The special case comes first, as always. If your phone sends `486` when you
decline, you hear `vm-nobodyavail`. The server cannot know more than the phone
says.

**Common mistakes.** Testing `HANGUPCAUSE` after another application.
Print it or use it directly after `Dial`.

## Done?

`488` was about codecs. The next page shows how both sides agree on one:
[15b](15b-agreeing-on-a-codec.html).
