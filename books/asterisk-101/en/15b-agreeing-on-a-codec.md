# 15b. Agreeing on a codec

Chapter 15 said: one side offers codecs, the other side answers. This page looks
at what exactly is agreed, who decides, and what happens when the two phones in a
call do not speak the same codec.

## Four offers

The server has `allow=g722,ulaw,alaw` from Chapter 11. A phone calls 86 with
different settings. These are the `m=audio` lines, without the port:

| The phone offers | `allow` on the server | The server answers |
|---|---|---|
| `0 101` | `g722,ulaw,alaw` | `0 101` |
| `0 9 101` | `g722,ulaw,alaw` | `9 0 101` |
| `9 0 101` | `alaw,ulaw` | `0 101` |
| `3 101` | `g722,ulaw,alaw` | `488` |

The numbers again: 0 is ulaw, 8 is alaw, 9 is g722, 3 is gsm. 101 is not a codec
but the keys.

- The answer contains only codecs that **both** sides have.
- Their order is the order of `allow`, not the order of the phone. See the second
  line.

## Which one is used?

The first one in the answer, if the phone follows the rules. But after the second
line, *both* codecs are agreed, and each side may send either of them. We made this
call with two kinds of phones:

| The phone | It sends | The server sends |
|---|---|---|
| takes the first codec of the answer | g722 | g722 |
| keeps to its own order | ulaw | g722 at first, then ulaw |

The server starts with the first codec of its answer. When something else arrives,
it follows the phone. So the order in `allow` is a wish that most phones respect.
If you want to be *sure* that a codec is used, allow only that one.

## Two legs, two agreements

In a call between two phones, the server talks to each one separately. Recorded in
`exercises/15/practice/15b-two-codecs.txt`: 101 only knows g722, 104 only knows
ulaw.

```flowchart
N a oval 0 0 Phone 101|g722
N b action 0 1 Asterisk|translates
N c oval 0 2 Phone 104|ulaw
E a b route=down
E b c route=down
```

```bash
grep 'm=audio' exercises/15/practice/15b-two-codecs.txt
```

Output:

    m=audio 20004 RTP/AVP 9 101
    m=audio 20004 RTP/AVP 9 101
    m=audio 12496 RTP/AVP 9 0 8 101
    m=audio 20012 RTP/AVP 0 101
    m=audio 18226 RTP/AVP 9 101

| Line | From | To | Meaning |
|---|---|---|---|
| 1, 2 | 101 | server | Offer: g722. Twice, because of the `401`. |
| 3 | server | 104 | Offer: g722, ulaw, alaw. |
| 4 | 104 | server | Answer: ulaw. |
| 5 | server | 101 | Answer: g722. |

Both agreements succeeded, although the phones have nothing in common. Without
Asterisk in the middle, this call would be impossible.

## Is Asterisk translating?

During the call:

```bash
sudo asterisk -rx "pjsip show channelstats"
```

Output:

     BridgeId ChannelId ........ UpTime.. Codec.   Count ...
     3b8879a2 101-00000072       00:00:05 g722      213 ...
     3b8879a2 104-00000073       00:00:05 ulaw      208 ...

Two legs of one bridge with two different codecs: yes, it translates. For details,
ask for one of the channels:

```bash
sudo asterisk -rx "core show channel PJSIP/104-00000073"
```

Output:

      NativeFormats: (ulaw)
     WriteTranscode: Yes (slin@16000)->(slin@8000)->(ulaw@8000)
      ReadTranscode: Yes (ulaw@8000)->(slin@8000)->(slin@16000)

`slin` is sound without compression. Asterisk unpacks the sound, changes it from
16000 to 8000 values per second, and packs it again. When both phones use g722,
both lines say `No`, and the packets are only passed on.

Translation costs two things:

- **Work.** With a few calls you do not notice it. With hundreds you do.
- **Quality.** g722 carries more of the voice than ulaw. What 104 hears is ulaw
  quality, and 101 also hears only ulaw quality, because the voice of 104 was
  already cut on the way in. The weakest leg decides how the call sounds.

ulaw and alaw have the same quality. Translating between them is harmless.

## The other lines of the SDP

| Line | Meaning |
|---|---|
| `a=rtpmap:9 G722/8000` | Number 9 is G722. The `8000` is a historical mistake in the standard: g722 has 16000 values per second. |
| `a=rtpmap:101 telephone-event/8000` | Keys are sent as their own packets, number 101. |
| `a=ptime:20` | 20 milliseconds of sound in each packet. |
| `a=sendrecv` | I want to send and receive. |

Instead of `sendrecv` you can find `sendonly`, `recvonly` or `inactive`. A phone
sends a new `INVITE` with one of them when you press "hold". If a call is silent
in one direction and the addresses are right, look at this line.

If `telephone-event` is missing on one side, the keys do not arrive as keys. Voice
menus then do not react, although you can hear each other perfectly.

## How much network does a call need?

ulaw, alaw and g722 all produce 64 kbit per second. With 20 ms per packet, that is
160 bytes of sound, 50 times per second. Each packet also needs an envelope:

| Part | Bytes |
|---|---|
| Sound | 160 |
| RTP | 12 |
| UDP | 8 |
| IP | 20 |
| **Together** | **200** |

200 bytes times 8 bits times 50 packets is 80,000 bits per second: **80 kbit/s in
each direction**, for each leg. Cable and Wi-Fi add a little more.

gsm has only 33 bytes of sound per packet. With the same envelope, that is 73
bytes or 29 kbit/s. The envelope is now larger than the letter. This is why a
codec with a quarter of the data does not need a quarter of the network.

In the office network these numbers do not matter. They matter on the internet
line, and there for the *upload*, which is often much smaller than the download.

## Which list should I use?

- `g722,ulaw,alaw` for phones, as in the book. Good sound inside the office, and
  two codecs that every device knows.
- For a provider, what the provider asks for, usually alaw or ulaw. The public
  telephone network does not carry g722, so offering it gains nothing.
- Always `disallow=all` first. Without it, `allow` adds to a list that is already
  there.
- Do not collect codecs. Every additional one is another combination that you have
  to test.

::: try-this
Switch off all codecs except alaw on one phone, and leave the other one as it is.
Call it, and run `pjsip show channelstats`. Which codec does each leg use? Listen:
do you hear the difference to a call with g722 on both sides? Switch them on again
afterwards.
:::

## Homework

::: homework
### Problem 1 — Who answers what?

`allow=alaw,g722,ulaw` on the server. What does the server answer, and which codec
does a phone use that follows the rules, if it offers:

1. `0 8 101`
2. `9 0 101`
3. `3 18 101`

### Problem 2 — A line for five calls

An office has an internet line with 10 Mbit/s download and 1 Mbit/s upload. Five
people telephone with the outside at the same time, with alaw. How much of the
upload do they use? How many calls would fill it?

### Challenge — Needless work

In `exercises/15/homework/15b-01-call.txt`, 101 offers g722 and alaw, and 104
knows only alaw. Both know alaw, and Asterisk still translates. Why? What would
you change for 101, and what would be the price?
:::

Stuck or finished? Open the
[homework solutions page](15b-agreeing-on-a-codec-solutions.html).
