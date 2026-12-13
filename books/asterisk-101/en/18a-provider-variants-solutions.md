# 18a. No two providers are the same — Homework solutions

Try every problem on your own first. For each sentence, ask whether it is
about logging in, sending or receiving.

## Problem 1 — Read the instructions

**Problem.** Turn four sentences into configuration.

**How to think about it.** "Reach you" is receiving, so `identify` and the
dialplan. "Identify you" is sending, so `auth` and `registration`.

**Worked solution.**

1. Two lines in `identify`: `match=203.0.113.21` and `match=203.0.113.22`.
2. Remove the `registration` and `auth` sections and the line
   `outbound_auth` in the endpoint. Your server needs a fixed public
   address.
3. Another line at the entrance:

        exten = _21X.,1,Goto(0${EXTEN},1)

    Nothing is removed here, so `${EXTEN}` stays complete.
4. `send_pai=yes` in the endpoint, and `CALLERID(num)` must be one of your
   own numbers before `Dial`. `[dial-out]` in Chapter 19 does this.

**Common mistakes.** Writing both addresses of number 1 into `contact`. In
an `aor`, `contact` says where *we* send calls.

## Problem 2 — Which line is ringing?

**Problem.** Show on the display that the call is for sales.

**How to think about it.** The display shows `CALLERID(name)`. The old name
should stay, so it belongs into the new value.

**Worked solution.**

```ini
[from-provider]
exten = 02100001004,1,NoOp(Call for sales from ${CALLERID(all)})
    same = n,Gosub(clean-caller,s,1)
    same = n,Set(CALLERID(name)=Sales ${CALLERID(name)})
    same = n,Goto(internal,5501,1)
```

The phone receives:

    From: "Sales Outside Caller" <sip:9084000000001@192.168.1.12>

**Common mistakes.** Changing `CALLERID(num)` to "Sales". It is visible
too, but nobody can call back any more.

## Challenge — Who can send us a call?

**Problem.** Predict what happens to a call from a strange address.

**How to think about it.** Asterisk first looks for the endpoint, and only
then for the extension.

**Worked solution.** No endpoint matches, so the caller gets
`401 Unauthorized`, and the dialplan never starts. In `messages.log`:

    NOTICE: res_pjsip/pjsip_distributor.c: Request 'INVITE' from '<sip:084000000001@192.168.1.32>' failed for '192.168.1.32:5060' (callid: cb87325e18) - No matching endpoint found

With `match=0.0.0.0/0`, every address belongs to the endpoint `provider`.
Strangers reach `[from-provider]`, and any mistake there, such as the
missing `FILTER`, is open to all of them. Your own phones stop working too,
because Asterisk looks at the address before the username. Phone 101 dials
88, and the call arrives in the wrong context:

    -- Executing [88@from-provider:1] NoOp("PJSIP/provider-00000001", "Outside call to unknown number 88") in new stack

**Common mistakes.** Thinking that the firewall of the office prevents it.
The port for SIP is open for the provider, and if the rule does not name
addresses, it is open for all.

## Done?

The provider can speak its own dialect now. Next, the calls that cost
money: [Chapter 19](19-outbound-routes.html).
