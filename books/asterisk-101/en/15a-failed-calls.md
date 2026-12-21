# 15a. Failed calls, message by message

Chapter 15 read a call that worked. Calls that fail are shorter, and each kind has
its own shape. This page shows six of them, so that you recognise the next one at
first sight.

The recordings are in `exercises/15/practice/`. Phone 101 has the address
192.168.1.101, and phone 104, which is called, has 192.168.1.104.

## One line for each message

A SIP log of a short call has 200 lines. `exercises/15/ladder.sh` keeps the first
line of each message, the direction, and the `CSeq`:

```bash
bash exercises/15/ladder.sh exercises/15/practice/15a-not-found.txt
```

Output:

    192.168.1.101   --> server  INVITE *725505              17568 INVITE
    192.168.1.101   <-- server  401 Unauthorized            17568 INVITE
    192.168.1.101   --> server  ACK *725505                 17568 ACK
    192.168.1.101   --> server  INVITE *725505              17569 INVITE
    192.168.1.101   <-- server  404 Not Found               17569 INVITE
    192.168.1.101   --> server  ACK *725505                 17569 ACK

The number at the end tells you which question an answer belongs to. The first
four lines are in every call: the phone asks, is told to prove who it is, and
asks again. Below they are left out.

**Not found.** The `404` comes from the server, and only one phone appears. No
second leg was ever started. The number is missing in the context of the caller.

## Busy

    192.168.1.101   <-- server  100 Trying                  14893 INVITE
    192.168.1.104   <-- server  INVITE 104                  6382 INVITE
    192.168.1.104   --> server  486 Busy Here               6382 INVITE
    192.168.1.104   <-- server  ACK 104                     6382 ACK
    192.168.1.101   <-- server  486 Busy Here               14893 INVITE
    192.168.1.101   --> server  ACK 5504                    14893 ACK

Now there are two legs, with two addresses and two numbers. The phone says `486`
to the server, and the server says `486` to the caller. That looks as if the
server passed it on. It did not: the dialplan ran `Busy(10)`, and `Busy` sends
`486`. With another dialplan, the caller would get something else.

## Declined

    192.168.1.104   --> server  180 Ringing                 18456 INVITE
    192.168.1.101   <-- server  180 Ringing                 25918 INVITE
    192.168.1.104   --> server  603 Decline                 18456 INVITE
    192.168.1.104   <-- server  ACK 104                     18456 ACK
    192.168.1.101   <-- server  200 OK                      25918 INVITE
    192.168.1.101   --> server  ACK                         25918 ACK
    192.168.1.101   <-- server  BYE 101                     1173 BYE

The phone rang, and somebody pressed the red button. Look at what the caller gets:
`200 OK`. For the caller's phone this call was *answered*, and its display counts
the seconds. `Playback(vm-nobodyavail)` did that, because `Playback` answers a
call before it plays.

::: warn
A `200 OK` on the first leg does not mean that a person answered. Always look at
the second leg. If the caller pays for the call, a message such as "nobody is
available" costs money too.
:::

## The caller gives up

    192.168.1.104   --> server  180 Ringing                 32462 INVITE
    192.168.1.101   <-- server  180 Ringing                 31555 INVITE
    192.168.1.101   --> server  CANCEL 5504                 31555 CANCEL
    192.168.1.101   <-- server  200 OK                      31555 CANCEL
    192.168.1.101   <-- server  487 Request Terminated      31555 INVITE
    192.168.1.104   <-- server  CANCEL 104                  32462 CANCEL
    192.168.1.104   --> server  200 OK                      32462 CANCEL
    192.168.1.104   --> server  487 Request Terminated      32462 INVITE

`CANCEL` stops a call that was not answered yet. It gets *two* answers: `200 OK`
means "I understood the CANCEL", and `487` closes the `INVITE` itself. The numbers
at the end show which is which. Then the same happens on the second leg.

`BYE` ends an answered call, `CANCEL` ends one that is still ringing.

## No reply at all

    192.168.1.104   <-- server  INVITE 104                  21571 INVITE
    192.168.1.104   <-- server  INVITE 104                  21571 INVITE
    192.168.1.104   <-- server  INVITE 104                  21571 INVITE
    192.168.1.104   <-- server  INVITE 104                  21571 INVITE

The same number four times: this is one request, sent again and again. UDP does
not promise that a packet arrives, so SIP repeats it, with growing pauses, until
something comes back. Nothing does.

The phone lost its power or its network a short time ago. The server still has its
address, because the registration has not expired. The caller never got `180
Ringing` and heard silence. After 20 seconds `Dial` stopped.

In the log, this call looks almost like one that nobody picked up. Only the line
`is ringing` is missing.

## Sent somewhere else

In the last recording, 5502 calls 5504. Forwarding is switched on, not with `*72`
but in the menu of the phone itself:

    192.168.1.104   <-- server  INVITE 104                  10124 INVITE
    192.168.1.104   --> server  302 Moved Temporarily       10124 INVITE
    192.168.1.101   <-- server  181 Call Is Being Forwarded 20574 INVITE
    192.168.1.101   <-- server  INVITE 101                  30919 INVITE

The `302` has a `Contact` header with the new target, 5501. In the console:

    -- Now forwarding PJSIP/102-00000000 to 'Local/5501@warehouse' (thanks to PJSIP/104-00000001)

Asterisk looks for the new number in `warehouse`, the context of the phone that
forwards. So 104 can only forward to numbers it may dial itself. The warehouse
cannot send calls to an expensive number outside. But the database knows nothing
of this forwarding: `database show forward` is empty. When calls go to a strange
place and the database is empty, look at the phone.

## From the answer to `DIALSTATUS`

The dialplan does not see SIP. `Dial` translates the answer of the phone:

| The phone answers | `DIALSTATUS` | In the log |
|---|---|---|
| `486 Busy Here`, `600 Busy Everywhere` | `BUSY` | `1:1/0/0` |
| `480 Temporarily Unavailable` | `NOANSWER` | `1:0/0/0` |
| `403`, `404`, `408`, `488`, `500`, `603` | `CHANUNAVAIL` | `1:0/0/1` |
| `503 Service Unavailable` | `CONGESTION` | `1:0/1/0` |
| nothing, until the time is over | `NOANSWER` | `Nobody picked up` |

Six different answers become `CHANUNAVAIL`. The dialplan cannot tell them apart by
this value, and neither can you. That is the moment to switch on the SIP log.

The exact number is in another variable, `HANGUPCAUSE`: 17 for busy, 21 for
declined, 1 for `404`, 58 for `488`. Add a line after `Dial` to see it:

    same = n,NoOp(${DIALSTATUS} with cause ${HANGUPCAUSE})

## Your own calls

While the SIP log is on, the messages also go to `full.log` from Chapter 14, and
the script can read them there:

```bash
sudo asterisk -rx "pjsip set logger on"
```

Output:

    (make the call)

```bash
sudo asterisk -rx "pjsip set logger off"
sudo bash exercises/15/ladder.sh /var/log/asterisk/full.log | tail -n 20
```

::: try-this
Call your second phone and reject the call there. Which number does it send, 486
or 603? Then switch on "do not disturb" and call again. Phones differ here, and
now you know why the caller does not always hear the same thing.
:::

## Homework

::: homework
### Problem 1 — What did the phone say?

Make the ladder of `exercises/15/homework/15a-01-call.txt`. What does phone 104
answer? Did it ring? Which `DIALSTATUS` does the dialplan get, and what does the
caller hear with the dialplan of Chapter 13?

### Problem 2 — A refusal

`exercises/15/homework/15a-02-call.txt`. Why does this call fail? Which lines in
the file prove it? Who has to change something?

### Challenge — Say the reason

Write an extension 3155 that calls 102 and then says something different for
"declined" and for "not connected". `DIALSTATUS` is the same for both. Use
`HANGUPCAUSE`. `exercises/15/homework/15a-03-say-the-reason.conf`.
:::

Stuck or finished? Open the
[homework solutions page](15a-failed-calls-solutions.html).
