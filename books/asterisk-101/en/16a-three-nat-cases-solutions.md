# 16a. Three calls through a router — Homework solutions

Try every problem on your own first. Make a small table for each call: contact,
`c=`, `Sent` to, `Got` from.

## Problem 1 — Three calls

**Problem.** Find the wrong setting in three calls.

**How to think about it.** Look at `c=` first. If it is wrong, stop there, because
it can cause everything else. Then look at `Sent`, and at `Got` last.

**Worked solution.**

| Call | `c=` | `Sent` to | `Got` | Cause |
|---|---|---|---|---|
| A | public, for a phone in 192.168.2.x | right | 0 | `local_net` is missing |
| B | right | 10.0.0.5 | 246 | `rtp_symmetric=no`, and the contact shows `rewrite_contact=no` |
| C | right | 10.0.0.5 | 0 | the RTP ports do not reach the server |

In call A, the phone hears the server, but not the other way round. In call B, the
server hears the phone, but not the other way round. In call C, nobody hears
anything.

Look at the port in call C: 10198. When this was recorded, the router passed on
only 10000 to 10100. Calls that get a lower port work. That is the "some calls have
no sound" from Chapter 16.

**Common mistakes.** Blaming `rtp_symmetric` in call C, because `Sent` shows a
private address. The contact shows the public one, so the phone settings are right.
Asterisk had no packet from which it could learn.

## Problem 2 — Which networks?

**Problem.** Decide which networks are local.

**How to think about it.** The question is not "is the address private?" but "does
the phone reach 192.168.1.12 directly?"

**Worked solution.**

    local_net=192.168.1.0/24
    local_net=192.168.5.0/24
    local_net=10.8.0.0/24

Number 4 is no problem for `local_net`. Its packets arrive with the public address
of the router at home, and Asterisk compares that one. The 192.168.1.x appears only
inside the messages, and `rtp_symmetric` and `rewrite_contact` take care of them.

It becomes a problem when this colleague uses the VPN: then the same addresses exist
on both sides, and the computer does not know which one is meant. Choose an unusual
network for the office if you still can.

**Common mistakes.** Writing 192.168.0.0/16 and 10.0.0.0/8 to be safe. It works
until a provider or a partner with such an address is connected through NAT.

## Challenge — 32 seconds

**Problem.** Prove that the `ACK` was lost.

**How to think about it.** Somebody who hangs up sends a `BYE` to the server. When
the `ACK` is missing, the server sends the `BYE`.

**Worked solution.** Switch on the SIP log, make the call again, and use the ladder:

```bash
sudo bash exercises/15/ladder.sh /var/log/asterisk/full.log | tail -n 20
```

With a lost `ACK` you see `200 OK` many times with the same number, no `ACK` after
it, and at the end `BYE` with an arrow *away* from the server. Then look at
`Contact` in the `200 OK`: this is where the phone sent the `ACK`.

**Common mistakes.** Looking only at the duration. People also hang up after 32
seconds, but not every time.

## Done?

You know the tools, and you have seen the faults. Now find six of them in the
[Part 4 project](project-03-broken-office.html).
