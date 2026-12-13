# 16a. Three calls through a router

Chapter 16 explained what NAT does to the SDP. This page goes through three calls,
each first with the wrong settings and then with the right ones, so that you can
recognise the pictures on your own server.

The outputs are from a test network with the addresses of Chapter 16. The
phone dials 86, the echo test, and after five seconds we count the packets.

## Three things to look at

| Question | Command | Look at |
|---|---|---|
| Where does the server think the phone is? | `pjsip show contacts` | the address after `@` |
| What did the server promise? | SIP log, the `200 OK` | `Contact:` and `c=` |
| Where does the sound really go? | `rtp set debug on` | the address after `Sent` and `Got` |

Write the three answers side by side. In a healthy call, every address is one that
the other side can reach.

## Case 1: the phone is at home

The server is on the internet with its own public address, 203.0.113.50. Only the
phone is behind a router. The three lines of the template are switched off:

```ini
rtp_symmetric=no
force_rport=no
rewrite_contact=no
```

    Contact:  102/sip:102@10.0.0.5:5060        Unavail

    Sent RTP packet to      10.0.0.5:20028
    Got  RTP packet from    198.51.100.7:48527

    Sent 246, Got 246

Both counters grow. `pjsip show channelstats` looks perfect, with no lost packets.
And the phone hears nothing: not one of the 246 packets reached it. The server sent
them to 10.0.0.5, the address from the SDP.

::: warn
`Sent` means "handed to the network", not "arrived". Asterisk does not notice when
a packet is lost on its way out. Read the address, not the number.
:::

The line with `Contact` shows a second problem. The address is private, so the
check with `OPTIONS` gets no reply: `Unavail`. Calls *to* 102 fail with
`CHANUNAVAIL`. The phone can call, but nobody can call it.

With all three lines set to `yes`, as in the book:

    Contact:  102/sip:102@198.51.100.7:41759   Avail

    Sent RTP packet to      198.51.100.7:43697
    Got  RTP packet from    198.51.100.7:43697

`Sent` and `Got` show the same address and port. That is the sign that
`rtp_symmetric` works. The SDP of the phone still says 10.0.0.5. The server just no
longer believes it.

The two ports, 41759 and 43697, were chosen by the router at home: one for SIP and
one for the sound. The phone itself uses other ones.

## Case 2: the server is behind a router too

Now the server is in the office, at 192.168.1.12. The office router passes 5060 and
the RTP ports on to it. The phone lines are right, but the `external_` lines are
missing. The `200 OK` says:

    Contact: <sip:192.168.1.12:5060>
    c=IN IP4 192.168.1.12
    m=audio 10178 RTP/AVP 9 0 8 101

    Sent RTP packet to      10.0.0.5:20188
    Sent 1100, Got 0      (at the end of the call)

The phone at home sends its sound to 192.168.1.12, and its router has no way to get
it there. So nothing arrives at the server: `Got 0`.

But why does the server send to 10.0.0.5, although `rtp_symmetric=yes` is set? The
option means: send to where the sound *comes from*. No sound comes, so there is
nothing to learn, and Asterisk keeps the address from the SDP. One wrong address
makes **both** directions silent.

```flowchart
N a action 0 0 200 OK says|192.168.1.12
N b action 1 0 The phone sends its|sound to nowhere
N c action 2 0 The server gets|no packet: Got 0
N d action 3 0 rtp_symmetric learns|nothing: 10.0.0.5
E a b
E b c
E c d
```

Repair the server first. Changing the settings of the phone does not help here.

There is a second sign. The `ACK` goes to the address in `Contact`, also
192.168.1.12, and is lost as well. The server repeats its `200 OK` again and again
and gives up after 32 seconds:

    [11:31:40] Executing [86@office:1] Answer("PJSIP/102-00000000", "")
    [11:32:12] Spawn extension (office, 86, 3) exited non-zero on 'PJSIP/102-00000000'

A call that always ends after 32 seconds is a lost `ACK`. Remember the number.

With the `external_` lines from Chapter 16:

    Contact: <sip:203.0.113.10:5060>
    c=IN IP4 203.0.113.10

    Sent RTP packet to      198.51.100.7:43999
    Got  RTP packet from    198.51.100.7:43999
    Sent 246, Got 246

## Case 3: the forgotten network

The phones at home work. A week later the warehouse gets its own network,
192.168.2.0/24. It is in the same building, without NAT in between. Phone 104
registers, calls 86, and hears that it may not dial this number. That is right for
the warehouse. But its own sound does not arrive:

    Contact:  104/sip:104@192.168.2.104:5060   Avail

    Contact: <sip:203.0.113.10:5060>
    c=IN IP4 203.0.113.10

    Sent RTP packet to      192.168.2.104:20126
    Sent 225, Got 0

The server tells a phone *inside the building* to send its sound to the public
address. `local_net` only names 192.168.1.0/24, so for Asterisk the warehouse is
"outside". The packets go to the router from the wrong side, and most routers do
not turn them around. The phone hears the server, and the server does not hear the
phone. The `ACK` takes the same wrong way, so this call would end after 32 seconds
too.

One line is missing. `exercises/16/practice/16a-two-networks.conf`:

```ini
; Every network that reaches the server without NAT, one line for each.
local_net=192.168.1.0/24
local_net=192.168.2.0/24
```

After a restart of Asterisk:

    c=IN IP4 192.168.1.12
    Sent 249, Got 250

Do not forget the networks that you do not see: a second building, a VPN, the
network for the telephones. If a device reaches the server without NAT, its network
belongs in this list.

## The three pictures

| `Sent` to | `Got` | `c=` in our `200 OK` | Look at |
|---|---|---|---|
| private address of the phone | yes | right | `rtp_symmetric` |
| private address of the phone | no | private address of the server | `external_media_address` |
| right | no | public address, for a phone inside | `local_net` |
| private address of the phone | no | right | RTP ports in router and firewall |
| right, same as `Got` | yes | right | Not NAT. Test the phone itself. |

The fourth line looks like the second one. There is only one difference, the
address in our own `200 OK`. That is why you need the SIP log as well as the RTP
debug.

::: note
For case 1 we could look at what arrives at the phone, because the phone was a
computer. With a real phone you cannot. Its owner can tell you, though: "I hear
nothing" and "they do not hear me" are two different faults.
:::

::: try-this
Make a healthy call from a phone in your office and fill in the three answers from
the top of the page. Keep the note. When something breaks, you can compare instead
of guess.
:::

## Homework

::: homework
### Problem 1 — Three calls

`exercises/16/homework/16a-01-three-calls.txt` shows three calls without sound.
Which setting is wrong in each? Who hears something, and who does not?

### Problem 2 — Which networks?

The server is 192.168.1.12 behind a router. These phones register:

1. 192.168.1.0/24, the office.
2. 192.168.5.0/24, Wi-Fi in the same building, connected without NAT.
3. 10.8.0.0/24, colleagues on a VPN that ends in the office.
4. A phone at home, whose router gives out 192.168.1.0/24 as well.

Write the `local_net` lines. Is number 4 a problem?

### Challenge — 32 seconds

Find a call in your log that ended after about 32 seconds, or look for one with
`calls.sh` from [14a](14a-complaints-and-the-log.html). How can you prove that the
`ACK` was lost, and that the caller did not simply hang up?
:::

Stuck or finished? Open the
[homework solutions page](16a-three-nat-cases-solutions.html).
