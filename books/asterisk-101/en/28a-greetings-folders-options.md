# 28a. Greetings, folders and options

Chapter 28 gives every phone a mailbox. This page looks inside: which greeting
a caller hears, what the keys do, how one message reaches several people, and
how a PIN is stored. To try things without disturbing your colleagues, you get
a practice mailbox.

## The practice mailbox

`exercises/28/practice/28a-voicemail.conf` has a voicemail context of its own:

```ini
[practice]
; number = PIN,name,e-mail,pager,options
4280 = CHANGE-ME,Practice,,,saycid=yes|sayduration=yes|saydurationm=1|maxsecs=60|operator=yes|exitcontext=vm-exit
```

The fifth field has options for this mailbox only, with `|` between them. They
replace the values from `[general]`. Choose a PIN, then install both files:

    $ nano exercises/28/practice/28a-voicemail.conf
    $ sudo install -o asterisk -g asterisk -m 640 exercises/28/practice/28a-voicemail.conf /etc/asterisk/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/28/practice/28a-numbers.conf /etc/asterisk/extensions.d/
    $ sudo nano /etc/asterisk/voicemail.conf

Add one line at the end of `voicemail.conf`:

    #include "28a-voicemail.conf"

Then reload:

    $ sudo asterisk -rx "voicemail reload"
    $ sudo asterisk -rx "dialplan reload"

4280 leaves a message there, 4281 opens it.

## Which greeting?

In the mailbox, 0 leads to the options:

| Key | Records | File |
|---|---|---|
| 1 | the greeting for "does not answer" | `unavail.wav` |
| 2 | the greeting for "is on the phone" | `busy.wav` |
| 3 | only your name | `greet.wav` |
| 4 | a temporary greeting | `temp.wav` |
| 5 | (changes the PIN) | |

The files are in the directory of the mailbox, for example
`/var/spool/asterisk/voicemail/practice/4280/`. Asterisk takes the first one
that exists:

1. `temp.wav`, always, even for a busy line.
2. `unavail.wav` with the option `u`, or `busy.wav` with `b`.
3. `greet.wav`, followed by "is unavailable".
4. No file: "The person at extension 4 2 8 0 is unavailable".

With `temp.wav` in place, and after it was deleted:

    -- <PJSIP/103-...> Playing '.../practice/4280/temp.slin' (language 'en')
    -- <PJSIP/103-...> Playing '.../practice/4280/greet.slin' (language 'en')

The temporary greeting is made for a holiday. "I am back on Monday" does not
destroy your normal greeting. After the holiday, delete it with 0 and 4, or it
will still play at Christmas.

After each greeting, Asterisk adds its own instructions ("Please leave your
message after the tone"). If your greeting already says that, use the
option `s` of `VoiceMail` to leave them out, as in `VoiceMail(4280@practice,us)`.

## The keys while listening

| Key | What it does |
|---|---|
| 1 | play the first message |
| 4, 5, 6 | previous message, repeat, next message |
| 7 | delete, or bring back |
| 8 | send it to another mailbox |
| 9 | save it in a folder |
| 2 | change the folder |
| 3 | more: reply, call back, time and number |
| `*`, `#` | help, leave |

Deleted messages disappear only when you leave the mailbox. Until then, 7
brings them back.

New messages are in the folder `INBOX`. Once you have heard them, they move to
`Old` when you leave. Key 9 asks for another folder. In our test, message 1
was saved with 9 and 1. It was then on the server in

    /var/spool/asterisk/voicemail/practice/4280/Work/msg0000.wav

| Number | 0 | 1 | 2 | 3 | 4 |
|---|---|---|---|---|---|
| Folder | `INBOX` | `Old` | `Work` | `Family` | `Friends` |

`maxmsg=100` counts for each folder. When `INBOX` is full, callers hear that
the mailbox is full, so it must be emptied from time to time.

`saycid=yes` reads the number of the caller before the message. This is
useful when the sound is so bad that nobody understands the spoken one.

## A way out

Some callers do not want to talk to a machine. With `operator=yes`, 0 takes
them away from the greeting, and `*` is for the owner of the mailbox. Asterisk
looks for two extensions, `o` and `a`, in the context named by `exitcontext`:

```ini
[vm-exit]
exten = o,1,Goto(internal,5501,1)
exten = a,1,VoiceMailMain(4280@practice)
    same = n,Hangup()
```

`o` is *operator*, `a` is *administrator*. So the owner can call their own
number from outside, press `*` during the greeting, and listen to the
messages after the PIN. Mention the 0 in your greeting. Nobody guesses it.

## More ways in

`28a-numbers.conf` has four more numbers:

```ini
exten = _4282550[1-4],1,Answer()
    same = n,VoiceMail(${EXTEN:4}@office,u)
    same = n,Hangup()

exten = 4283,1,Answer()
    same = n,VoiceMail(5501@office&5502@office&5503@office&5504@office,s)
    same = n,Hangup()
```

- **42825502** leaves a message for 5502 without ringing the phone. It is the
  polite way at seven in the morning.
- **4283** records once and puts a copy into four mailboxes:

      NOTICE[5943][C-0000007d] app_voicemail.c: Copying message from 5501@office to 5502@office

- **4284** says how many new messages the caller has, without a PIN. It reads
  the number with `VM_INFO(5503@office,count,INBOX)`. Other values than
  `count` are `exists`, `email`, `fullname`, `pager`, `password`, `locale`
  and `tz`.
- **4285** opens the own mailbox like 71, and writes a line into the log when
  somebody does not know the PIN.

Why is 4285 necessary? Asterisk reports a wrong PIN only as a detail message
for the console. `messages.log` contains nothing:

```ini
[my-mailbox]
exten = s,1,Answer()
    same = n,Wait(1)
    same = n,Set(WHO=${CALLERID(num)})
    same = n,VMAuthenticate(${WHO}@office)
    same = n,Set(PIN_OK=yes)
    same = n,VoiceMailMain(${WHO}@office,s)
    same = n,Hangup()
exten = h,1,ExecIf($["${PIN_OK}" != "yes"]?Log(WARNING,No valid PIN for mailbox ${WHO}))
```

`VMAuthenticate` asks for the PIN and hangs up after three wrong attempts.
Only then may `VoiceMailMain` have the `s`, which skips the question. `h` runs
at the end of every call ([19b](19b-limits-and-second-provider.html)):

    WARNING[6042][C-00000080] Ext. h: No valid PIN for mailbox 5503

The line also appears when somebody hangs up without trying. If it works for
you, change 71 in the same way.

## Where the PIN is

When a user changes the PIN with 0 and 5, Asterisk writes the new one into
`voicemail.conf`. The whole file is written again. Compare before and after:

    maxmsg=100                           maxmsg = 100
    5503 = 482915,Store                  5503 = 739162,Store

From this follow three things:

- `asterisk` must be able to write this file.
- If you install your copy from `exercises/` again, **all changed PINs are
  gone**. Edit the file on the server, or save the PINs somewhere else.
- The PINs are readable for everybody who can read the file or its backup.

Two settings in `[general]` help:

    minpassword=6
    passwordlocation=spooldir

With the first, a new PIN with fewer than six digits is refused. With the
second, each new PIN goes into a file of its own, `secret.conf` in the
directory of the mailbox, and `voicemail.conf` stays as you wrote it. The old
PIN there no longer works. Both PINs are still stored without encryption.

::: warn
When a new PIN is refused, or typed differently the second time, Asterisk
writes it into `messages.log`: `Password mismatch for user 4280 (1234 !=
739162)`. Wrong PINs at the login appear in a log with detail messages too.
Nobody should read these files who may not know the PINs.
:::

::: try-this
Record a temporary greeting in 4281 and call 4280. Then look into the
directory of the mailbox with `sudo ls`. Delete the greeting and call again.
:::

## Clean up

The [Part 6 project](project-05-support-desk.html) has its own menu, queue and
mailbox. Before you start it, remove the practice files of this part:

    $ sudo sh -c 'rm -f /etc/asterisk/extensions.d/26?-*.conf /etc/asterisk/extensions.d/27?-*.conf /etc/asterisk/extensions.d/28?-*.conf'
    $ sudo sh -c 'rm -f /etc/asterisk/extensions.d/hw26*.conf /etc/asterisk/extensions.d/hw27*.conf /etc/asterisk/extensions.d/hw28*.conf'
    $ sudo rm -f /etc/asterisk/26a-queues.conf /etc/asterisk/26b-queues.conf /etc/asterisk/28a-voicemail.conf

Delete the two lines with `#include` at the end of `queues.conf` and
`voicemail.conf` as well. Then run `core reload`.

## Homework

::: homework
### Problem 1 — What do they hear?

A mailbox has the files `busy.wav` and `greet.wav`. What does a caller hear
when the person

1. is on the phone,
2. does not answer,
3. does not answer, and `temp.wav` exists,
4. does not answer, and the dialplan uses `VoiceMail(...,s)`?

### Problem 2 — Only if there is something

3285 opens the caller's own mailbox, but only when there are new messages. If
there are none, it says so and hangs up.
`exercises/28/homework/28a-02-only-new.conf`.

### Challenge — The morning round

3286 goes through the mailboxes 5501 to 5504. For each one with new messages,
it says the number and how many there are. It says nothing about the others.
:::

Stuck or finished? Open the
[homework solutions page](28a-greetings-folders-options-solutions.html).
