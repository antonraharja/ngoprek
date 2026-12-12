# 01. What is a phone system? — Homework solutions

Try every problem on your own first, then compare.

## Problem 1 — Account, extension or trunk?

**Problem.** Decide for five items whether each is an account, an
extension or a trunk.

**How to think about it.** Ask who uses the thing. A person dials an
extension. A device logs in with an account. Two phone systems are
connected with a trunk.

**Worked solution.** 1: extension. 2: account. 3: trunk. 4: extension. 5: trunk.

**Common mistakes.** Calling 5500 an account because phones ring. The
accounts are the three phones behind it. 5500 is only a number with a
rule.

## Problem 2 — Put the steps in order

**Problem.** Put eight steps of a call in order.

**How to think about it.** Asterisk must know *who* is calling before it
decides *what* they may do, and it must decide before it calls anybody.

**Worked solution.** C, E, G, A, B, F, H, D.

**Common mistakes.** Putting G before E. The rules depend on the caller,
so the caller is checked first.

## Problem 3 — SIP or RTP?

**Problem.** Decide for four complaints whether to look at SIP or at RTP
first.

**How to think about it.** If the problem is about logging in, dialling,
ringing or busy tones, it is signalling. If the call is connected and the
sound is wrong, it is RTP.

**Worked solution.** 1: SIP. 2: RTP. 3: RTP. 4: SIP.

**Common mistakes.** Choosing SIP for number 3 because the phone rang
normally. That is the proof that SIP works.

## Challenge — Count the legs

**Problem.** Count the channels that are open at one moment.

**How to think about it.** Count one channel for each endpoint connected
to Asterisk. The queue and the conference room are parts of Asterisk, not
endpoints.

**Worked solution.** Store and front desk: 2. The waiting customer: 1. The
conference room: 4, one for each person, including the outside caller. In
total 7.

A real server may show a few more. Some services, such as conference
rooms, open internal channels to play announcements.

## Done?

If you can explain the difference between an account and an extension,
and between SIP and RTP, you know enough to start. The next chapter is
about [the Linux command line](02-linux-command-line.html).
