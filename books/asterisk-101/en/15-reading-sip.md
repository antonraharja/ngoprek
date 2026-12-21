# 15. Reading SIP

The log says what Asterisk decided. SIP messages show what it was told
and what it answered. They are plain text, so you can read them. This
chapter shows three ways to see them and explains the parts that matter.

## Switch on the SIP log

Input:

```text
pjsip set logger on
```

Now every message appears in the console. On a busy server, choose one
phone. Switch the log off first, otherwise it still shows everybody:

Input:

```text
pjsip set logger off
pjsip set logger host 192.168.1.101
```

and switch it off when you are done:

Input:

```text
pjsip set logger off
```

## Requests and responses

SIP works like a website: one side sends a **request**, the other answers
with a **response**. The first word of a request is its purpose:

| Request | Meaning |
|---|---|
| `REGISTER` | "This is where you can reach me." |
| `INVITE` | "I want to start a call." |
| `ACK` | "I received your final answer." Only after an INVITE. |
| `BYE` | "I hang up." |
| `CANCEL` | "Stop ringing, I changed my mind." |
| `OPTIONS` | "Are you there?" |
| `NOTIFY` | "Something changed", for example a new voicemail. |

A response starts with a number. The first digit tells you the class:

| Response | Meaning |
|---|---|
| `100 Trying`, `180 Ringing`, `183 Session Progress` | 1xx: still working on it. |
| `200 OK` | 2xx: success. |
| `302 Moved Temporarily` | 3xx: try somewhere else. |
| `401 Unauthorized`, `403 Forbidden`, `404 Not Found` | 4xx: your request is not accepted. |
| `408 Request Timeout`, `480 Temporarily Unavailable`, `486 Busy Here`, `487 Request Terminated`, `488 Not Acceptable Here` | 4xx: timeout, not reachable, busy, cancelled, no common codec. |
| `503 Service Unavailable` | 5xx: the server has a problem. |
| `603 Decline` | 6xx: the person does not want this call. |

## A registration

The file `exercises/15/register.txt` contains one, taken with the
SIP log. It has four messages:

```flowchart
N a action 0 0 1. REGISTER|without password
N b action 1 0 2. 401 Unauthorized|here is a nonce
N c action 2 0 3. REGISTER|with proof
N d action 3 0 4. 200 OK
E a b
E b c
E c d
```

The second message is not an error. The server answers with a random
text, the **nonce**. The phone calculates a value from the nonce and the
password and sends that value. The password itself never travels through
the network.

This is the third message:

    REGISTER sip:192.168.1.12 SIP/2.0
    Via: SIP/2.0/UDP 192.168.1.101:5060;rport;branch=z9hG4bK...
    From: <sip:104@192.168.1.12>;tag=...
    To: <sip:104@192.168.1.12>
    Call-ID: 070c9c87-e01e-4438-a06b-9f8a99d94ae1
    CSeq: 9894 REGISTER
    Contact: <sip:ph104@192.168.1.101:5060>
    Expires: 120
    Authorization: Digest username="104", realm="asterisk", nonce="...", response="...", ...

| Header | Meaning |
|---|---|
| `Via` | The way back for the answer. |
| `From`, `To` | Who is it about? |
| `Call-ID` | The same in all messages that belong together. |
| `CSeq` | Counts the requests. An answer repeats the number of its request. |
| `Contact` | The address at which this phone can be reached. |
| `Expires` | For how many seconds. |

If the fourth message is another `401`, the proof was wrong: a wrong
password or username.

::: note
The phones in these files are simulated by a second Asterisk. That is why
they all have the same address and introduce themselves as "Asterisk PBX".
A real phone writes its own name into `User-Agent`.
:::

## A call

`exercises/15/call.txt` contains a call from 101 to 1000:

| Message | Direction | Meaning |
|---|---|---|
| `INVITE` | phone to server | I want to call 1000. |
| `401 Unauthorized` | server to phone | Prove who you are. |
| `ACK` | phone to server | Understood. |
| `INVITE` with `Authorization` | phone to server | Here is the proof. |
| `100 Trying` | server to phone | Working on it. |
| `200 OK` | server to phone | Answered. |
| `ACK` | phone to server | Understood. |
| `BYE` | server to phone | The message is over, I hang up. |
| `200 OK` | phone to server | Fine. |

## The sound is in the body: SDP

The `INVITE` and the `200 OK` have a second part after an empty line. It is
called **SDP** and describes where the sound should go:

    v=0
    o=- 2044360072 2044360072 IN IP4 192.168.1.101
    s=Asterisk
    c=IN IP4 192.168.1.101
    t=0 0
    m=audio 17944 RTP/AVP 0 9 101
    a=rtpmap:0 PCMU/8000
    a=rtpmap:9 G722/8000
    a=rtpmap:101 telephone-event/8000
    a=sendrecv

Three lines are enough for most problems:

- `c=` is the address: "send the sound to 192.168.1.101".
- `m=audio` is the port, 17944, and the codecs by number, in order of
  preference: 0 and 9. 101 is for the keys that are pressed.
- `a=rtpmap` explains the numbers: 0 is PCMU (called `ulaw` in Asterisk),
  9 is G722.

The caller makes an offer, the other side answers with its own address,
its port, and the codecs it accepts out of the offer. If there is no codec
in common, the answer is `488 Not Acceptable Here`.

## sngrep

Reading long texts in the console is tiring. `sngrep` shows SIP as a list
of calls with arrows:

```bash
sudo apt install sngrep
sudo sngrep
```

Each line is one conversation. Choose an `INVITE` with the arrow keys and
press Enter. You see the messages as arrows between the two addresses, and
the text of the selected message on the right. `Esc` goes back,
and quits when you are in the list. `F1` shows the keys.

`sngrep` reads directly from the network card. So it also shows messages
that Asterisk never saw or ignored.

## Save it for later

`tcpdump` writes the network traffic to a file:

```bash
sudo apt install tcpdump
sudo tcpdump -i any -w call.pcap udp port 5060
```

Make the call, then press Ctrl+C to stop `tcpdump`. Open the file:

```bash
sudo sngrep -I call.pcap
```

The program Wireshark on your own computer opens the same file. This is
also the format a provider asks for when you report a problem.

::: try-this
Start `sngrep`, then call 102 from 101. You see *two* conversations. Find
the header that shows they are different calls, although they belong to
the same one for you. Think of the two legs from Chapter 1.
:::

## Where is the problem?

| What you see | Meaning |
|---|---|
| No message at all | The phone does not reach the server: address, network, firewall. |
| `REGISTER`, `401`, `REGISTER`, `401` | Wrong username or password. |
| `INVITE` answered with `404` | The number is not in the context of the phone. |
| `INVITE` answered with `488` | No common codec, or encryption on one side only. |
| `200 OK` is sent again and again, then the call ends | The `ACK` does not arrive: wrong address in `Contact`, usually NAT. |
| Everything is right and there is no sound | Chapter 16. |

## More on this chapter

Two pages go deeper, with more examples and homework:

- [15a Failed calls, message by message](15a-failed-calls.html)
- [15b Agreeing on a codec](15b-agreeing-on-a-codec.html)

## Homework

Each file is part of a SIP log. Answer on paper.

::: homework
### Problem 1 — A registration

Read `exercises/15/homework/01-registration.txt`. Which account tries to
register? Does it succeed? What is the reason?

### Problem 2 — A call without success

Read `exercises/15/homework/02-call.txt`. Who calls which number? Which
codec does the phone offer? Why does the server refuse?

### Problem 3 — Another one

Read `exercises/15/homework/03-call.txt`. Who sends the `INVITE` this
time? What does the caller hear in the end?

### Challenge — Your own phone

Record a call of your own phone with `tcpdump`. Which codecs does it
offer, and in which order? Which one is used? Compare the first `INVITE`
with the `200 OK`.
:::

Stuck or finished? Open the
[homework solutions page](15-reading-sip-solutions.html).
