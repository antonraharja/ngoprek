# 16. No sound

The phone rings, somebody answers, and nobody hears anything. Or only one
side hears the other. The cause is almost always the same: the sound is
sent to an address where nobody can receive it.

## What the SDP promises

In Chapter 15, each side wrote into its SDP where it wants to receive the
sound. Inside one network that works, because every device can reach every
other one. It stops working when there is a router in between that does
**NAT** (network address translation).

A home has many devices and one public address. Inside, the devices have
private addresses such as 10.0.0.5. When a packet leaves, the router
replaces the private address with its public one and remembers who sent
it, so that the answer finds its way back.

The router changes the *outside* of the packet. It does not change the
text inside. `exercises/16/sdp-outside-phone.txt` is from a phone at home:

    Via: SIP/2.0/UDP 10.0.0.5:5060;branch=z9hG4bK-1f2a;rport
    Contact: <sip:102@10.0.0.5:5060>
    Content-Type: application/sdp

    v=0
    o=- 3921 3921 IN IP4 10.0.0.5
    s=call
    c=IN IP4 10.0.0.5
    t=0 0
    m=audio 7078 RTP/AVP 9 0 8 101
    a=rtpmap:9 G722/8000
    a=rtpmap:0 PCMU/8000
    a=rtpmap:8 PCMA/8000
    a=rtpmap:101 telephone-event/8000
    a=sendrecv

The packet came from 198.51.100.7. The SDP says: send the sound to
10.0.0.5. That address is private. From the office it leads nowhere.

```flowchart
N a oval 0 0 Phone at home|10.0.0.5
N b action 0 1 Router at home|198.51.100.7
N c action 0 2 Office router|203.0.113.10
N d oval 0 3 Asterisk|192.168.1.12
E a b route=down
E b c route=down
E c d route=down
```

Both sides can have this problem. Solve them one at a time.

## The phone is behind NAT

Three lines in the template `[phone]` solve it. You have had them since
Chapter 11:

- `rtp_symmetric=yes`: send the sound to the address from which the sound
  of the phone *arrives*, not to the one in the SDP.
- `force_rport=yes`: send SIP answers back to where the request came from.
- `rewrite_contact=yes`: when the phone registers, store the real address
  instead of the one in `Contact`.

In short: believe the packet, not the text in it. Inside the office these
lines do no harm.

And `direct_media=no` keeps Asterisk in the middle. Two phones in two
different homes cannot send sound to each other directly.

## The server is behind NAT

If your server has a private address, and phones or a provider are
outside, then *your* SDP says 192.168.1.12, which is useless for them.
Asterisk must write the public address of your router instead, but only
for those who are outside. `exercises/16/pjsip.conf`:

```ini
[transport-udp]
type=transport
protocol=udp
bind=0.0.0.0:5060

; Addresses in this network are inside the office: talk to them directly.
local_net=192.168.1.0/24

; For everyone else, write this address into SIP messages and SDP.
external_signaling_address=203.0.113.10
external_media_address=203.0.113.10
```

- `local_net`: addresses that are inside. Use one line for each network.
- `external_signaling_address` and `external_media_address`: what to write
  into messages for everyone else.

Changes to a transport need a restart of Asterisk. A reload is not enough.

The router must also pass incoming packets on to the server. On its
settings page this is called **port forwarding**:

| Port | Protocol | To |
|---|---|---|
| 5060 | UDP | 192.168.1.12 |
| 10000 to 10200 | UDP | 192.168.1.12 |

::: warn
Do not forward these ports before you have read Part 7. Within hours of
opening port 5060 to the internet, programs will try passwords on your
server.
:::

## The ports for sound

Each call leg uses two UDP ports, an even one for RTP and the next for
statistics (RTCP). `exercises/16/rtp.conf` sets the range:

```ini
[general]
rtpstart=10000
rtpend=10200
```

201 ports are enough for about 100 legs, or 50 calls. The range in
`rtp.conf`, in the firewall and in the router must be the same. If they
differ, *some* calls have no sound, depending on the port they get. That
is hard to find, so write the range down in your office plan.

Install it:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/16/rtp.conf /etc/asterisk/
sudo systemctl restart asterisk
```

## Look at the sound

Input:

```text
rtp set debug on
```

prints one line for each packet, about 100 per second and call:

    Sent RTP packet to      192.168.1.101:17944 (type 09, seq 017291, ts 000160, len 000160)
    Got  RTP packet from    192.168.1.101:17944 (type 09, seq 021190, ts 000320, len 000160)

Switch it off with `rtp set debug off`. Then ask two questions:

1. Are there lines with `Got`? If not, the sound of the phone does not
   reach us.
2. Is the address after `Sent` one that the phone can receive? If not, we
   send it to the wrong place.

For a summary during a call, use `pjsip show channelstats`. It shows the
number of packets in each direction, how many were lost, and the codec.

## Finding the cause

```flowchart
N a oval 0 0 No sound
N b decision 1 0 Echo test 86|works?
N c decision 2 0 "Got RTP"|appears?
N d action 2 1 Firewall, router or|microphone of the phone
N e action 3 0 Address after "Sent"|is wrong: NAT settings
N f action 1 1 Problem is with the|other phone: test it
E a b
E b f label=yes
E b c label=no
E c d label=no
E c e label=yes
```

| What people say | Most likely cause |
|---|---|
| Neither side hears anything | Both directions blocked: RTP ports in the firewall or router. |
| The office hears the phone at home, but not the other way round | Asterisk sends to a private address: `rtp_symmetric`. |
| The phone at home hears the office, but not the other way round | The phone sends to our private address: `external_media_address`. |
| The sound stops after about 30 seconds and the call ends | The `ACK` does not arrive. Check `external_signaling_address`. |
| The sound has gaps or sounds like a robot | Packets are lost. Wi-Fi or a full internet connection. Look at `pjsip show channelstats`. |

## Switch off "SIP ALG"

Many home routers try to help by changing SIP messages while they pass.
The function is called **SIP ALG**. It often makes things worse: calls
without sound, or phones that can call but not be called. If the NAT
settings are right and it still does not work, look for this option in the
router and turn it off.

::: try-this
Call 86 and run `pjsip show channelstats` twice, a few seconds apart. By
how much do the numbers of sent and received packets grow? With 20
milliseconds of sound in each packet, how many should it be per second?
:::

## More on this chapter

One page goes deeper, with more examples and homework:

- [16a Three calls through a router](16a-three-nat-cases.html)

## Homework

This chapter has no solutions page. The answers can be checked on your own
server.

::: homework
### Problem 1 — Read an SDP

Look at `exercises/16/sdp-outside-phone.txt`. To which address and port
does the phone want its sound? To which address will Asterisk send it
with `rtp_symmetric=yes`, and why not to the same one?

### Problem 2 — How many ports?

An office expects 80 calls at the same time, all with two legs. Each leg
needs two ports. Which `rtpend` do you need with `rtpstart=10000`?

### Challenge — Silence on purpose

Block the RTP ports on your practice server and call 86:

    sudo iptables -I INPUT -p udp --dport 10000:10200 -j DROP

Which direction is silent? What does `rtp set debug on` show? Remove the
rule again with `-D` instead of `-I`.
:::

Continue with the [Part 4 project](project-03-broken-office.html).
