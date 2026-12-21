# 12. A structured dialplan

So far, each context contains its own extensions. If the office and the
store can both use the echo test, it has to be written twice. In this
chapter you write every extension once and then choose, for each group of
phones, which parts it may use.

## include

A context can include another one:

    [office]
    include = internal
    include = services
    include = invalid

A phone in `office` can dial everything in `[internal]`, `[services]` and
`[invalid]`. Do not confuse this with `#include`: that one reads a
**file**, `include =` adds a **context**.

## Two kinds of contexts

Keep them apart:

- **Contexts with extensions** do something: `[internal]` rings phones,
  `[services]` holds the echo test and the clock. No phone is placed in
  them directly.
- **Contexts for phones** hold nothing but includes: `[office]`,
  `[store]`, `[warehouse]`. They answer the question "who may dial what?"

`exercises/12/extensions.d/phones.conf` is the table from your office plan,
written for Asterisk:

```ini
[office]
include = internal
include = services
include = invalid

[store]
include = internal
include = services
include = invalid

[warehouse]
include = internal
include = invalid
```

The warehouse does not have `services`, so it cannot use 88. To allow it,
you add one line.

## The four files

| File | Context | Contents |
|---|---|---|
| `phones.conf` | `[office]`, `[store]`, `[warehouse]` | what each group may dial |
| `internal.conf` | `[internal]` | 5501 to 5504 |
| `services.conf` | `[services]` | 1000, 77, 78, 86, 88, 89 |
| `invalid.conf` | `[invalid]` | every other number with two or more digits |

New in `services.conf`: 88 tells the time, and 77 records a message which
78 plays back:

```ini
exten = 77,1,Answer()
    same = n,Wait(1)
    same = n,Playback(vm-rec-temp)
    same = n,Record(recordings/temp-${CALLERID(num)}.wav,3,30,k)
    same = n,Wait(1)
    same = n,Playback(recordings/temp-${CALLERID(num)})
    same = n,Hangup()

exten = 78,1,Answer()
    same = n,Wait(1)
    same = n,Playback(recordings/temp-${CALLERID(num)})
    same = n,Hangup()
```

`Record` stops after 3 seconds of silence or after 30 seconds, or when the
caller presses `#`. The option `k` keeps the recording if the caller just
hangs up. The name contains the number of the caller, so each phone has
its own file.

The directory `recordings/` belongs to the user `asterisk` and is the
place for your own sound files. Chapter 22 returns to it.

## The last include

```ini
[invalid]
exten = _X.,1,NoOp(${CALLERID(num)} may not dial ${EXTEN}, or it does not exist)
    same = n,Playback(cannot-complete-as-dialed)
    same = n,Congestion(5)
    same = n,Hangup()
```

`_X.` matches any number with two or more digits. A caller who dials
something that does not exist hears a sentence instead of silence, and the
console tells you who tried what.

## The order of includes

Asterisk first looks for the number in the context itself. If it finds
nothing there, it goes through the includes **from top to bottom and takes
the first context that has a match**. Within one context, the most specific
pattern wins. Between includes, only the order counts.

That is why `invalid` must be last. It matches almost every number, so
nothing below it is ever reached.

Ask Asterisk in which order it looks:

```bash
sudo asterisk -rx "dialplan show 88@office"
```

Output:

    [ Included context 'services' created by 'pbx_config' ]
      '88' =>           1. Answer()                        [services.conf:74]
                        2. Wait(1)                         [services.conf:75]
                        3. SayUnixTime()                   [services.conf:76]
                        4. Hangup()                        [services.conf:77]

    [ Included context 'invalid' created by 'pbx_config' ]
      '_X.' =>          1. NoOp(${CALLERID(num)} may not dial ${EXTEN}, ...
    ...

The first match is the one that will run.

## Install it

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/12/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo rm /etc/asterisk/extensions.d/10-patterns.conf
sudo asterisk -rx "dialplan reload"
```

If homework or practice files from Chapters 9 and 10 are still there, remove
them too:

```bash
sudo sh -c 'cd /etc/asterisk/extensions.d && rm -f hw*.conf 09?-*.conf 10?-*.conf'
```

They add extensions to
`[office]` directly, which is the thing this chapter avoids. The
`sh -c '...'` is needed because of the `*`. Your own shell may not look into
this directory, so it cannot find the files. The shell started by `sudo` can.

Test it from the warehouse, phone 104. Dial 88:

    -- Executing [88@warehouse:1] NoOp("PJSIP/104-00000000", "5504 may not dial 88, or it does not exist") in new stack
    -- Executing [88@warehouse:2] Playback("PJSIP/104-00000000", "cannot-complete-as-dialed") in new stack

The console says `88@warehouse`, although the line is in `[invalid]`. The
call stays in the context of the phone. An include only lends its
extensions.

::: try-this
Dial 77, say your name, hang up, and dial 78. Then do the same from a
second phone. Do you hear the right voice on each?
:::

## Why this matters

Later chapters add contexts for outside calls: local, long-distance,
mobile, international. Each of them costs a different amount of money, and
each phone gets only the ones it needs. In older phone systems this is
called **class of service**. If somebody finds out the password of the
warehouse phone, they can call the warehouse's numbers and nothing else.

## More on this chapter

One page goes deeper, with more examples and homework:

- [12a Permission levels for a larger office](12a-permission-levels.html)

## Homework

::: homework
### Problem 1 — A phone in the lobby

Visitors may use the lobby phone. Write a context `[lobby]` that can call
5501 and 86, and nothing else. Every other number plays the "cannot be
completed" message. `exercises/12/homework/01-lobby.conf`.

### Problem 2 — Wrong order

A phone in `[meeting-room]` dials 88 and hears "cannot be completed". Why?
`exercises/12/homework/02-wrong-order.conf`.

### Challenge — A safer plan

Compare your office plan from the Part 1 project with the contexts of this
chapter. Write `phones.conf` for *your* groups. Are there two groups with
the same includes? Do you still need both?
:::

Stuck or finished? Open the
[homework solutions page](12-structured-dialplan-solutions.html).
