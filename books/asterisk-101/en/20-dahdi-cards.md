# 20. Analog phones and lines with DAHDI

Not every building has only SIP phones. There may be a fax machine, old
analog phones, or a copper line from the phone company. A card with
telephone sockets connects them to the server. The driver for such cards
is called **DAHDI** (Digium Asterisk Hardware Device Interface).

Read this chapter if you have such a card. If not, skip to the
[Part 5 project](project-04-two-offices.html). Nothing later depends on
it.

::: note
The configuration in this chapter was not tested with a real card. The
software packages were installed and the driver was built on Ubuntu 26.04.
The output of `dahdi_hardware` and `dahdi_cfg` depends on your card, so
it is described and not printed.
:::

## Do you need a card?

| You have | Simpler solution |
|---|---|
| Two analog phones or a fax | An **ATA**, a small box with a network socket and telephone sockets. It registers like a SIP phone. |
| An analog line | An FXO gateway, the same kind of box in the other direction. |
| A digital line with 30 channels (E1) | A card, or a gateway. |

An ATA or a gateway works with a virtual machine and needs no driver. A
card needs a physical server with a free slot. VirtualBox cannot pass
such a card to the virtual machine. For a new installation, prefer the
box. This chapter is for cards that are already there.

## FXS and FXO

An analog line has two ends that are not the same:

- The end that supplies power and makes the phone ring is **FXS**
  (*station*). A phone is plugged into an FXS socket.
- The end that receives the ringing is **FXO** (*office*). A line from the
  phone company is plugged into an FXO socket.

```flowchart
N a oval 0 0 Analog phone
N b action 0 1 FXS port
N c action 0 2 Asterisk
N d action 0 3 FXO port
N e oval 0 4 Line of the|phone company
E a b route=down
E b c route=down
E c d route=down
E d e route=down
```

::: warn
Never plug a line from the phone company or a wall socket into an FXS
port. Both sides supply power, and the card may be damaged.
:::

The configuration uses the names the other way round: a port for a phone
uses `fxo` **signalling**, because it has to speak to a device that behaves
like an FXO. If the port type is FXS, write `fxo_ks`. If it is FXO, write
`fxs_ks`.

## Install

    $ sudo apt install dahdi dahdi-dkms asterisk-dahdi linux-headers-generic

- `dahdi-dkms` builds the kernel driver on your server. It is built again
  after every kernel update, which is why the kernel headers are needed.
- `dahdi` contains the tools.
- `asterisk-dahdi` connects both to Asterisk.

Some cards also need `dahdi-firmware-nonfree`. If a module complains about
missing firmware, install it.

Find the card:

    $ sudo dahdi_hardware

It prints one line per card, with the name of its driver. If it prints
nothing, the card is not recognised: check that it is in the slot
properly, and look for its name in the list of supported hardware.

## Configure the driver

The driver must be loaded first. Restart the server once after the
installation, or load the driver that `dahdi_hardware` named with
`sudo modprobe`. Then:

    $ sudo dahdi_genconf
    $ sudo dahdi_cfg -vv

`dahdi_genconf` looks at the hardware and writes two files:
`/etc/dahdi/system.conf` for the driver and
`/etc/asterisk/dahdi-channels.conf` for Asterisk. `dahdi_cfg` applies the
first one and lists the channels.

Each country has its own dial tone and busy tone. `dahdi_genconf` has
written two lines about this at the end of `/etc/dahdi/system.conf`:

    loadzone = us
    defaultzone = us

Change `us` to your country and run `dahdi_cfg` again. DAHDI does not know
every country. Indonesia (`id`) is missing. Choose one whose busy tone sounds
like yours, for example try `sg` or `my`, and test whether `busydetect`
below recognises the end of a call.

## Configure Asterisk

`exercises/20/chan_dahdi.conf` includes the generated file:

```ini
[trunkgroups]

[channels]
usecallerid=yes
hidecallerid=no
echocancel=yes
echocancelwhenbridged=no

; Analog lines do not say "the caller hung up". Listen for the busy tone.
busydetect=yes
busycount=6

; The file that dahdi_genconf writes.
#include dahdi-channels.conf
```

An analog line does not tell you that the other side has hung up. It
only plays the busy tone. `busydetect` listens for it. Without it, a line
can stay occupied for hours after the call has ended.

This is how the generated file may look for a card with two phones and two
lines, after you have changed `context`, `callerid` and `group`:

```ini
; Port 1: an analog phone. A port for a phone uses fxo signalling.
signalling=fxo_ks
callerid="Analog Phone 1" <5511>
context=office
channel => 1

; Port 2: another analog phone.
signalling=fxo_ks
callerid="Analog Phone 2" <5512>
context=office
channel => 2

; Ports 3 and 4: lines from the phone company. They use fxs signalling.
signalling=fxs_ks
callerid=asreceived
group=0
context=from-pstn
channel => 3-4
```

`channel => 1` uses all settings written **above** it. The order matters in
this file. `group=0` puts both lines into one group, so that a call takes
the one that is free.

Restart Asterisk and look:

    $ sudo install -o asterisk -g asterisk -m 640 exercises/20/chan_dahdi.conf /etc/asterisk/
    $ sudo chown asterisk:asterisk /etc/asterisk/dahdi-channels.conf
    $ sudo asterisk -rx "core restart now"
    $ sudo asterisk -rx "dahdi show channels"

## The dialplan

```ini
[internal]
exten = _551[12],1,NoOp(Internal call from ${CALLERID(num)} to ${EXTEN})
    same = n,Dial(DAHDI/$[${EXTEN} - 5510],20)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()

; An analog line does not say which number was dialled, so every call arrives
; at the extension s.
[from-pstn]
exten = s,1,NoOp(Call from the phone line, caller ${CALLERID(num)})
    same = n,Goto(internal,5500,1)

; Local numbers through the first free line of group 0.
; Use this context instead of [out-local] from Chapter 19.
[out-local-dahdi]
exten = _9NXXXXX.,1,NoOp(Local call from ${CALLERID(num)} to ${EXTEN:1})
    same = n,Dial(DAHDI/g0/${EXTEN:1},60)
    same = n,Playback(all-circuits-busy-now)
    same = n,Hangup()
```

- `Dial(DAHDI/1,20)` rings the phone at port 1. 5511 minus 5510 is 1.
- `DAHDI/g0/number` takes the first free line of group 0 and dials the
  number there. `G0` searches from the last line to the first.
- A call from an analog line arrives at extension `s`. The phone company
  does not say which number was called, because there is only one.

To use the line instead of the SIP provider for local calls, replace
`out-local` with `out-local-dahdi` in `phones.conf`. A copper line is also a
good choice for emergency calls. It usually works when the internet does
not.

## When it does not work

| What you see | What to check |
|---|---|
| `dahdi_hardware` shows nothing | The slot, and `sudo dmesg` for messages about the card. |
| `dahdi_cfg` reports an error for a channel | `fxs` and `fxo` are exchanged in `system.conf`. |
| The module is not loaded after a kernel update | `sudo dkms status`, and whether the headers of the new kernel are installed. |
| You hear your own voice | Echo. The echo canceller is set in `system.conf`, for example `echocanceller=mg2,3-4`. |
| The line stays busy after a call | `busydetect`, and `defaultzone` for the tones of your country. |
| Asterisk does not know `DAHDI` | `module show like dahdi`. Is `asterisk-dahdi` installed? |

## Homework

This chapter has no solutions page.

::: homework
### Problem 1 — What goes where?

Draw a card with four ports and write FXS or FXO next to each: a fax
machine, an analog phone in the warehouse, two lines from the phone
company. Add the signalling that belongs into the file.

### Problem 2 — Two ways outside

Write `[dial-out]` from Chapter 19 so that local calls use `DAHDI/g0`
first, and the SIP provider when all lines are busy. Which value of
`DIALSTATUS` do you expect when no line is free?

### Challenge — Without a card

Find the price and the manual of an ATA with two sockets. Write the
account in `pjsip.d/phones.conf` that it would need. What is different
from the account of a softphone?
:::

Continue with the [Part 5 project](project-04-two-offices.html).
