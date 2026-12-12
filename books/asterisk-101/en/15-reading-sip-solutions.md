# 15. Reading SIP — Homework solutions

Try every problem on your own first. Begin with the first line of each
message, write them below each other, and only then look at the headers.

## Problem 1 — A registration

**Problem.** Read a registration and find out why it fails.

**How to think about it.** The list of first lines is: `REGISTER`, `401`,
`REGISTER`, `401`. The second `REGISTER` has an `Authorization` header, so
the phone did send a proof.

**Worked solution.** Account 103, from `From` and from `username` in
`Authorization`. It fails. The second `401` says that the proof is wrong.
The account exists on the phone, so check the password.

**Common mistakes.** Calling the *first* `401` the error. It is part of
every registration.

## Problem 2 — A call without success

**Problem.** Read an `INVITE` that is refused.

**How to think about it.** `488 Not Acceptable Here` is about the body.
Look at the `m=audio` line and the `a=rtpmap` lines.

**Worked solution.** 102 calls 1000. The only codec offered is number 3,
GSM. (101 stands for the keys.) The endpoint allows `g722`, `ulaw` and
`alaw`, so there is nothing in common. Add a codec on the phone, or `gsm`
to `allow` on the server.

**Common mistakes.** Searching the dialplan. The call never got there: the
server refused it before the first step.

## Problem 3 — Another one

**Problem.** Find out who calls whom, and how it ends.

**How to think about it.** Look at the first line of the log: is the
message *received* or *transmitted*?

**Worked solution.** The server sends the `INVITE`, to phone 103. It is the
second leg of a call: somebody dialled 5503. The phone answers `486 Busy
Here`. What the caller hears is not in this file. It is decided by the
dialplan, which gets `DIALSTATUS=BUSY`.

**Common mistakes.** Taking the number in `From` for the phone that is
called. `From` is the caller. The target is in the first line and in
`To`.

## Challenge — Your own phone

**Problem.** Find the codecs your phone offers and the one that is used.

**How to think about it.** The offer is in the `INVITE` and has many
codecs. The answer is in the `200 OK`. The first codec that appears in the
answer is normally the one used.

**Worked solution.** Compare the two `m=audio` lines. To confirm it during
the call: `pjsip show channelstats` has a column with the codec.

**Common mistakes.** Looking at the first `INVITE` and the `401`. A `401`
has no SDP. Scroll to `200 OK`.

## Done?

You can follow the conversation between a phone and the server. One kind
of problem remains that SIP does not show directly: the call works, and
there is silence. Continue with [Chapter 16](16-no-audio.html).
