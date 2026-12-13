# 18. Registering with a provider

To call ordinary phone numbers you need a company that connects your
server to the telephone network. It is called a **SIP provider** or ITSP.
You get a number and an account, and your server logs in there like a
phone.

You do not need a contract for this chapter. Your second server plays the
part of the provider. It accepts your login, answers any number you dial,
and can call you "from outside".

## What a provider gives you

| Item | In this book |
|---|---|
| Server address | 192.168.1.22 |
| Username | `customer1` |
| Password | your choice |
| Phone number | 02100001000 |

Sometimes there is a fifth item, a *realm* or *proxy*, and a list of
codecs. Look in the provider's instructions for the words "Asterisk" and
"PJSIP". Ignore instructions for `sip.conf`.

::: note
The phone numbers in this book are made up. In a real setup you replace
them with your own.
:::

## Turn the branch into a provider

On the **second server**, remove the trunk from Chapter 17 and install the
new files. Set a password in `customers.conf` first.

    $ nano exercises/18/provider/pjsip.d/customers.conf
    $ sudo rm /etc/asterisk/pjsip.d/main.conf /etc/asterisk/extensions.d/main.conf
    $ sudo install -o asterisk -g asterisk -m 640 exercises/18/provider/pjsip.d/customers.conf /etc/asterisk/pjsip.d/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/18/provider/extensions.d/provider.conf /etc/asterisk/extensions.d/
    $ sudo sed -i '/to-main/d' /etc/asterisk/extensions.d/phones.conf
    $ sudo asterisk -rx "core restart now"

The last change removes `include = to-main` from the phones of the branch.

`customer1` looks like a phone account. That is all a provider sees of
you: a customer that logs in. The dialplan answers every number and reads
it back, so that you hear whether you sent the right digits.
02100009999 is always busy.

## Your side

On the **main server**, `exercises/18/main/pjsip.d/provider.conf`:

```ini
[provider]
type=registration
transport=transport-udp
server_uri=sip:192.168.1.22
client_uri=sip:customer1@192.168.1.22
contact_user=02100001000
outbound_auth=provider
retry_interval=60
forbidden_retry_interval=600
expiration=3600

[provider]
type=auth
auth_type=userpass
username=customer1
password=CHANGE-ME-customer1

[provider]
type=endpoint
context=from-provider
disallow=all
allow=alaw,ulaw
direct_media=no
outbound_auth=provider
aors=provider
from_user=customer1
from_domain=192.168.1.22
send_pai=yes

[provider]
type=aor
contact=sip:192.168.1.22:5060
qualify_frequency=60

[provider]
type=identify
endpoint=provider
match=192.168.1.22
```

Five sections with one name. Read them by purpose:

- **registration**: log in at the provider and stay logged in.
    - `server_uri` is the provider, `client_uri` is who we are there.
    - `contact_user` is the extension to which the provider sends incoming
      calls. With our phone number here, the dialplan can see which number
      was called.
    - `retry_interval` and `forbidden_retry_interval`: how many seconds to
      wait after a failed attempt. After a wrong password (`401`) Asterisk
      does not try again until you correct it and reload.
- **auth**: the same username and password, for the registration and for
  each call.
- **endpoint**: the calls.
    - `outbound_auth`: *we* prove who we are. A phone has `auth` instead,
      because there the other side proves it.
    - `from_user` and `from_domain`: many providers only accept calls that
      carry the username in `From`.
    - `send_pai=yes`: send the caller ID in a separate header, because
      `From` is already taken.
    - `allow=alaw,ulaw`: the telephone network does not use better codecs.
- **aor**: where to send calls.
- **identify**: calls from this address come from the provider. If your
  provider uses several addresses, add a `match` line for each.

The second server is no longer the branch, so remove that trunk from the
main server:

    $ sudo rm /etc/asterisk/pjsip.d/branch.conf

`extensions.d/branch.conf` may stay. Calls to 56XX simply fail.

## Incoming calls

```ini
[from-provider]
; Our phone number goes to the office number from Chapter 13.
exten = 02100001000,1,NoOp(Outside call from ${CALLERID(num)} to ${EXTEN})
    same = n,Goto(internal,5500,1)

; Any other number is not ours. Refuse it.
exten = _X.,1,NoOp(Outside call to unknown number ${EXTEN})
    same = n,Hangup(1)
```

`Goto(internal,5500,1)` continues at the office number from Chapter 13.
Every other number is refused: `Hangup(1)` tells the provider "this number
does not exist".

::: warn
`[from-provider]` must never include a context that can make outside
calls. Otherwise a stranger who calls you could be connected to an
expensive number at your cost.
:::

## Install and check

    $ nano exercises/18/main/pjsip.d/provider.conf
    $ sudo install -o asterisk -g asterisk -m 640 exercises/18/main/pjsip.d/provider.conf /etc/asterisk/pjsip.d/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/18/main/extensions.d/incoming.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "core reload"
    $ sudo asterisk -rx "pjsip show registrations"

     <Registration/ServerURI..............................>  <Auth....................>  <Status.......>
    ==========================================================================================

     provider/sip:192.168.1.22                               provider                    Registered

`Registered` is the word you want to see. `Unregistered` means that it has
not logged in yet: wait a few seconds and look again. `Rejected` means that
the attempt failed. `messages.log` tells you why: `Fatal response '401'` is
a wrong username or password, `No response received` means that the provider
does not answer.

Now call yourself from outside: on phone 201, registered at the second
server, dial 02100001000. On the main server:

    -- Executing [02100001000@from-provider:1] NoOp("PJSIP/provider-00000001", "Outside call from 084000000001 to 02100001000") in new stack
    -- Executing [02100001000@from-provider:2] Goto("PJSIP/provider-00000001", "internal,5500,1") in new stack

Outside office hours you hear the message from Chapter 13.

::: try-this
Stop Asterisk on the second server and watch
`pjsip show registrations` and `pjsip show contacts` on the first. How long
does it take until it notices? Which setting decides that?
:::

## Registration or fixed address?

Some providers do not want a registration. They know your public address
and send calls there. Then you leave out the `registration` section, and
often `auth`. The result is the trunk from Chapter 17. Such a provider
needs a fixed public address on your side.

## More on this chapter

One page goes deeper, with more examples and homework:

- [18a No two providers are the same](18a-provider-variants.html)

## Homework

::: homework
### Problem 1 — Which section?

In which of the five sections do you look for each problem?

1. `pjsip show registrations` says `Rejected`.
2. Incoming calls are refused with `No matching endpoint found`.
3. Outgoing calls fail with `488 Not Acceptable Here`.
4. The provider has moved to a new address.

### Problem 2 — A second number

You buy a second number, 02100001001. It should ring the store directly.
`exercises/18/homework/01-second-number.conf`.

### Challenge — Hidden callers

Calls to 02100001002 without a caller ID should hear
`privacy-unident` and be disconnected. All others ring the front desk.
`exercises/18/homework/02-block-callers.conf`.
:::

Stuck or finished? Open the
[homework solutions page](18-registering-to-a-provider-solutions.html).
