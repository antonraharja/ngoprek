# 01. What is a phone system?

An office with ten people does not have ten phone lines. It has ten
phones, one or two lines to the phone company, and a machine in between
that connects them. That machine is called a **PBX**, short for *private
branch exchange*. This chapter explains what a PBX does and which parts
of it you will meet in the rest of the book. No computer is needed.

## The work of a PBX

Think of what happens in an office during one morning:

- Someone in the store dials 5501 and the phone at the front desk rings.
- A customer calls the office number and hears "press 1 for support".
- The warehouse tries to call a mobile number and is refused.
- Nobody answers, so the caller leaves a message.

For each call, the PBX makes the same decision: *this phone dialled this
number, what should happen now?* Everything else is detail.

In the past, a PBX was a cabinet with a cable to each phone. **Asterisk**
is a program that does the same work on an ordinary computer. The phones
are connected through the network, and the decisions are written in text
files that you can read and change.

## The words this book uses

| Word | Meaning |
|---|---|
| **Endpoint** | Anything Asterisk exchanges calls with: a phone, another server, a phone company. |
| **Account** | The name and password a phone uses to log in, for example 101. |
| **Extension** | A number somebody can dial, for example 5501. |
| **Dialplan** | The rules that say what happens when an extension is dialled. |
| **Trunk** | A connection to another phone system or to a phone company. |
| **Channel** | One leg of a call, between Asterisk and one endpoint. |
| **Codec** | The method used to turn sound into data and back. |

Two of these are easy to mix up. An *account* belongs to a device. An
*extension* is a number that people dial. Extension 5501 may ring account
101, or three accounts at once, or no phone at all: extension 88 in this
book tells you the time.

## A call has two legs

When the store calls the front desk, the two phones do not talk to each
other directly. The store's phone calls Asterisk. Asterisk looks up what
to do, then makes a second call to the front desk, and connects the two.

```flowchart
N a oval 0 0 Store phone
N b action 0 1 Asterisk|reads the dialplan
N c oval 0 2 Front desk phone
E a b label=leg 1
E b c label=leg 2
```

Each leg is a channel. That is why Asterisk can do things in the middle:
play music to one side, record the call, or ring a different phone when
the first one does not answer.

## Signalling and sound travel separately

A call over the network uses two kinds of traffic:

- **SIP** (Session Initiation Protocol) carries the *signalling*: "I want
  to call 5501", "it is ringing", "it was answered", "goodbye". These are
  short text messages, normally sent to port 5060.
- **RTP** (Real-time Transport Protocol) carries the *sound*: about 50
  small packets per second in each direction, on ports agreed on for each
  call.

```flowchart
N a oval 0 0 Phone
N b oval 0 2 Asterisk
N c oval 1 0 Phone
N d oval 1 2 Asterisk
E a b label=SIP
E c d label=RTP
```

Keep this separation in mind. When a phone rings and is answered but
nobody hears anything, SIP worked and RTP did not. Chapter 16 is about
exactly that.

## Registration: where is the phone?

A phone can move. Today it has one network address, tomorrow another. So
a phone regularly tells Asterisk: *I am account 101, here is proof that I
know the password, and you can reach me at this address.* This is called
**registration**. Asterisk remembers the address for a few minutes, and
the phone repeats the message before the time runs out.

A phone does not need to be registered to *make* a call, because it knows
where the server is. It must be registered to *receive* one.

## One call from start to end

The store (account 103) calls the front desk (extension 5501, account
101):

1. The store's phone sends a SIP message to Asterisk: call 5501.
2. Asterisk checks the password of account 103.
3. Asterisk looks in the dialplan: what may the store dial, and what
   does 5501 do? It finds "ring account 101".
4. Asterisk looks up where account 101 is registered and calls it.
5. The front desk answers. Asterisk answers the store's leg as well.
6. Sound flows between each phone and Asterisk.
7. Someone hangs up. Asterisk ends the other leg and writes a record of
   the call.

::: try-this
Think of the last time you called a company and reached a voice menu.
Write down every step you went through, from the first ring to the moment
a person answered. Which steps were decisions of the machine, and what did
each decision depend on?
:::

## How many calls at once?

The number of phones says little about the load. What counts is how many
calls happen *at the same time*. A common codec, G.711, needs about
90 kbit/s in each direction for each leg, counting the packet headers. An
outside call through an internet connection uses that once in each
direction. Ten outside calls at the same moment need about 900 kbit/s up
and 900 kbit/s down. A small virtual machine handles that without effort.

## Homework

These problems are done on paper.

::: homework
### Problem 1 — Account, extension or trunk?

For each item, write whether it is an account, an extension, or a trunk:

1. The number 88, which tells the time.
2. The name and password typed into a phone app.
3. The connection to the phone company.
4. 5500, which rings three phones at once.
5. The connection between the main office and a branch.

### Problem 2 — Put the steps in order

These are the steps of a call from the warehouse to the store, mixed up.
Put them in order.

- A. Asterisk calls the store's phone.
- B. The store answers.
- C. The warehouse phone sends "call 5503" to Asterisk.
- D. Asterisk writes a record of the call.
- E. Asterisk checks the password of the warehouse phone.
- F. Sound flows in both directions.
- G. Asterisk finds in the dialplan what 5503 does.
- H. The warehouse hangs up.

### Problem 3 — SIP or RTP?

Decide for each complaint whether you would look at SIP or at RTP first:

1. "The phone says *registration failed*."
2. "I can hear them, but they cannot hear me."
3. "It rings here, but when I pick up it is silent."
4. "When I dial 5502, I get a busy tone immediately."

### Challenge — Count the legs

At one moment, an office has these calls: the store is talking to the
front desk; a customer is waiting in a queue and hears music; four people
are in a conference room, one of them calling in from outside. How many
channels does Asterisk have open?
:::

Stuck or finished? Open the
[homework solutions page](01-what-is-a-pbx-solutions.html).
