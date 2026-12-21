# 19. Calls to the outside

Every call to the outside costs money, and the price depends on the
number. In this chapter you sort numbers into groups, decide who may use
which, and limit the damage if something goes wrong.

## 9 for an outside line

To call outside, people dial 9 first. Without it, Asterisk could not know
whether 5501 is a colleague or the beginning of a number in the city. The
9 is removed before the number is sent.

This chapter uses the way numbers are written in Indonesia. If you live
elsewhere, the patterns change, and the idea stays.

| Dialled | Kind | Pattern |
|---|---|---|
| 110, 112, 113, 115, 118, 119 | emergency | `_11[023589]` |
| 9 2000000 | local | `_9NXXXXX.` |
| 9 021 00001234 | long distance | `_90[2-79]XXXXX.` |
| 9 0840 00000001 | mobile | `_908XXXXXXX.` |
| 9 00 ... | international | `_900ZXXXXX.` |

## One context for each kind

`exercises/19/extensions.d/outbound.conf` starts with three global
variables, and then has one context for each price group:

```ini
[globals]
; The number other people see when we call them.
OUR_NUMBER=02100001000
; How many outside calls may run at the same time.
MAX_OUTSIDE_CALLS=2
; Callers must enter this PIN for international calls. Use digits only.
INTERNATIONAL_PIN=CHANGE-ME
```

The smallest one:

```ini
[out-local]
exten = _9NXXXXX.,1,Gosub(dial-out,s,1(${EXTEN:1}))
    same = n,Hangup()
```

`${EXTEN:1}` removes the 9. Everything else happens in a subroutine that
all groups share:

```ini
[dial-out]
exten = s,1,NoOp(Outside call from ${CALLERID(num)} to ${ARG1})
    same = n,Set(GROUP()=outside)
    same = n,GotoIf($[${GROUP_COUNT(outside)} > ${MAX_OUTSIDE_CALLS}]?full)
    same = n,Set(CALLERID(num)=${OUR_NUMBER})
    same = n,Dial(PJSIP/${ARG1}@provider,60)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,GotoIf($["${DIALSTATUS}" = "NOANSWER"]?noanswer)
    same = n(full),Playback(all-circuits-busy-now)
    same = n,Return()
    same = n(busy),Busy(10)
    same = n,Return()
    same = n(noanswer),Playback(number-not-answering)
    same = n,Return()
```

1. `GROUP()=outside` puts this call into a group named `outside`.
2. `GROUP_COUNT(outside)` is the number of calls in the group. If there are
   more than allowed, the caller hears that all lines are busy.
3. The caller ID becomes the number of the office. 5501 means nothing to
   people outside, and most providers reject numbers that are not yours.
4. `Dial` sends the call through the provider.
5. Each result gets its own answer.

The limit has two purposes. Your internet connection can only carry a
certain number of calls. And if somebody steals a password, they can run
two calls at a time instead of two hundred.

## Emergency numbers

```ini
[out-emergency]
exten = _11[023589],1,NoOp(EMERGENCY call from ${CALLERID(num)} to ${EXTEN})
    same = n,Set(CALLERID(num)=${OUR_NUMBER})
    same = n,Dial(PJSIP/${EXTEN}@provider,60)
    same = n,Hangup()
exten = _911[023589],1,Goto(${EXTEN:1},1)
```

They are different from all others:

- They work **with and without** the 9. In an emergency nobody remembers
  the 9.
- They are not counted and not limited.
- **Every** phone can dial them, including the warehouse. If you added a
  context of your own, such as the lobby in Chapter 12, include
  `out-emergency` there too.

::: warn
Which numbers work, and who answers them, differs from region to region.
Check the official list for your area and adapt the pattern. Find out from your provider whether it connects emergency calls at all,
and which address the emergency service sees. Many internet providers do
not connect them, or send them to the wrong city. Keep a mobile phone or
an ordinary line for emergencies, and put a label on the phones. Never
test by calling the real number. Ask the provider.
:::

## International calls with a PIN

```ini
[out-international]
exten = _900ZXXXXX.,1,Answer()
    same = n,Authenticate(${INTERNATIONAL_PIN},,4)
    same = n,Gosub(dial-out,s,1(${EXTEN:1}))
    same = n,Hangup()
```

`Authenticate` asks for the PIN, four digits here (the last
argument), and ends the call after three wrong attempts. Change the PIN
before you install the file. It must consist of digits. `CHANGE-ME` cannot
be typed on a phone, so international calls stay closed until you set it.

Fraud almost always goes to numbers in other countries. If nobody in your
office calls abroad, leave `out-international` out, and ask the provider to
block these calls on their side as well.

## Who may call what

`exercises/19/extensions.d/phones.conf` now contains the complete plan of
the office:

```ini
[office]
include = out-emergency
include = internal
include = services
include = to-branch
include = out-local
include = out-long-distance
include = out-mobile
include = out-international
include = invalid

[store]
include = out-emergency
include = internal
include = services
include = to-branch
include = out-local
include = invalid

[warehouse]
include = out-emergency
include = internal
include = invalid
```

Compare it with the table of the [Part 1 project](project-00-office-plan.html).
`out-emergency` is first in every context, `invalid` is last.

## Install and test

Set the PIN, then:

```bash
nano exercises/19/extensions.d/outbound.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/19/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

The practice provider answers every number and reads it back:

| From | Dial | Expected |
|---|---|---|
| 101 | 92000000 | "you entered", then 2000000 |
| 101 | 902100009999 | busy tone |
| 103 | 92000000 | works |
| 103 | 9084000000001 | "cannot be completed" |
| 104 | 92000000 | "cannot be completed" |
| 104 | 112 | works (with the practice provider) |
| 101 | 900999000000 | asks for the PIN |

::: warn
Test emergency numbers **only** while the trunk goes to your own practice
provider.
:::

Nobody has to make a call to check the permissions:

```bash
sudo asterisk -rx "dialplan show 9084000000001@store"
```

The first entry must be the one from `[invalid]`.

::: try-this
Set `MAX_OUTSIDE_CALLS=1`, reload, and make two outside calls at the same
time. What does the second caller hear? Set it back afterwards.
:::

## More on this chapter

Two pages go deeper, with more examples and homework:

- [19a Patterns for your own numbers](19a-patterns-for-your-numbers.html)
- [19b Limits, personal PINs and a second provider](19b-limits-and-second-provider.html)

## Homework

::: homework
### Problem 1 — Which context?

Which context handles each number, and who may dial it: the office, the
store, the warehouse?

1. 9118
2. 900999000000
3. 93000000
4. 9022000001
5. 5601

### Problem 2 — Toll-free

Numbers that start with 0800 cost the caller nothing. Let every phone dial
them. `exercises/19/homework/01-toll-free.conf`.

### Problem 3 — Not too long

3193 calls 02100001234 for at most 60 seconds, with a warning 20 seconds
before the end. `exercises/19/homework/02-time-limit.conf`.

### Challenge — A second provider

If the first provider does not answer, the call should go through a second
one, `provider2`. Which value of `DIALSTATUS` tells you that the provider
failed, and not the person you called? Write the change to `[dial-out]`.
:::

Stuck or finished? Open the
[homework solutions page](19-outbound-routes-solutions.html).
