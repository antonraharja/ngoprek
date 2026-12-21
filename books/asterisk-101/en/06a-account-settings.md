# 06a. An account, setting by setting

Chapter 6 gave you an account that works. This page changes one line at a time and
looks at what happens. That way you learn what each line is for, and you will
recognise the message when one of them is wrong.

Keep a copy of the working file, and keep the log open in a second window:

```bash
sudo cp -p /etc/asterisk/pjsip.conf /etc/asterisk/pjsip.conf.good
sudo tail -f /var/log/asterisk/messages.log
```

After each change, reload, and connect the phone again:

```bash
sudo asterisk -rx "pjsip reload"
```

## How the three sections find each other

```flowchart
N p oval 0 1 Phone sends|"I am 101"
N e action 1 1 endpoint|[101]
N a action 2 0 auth|auth=101
N r action 2 2 aor|aors=101
N x oval 3 0 password|is correct?
N y oval 3 2 store the|address
E p e
E e a
E e r
E a x
E r y
```

1. Asterisk takes the username from the message and looks for an **endpoint** of
   this name.
2. The line `auth=` of the endpoint names the **auth** section with the password.
3. The line `aors=` names the **aor**, where the address of the phone is stored.

The auth section could have any name, if `auth=` says the same. The aor could not.
It must have the name that the phone registers with, here 101.

## One line is missing

We removed one line at a time, reloaded, connected the phone and dialled 1000:

| Removed | The phone connects? | Dial 1000 | In the log |
|---|---|---|---|
| `context=office` | yes | fails | `extension not found in context 'default'` |
| `allow=...` | yes | fails | nothing. The phone gets `488 Not Acceptable Here`. |
| `aors=101` | no | works | `has no configured AORs` |
| `max_contacts=1` | no | works | `has no configured max_contacts` |
| `auth=101` | **yes** | **works** | nothing |

Two lines of this table are worth a second look.

Without `aors` or `max_contacts`, the phone can call, but nobody can call the phone.
Registering and calling are two different things: to *make* a call, the phone only
has to prove who it is. To *receive* one, Asterisk must know its address.

Without `auth=101`, everything works. It works with a wrong password, and from any
other device in the network:

::: warn
An endpoint without `auth=` has **no password at all**. The password may still be in
the file, but nothing points to it. Asterisk does not warn you. Whoever knows the
number 101 can make calls with your account.
:::

You see it in the list of endpoints. Each needs a line `InAuth`:

```bash
sudo asterisk -rx "pjsip show endpoints" | grep -A 1 'Endpoint:  [0-9]'
```

Output:

     Endpoint:  101/101                                  Unavailable   0 of inf
         InAuth:  101/101

## A typing mistake that waits

Now write `caller_id=` in place of `callerid=` and reload. The phone still works. The
log says why:

    ERROR[...] config_options.c: Could not find option suitable for category '101' named 'caller_id' at line 19 of
    ERROR[...] res_sorcery_config.c: Could not create an object of type 'endpoint' with id '101' from configuration file 'pjsip.conf'
    NOTICE[...] res_sorcery_config.c: Retaining existing configuration for object of type 'endpoint' with id '101'

*Retaining existing configuration*: Asterisk cannot read the new section, so it keeps
the old one in memory. Your change has no effect, and nothing else seems wrong. After
the next restart there is no old one:

```bash
sudo asterisk -rx "pjsip show endpoints"
```

Output:

    No objects found.

One wrong word, and the whole section is gone, not only the line. This is how a phone
system fails on Monday because of a change made on Thursday. So after each reload, look
for `ERROR`:

```bash
sudo grep ERROR /var/log/asterisk/messages.log | tail -n 3
```

A wrong value has the same effect as a wrong name: `qualify_frequency=often` or
`allow=g722,ulaw,alwa`.

## One phone or several?

Two settings of the aor decide what happens when a second device connects with the same
account:

| `max_contacts` | `remove_existing` | The second device |
|---|---|---|
| 1 | `yes` | gets in, and the first one is removed |
| 1 | `no` | is refused: `will exceed max contacts of 1` |
| 2 | `yes` | gets in, both are connected. A third removes the oldest. |

The book uses the first line. If the app on your phone crashes and comes back with a
new address, it can connect at once. But there is a second side to it: if two people use
101 by mistake, each throws the other out, and the log has no warning about it. "My phone stops
ringing after a few minutes" can mean exactly that. Look at the address in
`pjsip show contacts`, wait, and look again.

## Is the phone still there?

A phone registers for an hour or so and then says nothing. If its battery is empty after
five minutes, Asterisk does not know it. `qualify_frequency=60` asks every 60 seconds:

| `pjsip show contacts` | Meaning |
|---|---|
| `Avail` | It answered. |
| `Unavail` | It did not answer within three seconds. |
| `NonQual` | Not asked yet, or never asked. |

Without `qualify_frequency`, the contact stays `NonQual`, and the endpoint says `Not in
use` as if all were well. A call to a phone that is switched off then waits for its
answer until the time is over.

## Who is calling?

`callerid` sets the name and number that others see. `exercises/06/practice/06a-who.conf`
has an extension that shows them:

```ini
exten = 4061,1,Answer()
    same = n,NoOp(Name: ${CALLERID(name)}, number: ${CALLERID(num)})
    same = n,Wait(1)
    same = n,SayDigits(${CALLERID(num)})
    same = n,Hangup()
```

`NoOp` does nothing except appear in the console. `${...}` inserts a value (Chapter 10).
Copy the file to `/etc/asterisk/`, and add a line to the end of `extensions.conf`:

```ini
#include "06a-who.conf"
```

Then `dialplan reload`. We entered the name "The Boss" in the settings of the phone, and
dialled 4061:

| In `pjsip.conf` | Result |
|---|---|
| `callerid="Front Desk" <101>` | Name: Front Desk, number: 101 |
| `callerid="Front Desk" <5501>` | Name: Front Desk, number: 5501 |
| `callerid=5501` | Name: (empty), number: 5501 |
| `callerid="Front Desk"` | Name: **The Boss**, number: 101 |
| no such line | Name: **The Boss**, number: 101 |

Without a number in angle brackets, the line has no effect, and the phone chooses its own
name. With both parts, the server decides. Write both, always.

## What Asterisk uses

`pjsip show endpoint 101` shows what is in force, also the many settings that you did not
write. The manual is built in as well:

```bash
sudo asterisk -rx "config show help res_pjsip endpoint context"
```

Output:

    ...
    context = [String] (Default: default) (Regex: false)

For an aor, the word is `aor` in place of `endpoint`. At the end, bring back the working
file:

```bash
sudo cp -p /etc/asterisk/pjsip.conf.good /etc/asterisk/pjsip.conf
sudo asterisk -rx "pjsip reload"
```

::: try-this
Set `remove_existing=no` and connect a second device as 101. What does the second phone
show, and what does the log say? Then disconnect the first one, and try again.
:::

## Homework

::: homework
### Problem 1 — Four accounts, four mistakes

`exercises/06/homework/06a-01-four-mistakes.conf` has the accounts 111 to 114, with one
mistake in each. Find them by reading. Write down for each account whether the phone can
connect and whether it can dial 1000. Then install the file and check.

### Problem 2 — A name that is hard to guess

Attackers try simple numbers such as 100 or 101 as usernames. Let the phone log in with the name
`desk-7f3k`, while its number stays 101.
`exercises/06/homework/06a-02-login-name.conf`.

### Challenge — The open door

On a server with 80 accounts, one has no `auth=`. Write one line for the shell that
finds it. `pjsip show endpoints` and the filters from
[Chapter 2](02-linux-command-line.html) are enough.
:::

Stuck or finished? Open the
[homework solutions page](06a-account-settings-solutions.html).
