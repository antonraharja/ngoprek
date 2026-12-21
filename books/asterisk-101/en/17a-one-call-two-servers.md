# 17a. One call, two servers

When a call crosses a trunk, two servers know a part of the story each.
This page follows one good call through both of them, and then shows what
the main office can still see when something goes wrong at the branch.

The recordings are in `exercises/17/practice/17a-call-main.txt` and
`exercises/17/practice/17a-call-branch.txt`. They show the same call, from
101 to 5601, recorded on each server.

## Three calls that look like one

Use `ladder.sh` from [15a](15a-failed-calls.html) on the first file:

```bash
bash exercises/15/ladder.sh exercises/17/practice/17a-call-main.txt
```

Output:

    192.168.1.101   --> server  INVITE 5601                 13634 INVITE
    192.168.1.101   <-- server  401 Unauthorized            13634 INVITE
    192.168.1.101   --> server  ACK 5601                    13634 ACK
    192.168.1.101   --> server  INVITE 5601                 13635 INVITE
    192.168.1.101   <-- server  100 Trying                  13635 INVITE
    192.168.1.22    <-- server  INVITE 5601                 13509 INVITE
    192.168.1.22    --> server  100 Trying                  13509 INVITE
    192.168.1.22    --> server  180 Ringing                 13509 INVITE
    192.168.1.101   <-- server  180 Ringing                 13635 INVITE
    192.168.1.22    --> server  200 OK                      13509 INVITE

And the branch, which sees a different half:

```bash
bash exercises/15/ladder.sh exercises/17/practice/17a-call-branch.txt
```

Output:

    192.168.1.12    --> server  INVITE 5601                 13509 INVITE
    192.168.1.12    <-- server  100 Trying                  13509 INVITE
    192.168.1.201   <-- server  INVITE 201                  31772 INVITE
    192.168.1.201   --> server  100 Trying                  31772 INVITE
    192.168.1.201   --> server  180 Ringing                 31772 INVITE
    192.168.1.12    <-- server  180 Ringing                 13509 INVITE

There are three separate SIP calls, called **legs**:

| Leg | From | To | Password asked? | Caller in `From` |
|---|---|---|---|---|
| 1 | phone 101 | main server | yes, `401` | `101` |
| 2 | main server | branch server | no, `identify` | `5501` |
| 3 | branch server | phone 201 | no | `5501` |

Each leg has its own `Call-ID`. The phone never talks to the branch, and
the branch does not know that a phone 101 exists. It sees a call from 5501,
which came from 192.168.1.12.

Leg 2 is the only one that appears in both recordings. Its `Call-ID` and
its `CSeq` number, 13509, are the same on both sides. This is how you find
one call in two logs:

1. On the main server, find the `INVITE` to 192.168.1.22 and copy its
   `Call-ID`.
2. On the branch, search for it: `sudo grep -n "34c5b38c" /var/log/asterisk/full.log`.

The SIP messages are only in the log while `pjsip set logger on` is
active. Without it, compare the times. For this, both servers need the
right clock: run `timedatectl` on each and look for
`System clock synchronized: yes`.

## The number changes on the way

| Place | Number called | Written where |
|---|---|---|
| phone 101 | 5601 | what the person dialled |
| leg 2 | 5601 | `Dial(PJSIP/${EXTEN}@branch)` |
| branch, dialplan | 5601 | extension in `[from-main]` |
| leg 3 | 201 | `Dial(PJSIP/201)` |

Between the servers travels an **extension**, not an account. If you write
`Dial(PJSIP/201@branch)` on the main server, the branch looks for the
extension 201 in `[from-main]` and finds nothing.

## Seven ways to fail

We broke the connection in seven ways and called 5601 from 101 each time.
This is what the main server knew:

| What was wrong | Answer from the branch | `DIALSTATUS` | `HANGUPCAUSE` |
|---|---|---|---|
| The phone is busy | `486 Busy Here` | `BUSY` | 17 |
| The person declines | `403 Forbidden` | `CHANUNAVAIL` | 21 |
| Nobody answers | `180`, then nothing | `NOANSWER` | 0 |
| The phone is not registered | `404 Not Found` | `CHANUNAVAIL` | 3 |
| The extension does not exist | `404 Not Found` | `CHANUNAVAIL` | 1 |
| The branch server stopped a moment ago | nothing at all | `NOANSWER` | 0 |
| It stopped over a minute ago | no `INVITE` is sent | `CHANUNAVAIL` | 3 |

Two pairs look alike:

**Not registered or not existing.** The branch answers `404` in both
cases. The cause is different, because Asterisk adds a header that another
Asterisk understands:

    Reason: Q.850;cause=3

The ladder shows a second difference. If the extension exists, the branch
starts its dialplan and says `100 Trying` first. If it does not exist,
`404` is the first and only answer.

**Nobody answers or no server.** For the first minute, Asterisk does not
know that the branch is gone. It repeats the `INVITE` and gets no answer:

    192.168.1.22    <-- server  INVITE 5601                 3401 INVITE
    192.168.1.22    <-- server  INVITE 5601                 3401 INVITE
    192.168.1.22    <-- server  INVITE 5601                 3401 INVITE

The same `CSeq` every time, and no `100 Trying`. A server that is alive
answers with `100 Trying` at once. `DIALSTATUS` says `NOANSWER` in both
cases, as if the person at the branch were at lunch.

After about 60 seconds at most, the check from `qualify_frequency=60` notices it.
Then the call fails immediately:

    Contact branch/sip:192.168.1.22:5060 is now Unreachable.

::: note
The `Reason` header comes from Asterisk. Another phone system at the other
end may not send it. Then `404` gives you cause 1 in both cases.
:::

## Say what is wrong

`exercises/17/practice/17a-trunk-answers.conf` turns the table into
messages. Dial 417 and the extension, so 4175601 calls 5601:

```ini
[services]
exten = _41756XX,1,NoOp(Trunk to the branch: ${DEVICE_STATE(PJSIP/branch)})
    ; Ask first whether the other server answers at all.
    same = n,GotoIf($["${DEVICE_STATE(PJSIP/branch)}" = "UNAVAILABLE"]?down)
    same = n,Dial(PJSIP/${EXTEN:3}@branch,30)
    same = n,NoOp(${EXTEN:3}: ${DIALSTATUS} with cause ${HANGUPCAUSE})
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,GotoIf($["${HANGUPCAUSE}" = "1"]?nonumber)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

The labels `busy`, `nonumber` and `down` follow in the file.
`DEVICE_STATE` gives the state of an endpoint without calling it.
`UNAVAILABLE` means that the last check had no answer. With the branch
switched off:

    -- Executing [4175601@office:1] NoOp("PJSIP/101-00000011", "Trunk to the branch: UNAVAILABLE") in new stack
    -- <PJSIP/101-00000011> Playing 'all-circuits-busy-now.gsm' (language 'en')

And with a number that the branch does not have:

    -- Executing [4175602@office:4] NoOp("PJSIP/101-00000014", "5602: CHANUNAVAIL with cause 1") in new stack
    -- <PJSIP/101-00000014> Playing 'cannot-complete-as-dialed.gsm' (language 'en')

## `Avail` in one direction

Change `match=` at the branch to a wrong address and restart it. On the
main server everything looks healthy:

    Contact:  branch/sip:192.168.1.22:5060       718788686f Avail         1.098

But every call fails. The ladder shows `401 Unauthorized`, and only the log
of the **branch** has the reason: `No matching endpoint found`.

`Avail` says that the other server gave an answer to `OPTIONS`. A refusal
is an answer too. So `Avail` proves the way there, not the permission. Test
a trunk with a call in each direction.

## What a loop looks like

Chapter 17 warned about two servers that send unknown numbers to each
other. We built that mistake in the test network: the branch sent all of
56XX back, and `[from-branch]` included `to-branch`. Then 101 dialled
5699, **once**.

The main server ran `Dial` 51 times for this one call, within a few
seconds. Then the ports for sound, 10000 to 10200 from Chapter 16, were used
up:

    ERROR: res_rtp_asterisk.c: Oh dear... we couldn't allocate a port for RTP instance

The default configuration has 10000 ports, so there the loop would have gone
on much longer. When the ports are used up, nobody else can call. The same extension many times in
the log, each time from `PJSIP/branch-...`, is the sign of a loop.

SIP has a counter against loops, `Max-Forwards`. It does not help here,
because each server starts a new leg with a new 70. Only the contexts
protect you.

::: try-this
Call 5601 from 101 and find the `Call-ID` of leg 2 on both servers. Then
call from 201 to 5503 and draw the three legs of that call.
:::

## Homework

::: homework
### Problem 1 — From the main office only

`exercises/17/homework/17a-01-call-a.txt` and
`exercises/17/homework/17a-01-call-b.txt` are two failed calls to the
branch, recorded on the main server. What is wrong in each, and who has to
do something?

### Problem 2 — The other direction

Write the same messages for the branch: 3175 and an extension calls the
main office. `exercises/17/homework/17a-02-from-branch.conf`.

### Challenge — The first minute

During the first minute after a failure, people hear "nobody is available".
Find two ways to make this time shorter, and name a disadvantage of each.
:::

Stuck or finished? Open the
[homework solutions page](17a-one-call-two-servers-solutions.html).
