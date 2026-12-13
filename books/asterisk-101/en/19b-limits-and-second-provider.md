# 19b. Limits, personal PINs and a second provider

Chapter 19 has one limit, one PIN and one provider for the whole office.
This page refines each of them: a limit for each phone, a PIN for each
person, and a second way out when the first one fails.

All three are in `exercises/19/practice/19b-limits.conf`:

    $ sudo install -o asterisk -g asterisk -m 640 exercises/19/practice/19b-limits.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "dialplan reload"

The practice numbers 4191, 4192 and 4193 are followed by the number
outside, without the 9. They only accept local numbers.

## One call for each phone

`GROUP()=outside` counts all outside calls together. If the limit is two,
one person with two calls blocks everybody else. A channel can be in a
second group at the same time, if you give that group a **category**:

```ini
[one-each]
exten = s,1,Set(WHO=${CALLERID(num)})
    same = n,Set(GROUP(phone)=${WHO})
    same = n,GotoIf($[${GROUP_COUNT(${WHO}@phone)} > 1]?refuse)
    same = n,Gosub(dial-out,s,1(${ARG1}))
    same = n,Return()
    same = n(refuse),Log(WARNING,Outside call refused: ${WHO} already has one, wanted ${ARG1})
    same = n,Playback(all-circuits-busy-now)
    same = n,Return()
```

`GROUP(phone)=5501` means: in the category `phone`, this channel belongs to
the group `5501`. `[dial-out]` then adds the group `outside` as before.
During a call:

    $ sudo asterisk -rx "group show channels"
    Channel                    Group                 Category
    PJSIP/101-0000003d         5501                  phone
    PJSIP/101-0000003d         outside               (default)

A second call from the same phone:

    WARNING[3679][C-0000002b] Ext. s: Outside call refused: 5501 already has one, wanted 2000002

`WHO` is set first, because `[dial-out]` replaces the caller ID with the
number of the office. When the call ends, the channel leaves its groups by
itself. Nothing has to be counted down.

The same method limits other things:

| Limit | Line |
|---|---|
| for each department | `Set(GROUP(department)=store)` |
| for each provider | `Set(GROUP(trunk)=provider)` |
| for international calls only | `Set(GROUP(kind)=international)` |

::: note
`Log(WARNING,...)` writes your own line into `messages.log`. Use it for
every refusal that has to do with money or access. You will not see the
attempt in any other place.
:::

## A PIN for each person

`Authenticate(${INTERNATIONAL_PIN},,4)` has three weak points. Everybody
uses the same PIN, so nobody knows who made the call. When a colleague
leaves, all others need a new one. And the PIN is readable in the log:

    Executing [900999000000@office:2] Authenticate("PJSIP/101-00000065", "4711,,4") in new stack

`Authenticate` can read a file with one line for each person, a name and
the **hash** of the PIN:

    $ read -rsp "PIN: " pin; echo
    $ printf '%s' "$pin" | md5sum
    $ sudo install -o asterisk -g asterisk -m 640 /dev/null /etc/asterisk/pins.txt
    $ sudo nano /etc/asterisk/pins.txt

The third command creates an empty file, so run it only once. A line has
the form `budi:` and the 32 characters from `md5sum`, without
spaces. `read -s` does not show the PIN and keeps it out of the history of
the shell.

```ini
[personal-pin]
exten = _X.,1,Answer()
    same = n,Set(WHO=${CALLERID(num)})
    same = n,Set(WANTED=${EXTEN})
    same = n,Authenticate(/etc/asterisk/pins.txt,am,4)
    same = n,Set(PIN_OK=yes)
    same = n,Log(NOTICE,Outside call by ${CHANNEL(accountcode)} from ${WHO} to ${WANTED})
    same = n,Gosub(dial-out,s,1(${EXTEN}))
    same = n,Hangup()
exten = h,1,ExecIf($["${PIN_OK}" != "yes"]?Log(WARNING,No valid PIN from ${WHO} for ${WANTED}))
```

- The first argument starts with `/`, so it is a file and not the PIN.
- `m` reads lines with a name and a hash. `a` puts the name into the
  **account code** of the channel. With `m` alone, the PIN is checked but
  the name stays empty.
- After three wrong attempts, `Authenticate` hangs up. The lines below it
  never run. `h` is the extension that Asterisk runs after a call has
  ended, so it can still write the warning.

A call with the right PIN, and one with three wrong ones:

    NOTICE[4638][C-00000040] Ext. 2000003: Outside call by budi from 5501 to 2000003
    WARNING[4083][C-00000034] Ext. h: No valid PIN from 5501 for 2000003

The account code is also stored in the call records of
[Chapter 21](21-call-records.html), so you can add up the calls of each
person there.

::: warn
A PIN with four digits has only 10000 possibilities. Whoever can read
`pins.txt` can try all of them in a second, in spite of the hash. The file
must be readable only for `asterisk`, and it does not belong into a
backup that others can open. Use six digits or more for international
calls, and change the last argument of `Authenticate` with it.
:::

## A second provider

The challenge in Chapter 19 added a second `Dial`. `[two-providers]` goes
further: it skips a provider that is known to be down, and writes down
which one failed and why.

```ini
    same = n,Set(VIA=provider)
    same = n(try),Set(REASON=not reachable)
    same = n,GotoIf($["${DEVICE_STATE(PJSIP/${VIA})}" = "UNAVAILABLE"]?failed)
    same = n,Dial(PJSIP/${ARG1}@${VIA},60)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,GotoIf($["${DIALSTATUS}" = "NOANSWER"]?noanswer)
    same = n,Set(REASON=${DIALSTATUS} with cause ${HANGUPCAUSE})
    same = n(failed),Log(WARNING,${VIA} failed for ${WHO} to ${ARG1}: ${REASON})
    same = n,GotoIf($["${VIA}" = "provider2"]?full)
    same = n,Set(VIA=provider2)
    same = n,Goto(try)
```

```flowchart
N a action 0 0 VIA = provider
N b decision 1 0 Reachable?
N c action 2 0 Dial through VIA
N d decision 3 0 Busy or|no answer?
N e oval 4 0 Tell the|caller
N f action 3 1 Write to|the log
N g decision 4 1 Was it|provider2?
N h oval 5 1 All lines|busy
N i action 4 2 VIA =|provider2
E a b
E b c label=yes
E b f label=no
E c d
E d e label=yes
E d f label=no
E f g
E g h label=yes
E g i label=no
```

After "VIA = provider2", the flow returns to "Reachable?" with the new value.

The second provider plays on a third server, 192.168.1.32, with the files
for the provider from Chapter 18. `exercises/19/practice/19b-provider2.conf`
is the trunk on the main server. It has no `registration`, because we only
want to send calls through this provider, not receive any.

We tested three failures:

| First provider | What the log says | Caller waits |
|---|---|---|
| refuses the call with `503` | `provider failed for 5501 to 2888888: CONGESTION with cause 34` | not noticeably |
| down for more than a minute | `provider failed for 5501 to 2000001: not reachable` | not noticeably |
| went down a moment ago | `provider failed for 5501 to 2000001: CHANUNAVAIL with cause 18` | 32 seconds |

The last line is the weak point. As long as the check has not noticed the
failure, the first call waits until SIP gives up. A shorter
`qualify_frequency`, such as 15, makes this window smaller. See the
challenge in [17a](17a-one-call-two-servers.html).

Two providers help only if they fail independently. If both use the same
internet line, a cut cable stops both.

::: warn
Emergency calls need this more than any other call. If you have a second
provider that connects them, add a second `Dial` to `[out-emergency]`,
without limits and without a PIN.
:::

## Limits outside of your server

Your dialplan is the first line, not the only one. Ask the provider for:

- a block for countries that you never call,
- a limit in money for each day, after which calls stop,
- a message when the daily amount is unusual.

These still work if somebody takes over your server.

::: try-this
Call 41912000001 from 101, and during the call from 102 as well. Then try a
second call from 101. Compare with `group show channels`.
:::

## Clean up

Before the [project](project-04-two-offices.html), remove the practice
files of Chapters 17 to 19 from the main server:

    $ sudo sh -c 'rm -f /etc/asterisk/extensions.d/17?-*.conf /etc/asterisk/extensions.d/18?-*.conf /etc/asterisk/extensions.d/19?-*.conf'
    $ sudo sh -c 'rm -f /etc/asterisk/extensions.d/hw17*.conf /etc/asterisk/extensions.d/hw18*.conf /etc/asterisk/extensions.d/hw19*.conf'
    $ sudo sh -c 'rm -f /etc/asterisk/pjsip.d/18?-*.conf /etc/asterisk/pjsip.d/19?-*.conf'
    $ sudo asterisk -rx "core reload"

## Homework

::: homework
### Problem 1 — Read the log

What happened in each line, and what do you do?

1. `No valid PIN from 5503 for 2000003`, eleven times between 02:10 and
   02:25.
2. `provider failed for 5502 to 2000001: not reachable`, 40 times since
   09:00.
3. `Outside call refused: 5501 already has one`, every day.
4. `provider failed for 5501 to 2111111: CHANUNAVAIL with cause 1`, once,
   followed by the same line with `provider2`.

### Problem 2 — Calls for one day

Allow each phone 20 outside calls a day and write each refusal into the
log. `exercises/19/homework/19b-01-calls-per-day.conf`.

### Challenge — The wrong number

In number 4 of problem 1, the second attempt was useless: a number that
does not exist at one provider does not exist at the other. Change
`[two-providers]` so that cause 1 ends the attempt with a message of its
own.
:::

Stuck or finished? Open the
[homework solutions page](19b-limits-and-second-provider-solutions.html).
