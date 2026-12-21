# 18a. No two providers are the same

Chapter 18 used a provider that behaves well: it sends the number that was
dialled, in the form that you expect. Real providers differ in small
things, and each difference looks like a broken trunk. This page collects
the common ones and shows which line each of them changes.

## From their words to your file

Providers describe their service in their own words. Translate:

| The provider writes | You change |
|---|---|
| "Authentication by IP address" | no `registration`, no `auth`, no `outbound_auth` |
| "Our gateways are A, B and C" | one `match` line in `identify` for each |
| "Use the proxy sip.example.com" | `outbound_proxy` in `registration` and `endpoint` |
| "Register at X, send calls to Y" | `server_uri` is X, `contact` in the `aor` is Y |
| "Caller ID in P-Asserted-Identity" | `send_pai=yes` |
| "Caller ID in Remote-Party-ID" | `send_rpid=yes` |
| "Caller ID in From" | no `from_user` |
| "Codec G.711 A-law only" | `allow=alaw` |

If a line of their instructions is missing here, find the section first:
logging in, sending, receiving, or sound.

## How our number travels

We called a number with each setting and looked at the `INVITE` that the
provider received. The caller ID in the dialplan was always 02100001000.

`from_user=customer1` and `send_pai=yes`, as in Chapter 18:

    From: <sip:customer1@192.168.1.22>
    P-Asserted-Identity: "Front Desk" <sip:02100001000@192.168.1.22>

`send_rpid=yes` in place of `send_pai`:

    From: <sip:customer1@192.168.1.22>
    Remote-Party-ID: "Front Desk" <sip:02100001000@192.168.1.22>;party=calling;privacy=off;screen=no

Without `from_user`:

    From: "Front Desk" <sip:02100001000@192.168.1.22>

With `from_user`, but with neither `send_pai` nor `send_rpid`:

    From: <sip:customer1@192.168.1.22>

In the last case, our number is nowhere in the message. The provider shows
some default number, or rejects the call. If people tell you that you call
from an unknown number, look at these headers first.

::: note
"Front Desk" travels too. If names of employees should stay inside, set a
neutral name before the call: `Set(CALLERID(name)=)`.
:::

## The number arrives in another form

The same number can be written in three ways: 02100001000, 622100001000
and +622100001000. The practice provider can send all of them. On the
**second server**:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/18/practice/18a-provider-calls.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

Dial 4181 on phone 201. It calls the main office with `+62`. On the main
server:

    NOTICE: res_pjsip_session.c: provider: Call (UDP:192.168.1.22:5060) to extension '+622100001000' rejected because extension not found in context 'from-provider'.

Not even `_X.` matched, because `+` is not a digit. 4182 sends 62 without
`+`. That one reaches `_X.` and is refused as an unknown number:

    -- Executing [622100001000@from-provider:1] NoOp("PJSIP/provider-00000001", "Outside call to unknown number 622100001000") in new stack

Do not write the dialplan for each number three times. Bring every form
into one, at the entrance. `exercises/18/practice/18a-number-formats.conf`:

```ini
[from-provider]
; International forms of our number: +622100001000 and 622100001000.
exten = _+62X.,1,Goto(0${EXTEN:3},1)
exten = _62X.,1,Goto(0${EXTEN:2},1)
```

    -- Executing [+622100001000@from-provider:1] Goto("PJSIP/provider-0000005c", "02100001000,1") in new stack
    -- Executing [02100001000@from-provider:1] NoOp("PJSIP/provider-0000005c", "Outside call from +6284000000001 to 02100001000") in new stack

A wrong number is still refused: after the change it starts with 0 and
meets `_X.` as before.

## The username arrives instead of the number

Some providers send every call to the username, here `customer1`. The
number that was dialled is only in the `To` header. `PJSIP_HEADER` reads
it:

```ini
exten = customer1,1,Set(TO=${PJSIP_HEADER(read,To)})
    same = n,NoOp(To: ${TO})
    same = n,Set(CALLED=${FILTER(0-9+,${CUT(CUT(TO,@,1),:,2)})})
    same = n,GotoIf(${DIALPLAN_EXISTS(from-provider,${CALLED},1)}?${CALLED},1)
    same = n,Hangup(1)
```

From the inside to the outside:

| Step | Result |
|---|---|
| `${TO}` | `<sip:02100001000@192.168.1.12>` |
| `CUT(TO,@,1)`: the part before `@` | `<sip:02100001000` |
| `CUT(...,:,2)`: the part after the colon | `02100001000` |
| `FILTER(0-9+,...)`: only digits and `+` stay | `02100001000` |

::: warn
`FILTER` is not decoration. The text in `To` comes from outside. We sent a
call with `office,88` in that place and left `FILTER` out. `Goto` read it
as context and extension, and the stranger was inside `[office]`:

    -- Executing [naive@from-provider:4] Goto("PJSIP/provider-00000014", "office,88,1") in new stack
    -- Executing [88@office:1] Answer("PJSIP/provider-00000014", "") in new stack

From `[office]`, outside calls are possible, at your cost. With `FILTER`,
only 88 is left, and `[from-provider]` refuses it. Filter everything that
comes from outside before you use it in `Goto` or `Dial`.
:::

## A caller who can be called back

A call from +6284000000001 appears on the phone with exactly this number.
Press "call back", and the phone dials something that your dialplan does
not know: the 9 is missing. `clean-caller` repairs the number:

```ini
[clean-caller]
exten = s,1,Set(LOCAL(NUM)=${CALLERID(num)})
    same = n,ExecIf($["${NUM:0:1}" = "+"]?Set(NUM=${NUM:1}))
    same = n,ExecIf($["${NUM:0:2}" = "62"]?Set(NUM=0${NUM:2}))
    same = n,ExecIf($["${NUM:0:1}" = "0"]?Set(CALLERID(num)=9${NUM}))
    same = n,Return()
```

Each line removes or adds one thing, and the next line works with the
result. 02100001003 uses it. Dial 4183 on phone 201:

    -- Executing [02100001003@from-provider:2] NoOp("PJSIP/provider-0000005e", "The phone shows 9084000000001") in new stack

An `anonymous` caller passes through without a change, because none of
the conditions is true. The 9 becomes useful in
[Chapter 19](19-outbound-routes.html).

## Two accounts at one provider

Two companies share your server, each with its own account at the same
provider. Both accounts have the address 192.168.1.22, so `identify`
cannot tell them apart. The first one gets all calls.

The option `line` solves this. In the `registration` of the second
account, `exercises/18/practice/18a-two-accounts.conf`:

```ini
line=yes
endpoint=second
```

Asterisk adds a random word to the address that it registers. The provider
keeps the address and returns it with each call:

    INVITE sip:02100001005@192.168.1.12:5060;line=dgljbvp SIP/2.0

    -- Executing [02100001005@from-second:1] NoOp("PJSIP/second-00000000", "Call for the second account from 084000000001") in new stack

The second account has no `identify` section, and its own context,
`from-second`. To try it, install `18a-provider-customer2.conf` in
`pjsip.d` on the second server and `18a-two-accounts.conf` in `pjsip.d` on
the main server, with the same password in both. Reload both servers and
dial 4185 on phone 201.

If you only have two **numbers** on one account, you need none of this. The
context sees the number, as in problem 2 of Chapter 18.

## A new provider, step by step

1. `pjsip show registrations`: `Registered`?
2. `pjsip set logger on`, then call yourself from a mobile phone. In which
   form does our number arrive, and in which form the caller's?
3. Make a call to your mobile phone. Which number does it show?
4. Hang up once on each side. Does the call end on the other one?
5. Talk for longer than 15 minutes. Some connections are cut by a timer.
6. Write the answers into your office plan, next to the account.

::: try-this
Install `18a-number-formats.conf` on the main server, reload the dialplan,
and dial 4181, 4182 and 4183 on phone 201. Predict the first `Executing`
line of each call before you look.
:::

## Homework

::: homework
### Problem 1 — Read the instructions

Which lines do you change for each sentence?

1. "Calls reach you from 203.0.113.21 and 203.0.113.22."
2. "We identify you by your public address. Do not register."
3. "Numbers are delivered in the format 2100001000", without 0 and 62.
4. "Calls without a valid number in P-Asserted-Identity are rejected."

### Problem 2 — Which line is ringing?

Calls to 02100001004 ring the front desk, and the display shows "Sales" in
front of the caller's name. `exercises/18/homework/18a-01-which-line.conf`.

### Challenge — Who can send us a call?

A stranger sends an `INVITE` for 02100001000 to your server, from an
address that is not in `identify`. What happens, and where do you see it?
What would change if you wrote `match=0.0.0.0/0` "so that all servers of
the provider work"?
:::

Stuck or finished? Open the
[homework solutions page](18a-provider-variants-solutions.html).
