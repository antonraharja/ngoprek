# 28. Voicemail

Until now, a caller who reached nobody heard "nobody is available", and
that was the end. With voicemail, they can leave a message, and your phone
shows that there is one.

## Load only one voicemail module

The Ubuntu package contains two versions of the voicemail application: one
that stores messages in files, and one that stores them in a database.
Asterisk loads both, and they get in each other's way. Sometimes the
result is that neither works, with a puzzling message during a call:

    WARNING: ... No application 'VoiceMail' for extension (ring-phone, s, 6)

Keep the first one. Open `/etc/asterisk/modules.conf` and add this line
below `[modules]`:

    noload = app_voicemail_odbc.so

Then restart and check that the application exists:

```bash
sudo asterisk -rx "core restart now"
sudo asterisk -rx "core show application VoiceMail"
```

## Mailboxes

`exercises/28/voicemail.conf`:

```ini
[general]
format=wav
maxmsg=100
maxsecs=180
minsecs=3
maxlogins=3
attach=no

; mailbox = PIN,name
[office]
5501 = CHANGE-ME,Front Desk
5502 = CHANGE-ME,Office Two
5503 = CHANGE-ME,Store
5504 = CHANGE-ME,Warehouse
```

- `[office]` is a **voicemail context**, a group of mailboxes. It has
  nothing to do with the context `office` in the dialplan.
- Each line is a mailbox: number, PIN, name.
- `minsecs=3`: shorter messages are deleted. Most of them are people who
  hang up after the beep.
- `maxsecs=180`: three minutes at most. `maxmsg=100`: at most a hundred
  messages in a folder.

Replace every `CHANGE-ME` with a PIN of digits, at least six.

::: warn
A mailbox with the PIN 1234 or with its own number as the PIN is an open
door. Attackers listen to messages, and in badly configured systems they
make calls from the mailbox. Asterisk does not stop you from choosing a
bad PIN.
:::

## Into the mailbox

The subroutine from Chapter 13 gets a better ending,
`exercises/28/extensions.d/internal.conf`:

```ini
; Phone 101 has mailbox 5501, phone 102 has mailbox 5502, and so on.
[ring-phone]
exten = s,1,Dial(PJSIP/${ARG1},${ARG2})
    same = n,Set(BOX=55${ARG1:1})
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,VoiceMail(${BOX}@office,u)
    same = n,Return()
    same = n(busy),VoiceMail(${BOX}@office,b)
    same = n,Return()
```

`${ARG1}` is the phone, for example 102. `55${ARG1:1}` makes 5502 from it,
the mailbox. `VoiceMail(5502@office,u)` plays a greeting and records:

| Option | The caller hears |
|---|---|
| `u` | "... is unavailable" |
| `b` | "... is on the phone" |
| `s` | no instructions, only the beep |

With 102 busy:

    -- Executing [s@ring-phone:6] VoiceMail("PJSIP/101-0000000b", "5502@office,b") in new stack
    -- <PJSIP/101-0000000b> Playing 'vm-theperson.gsm' (language 'en')
    ...
    -- <PJSIP/101-0000000b> Playing 'vm-isonphone.gsm' (language 'en')
    -- <PJSIP/101-0000000b> Playing 'vm-intro.gsm' (language 'en')
    -- <PJSIP/101-0000000b> Playing 'beep.gsm' (language 'en')
    -- Recording the message

5500 uses the same subroutine, so the office number has voicemail too. Its
messages go to the mailbox of the front desk.

## Listen

`exercises/28/extensions.d/voicemail.conf`:

```ini
[voicemail]
; 71: the caller's own mailbox. Asks only for the PIN.
exten = 71,1,Answer()
    same = n,Wait(1)
    same = n,VoiceMailMain(${CALLERID(num)}@office)
    same = n,Hangup()

; 72: any mailbox. Asks for the mailbox number and the PIN.
exten = 72,1,Answer()
    same = n,Wait(1)
    same = n,VoiceMailMain(@office)
    same = n,Hangup()
```

71 opens the mailbox that belongs to the phone and only asks for the PIN.
72 asks for the mailbox number first, for people who are at a different
desk. Both always ask for the PIN. In the mailbox, 1 plays the messages, 7
deletes, and 0 leads to the options, where you record your own greeting and
change the PIN. `*` is the help.

The two numbers have a context of their own, because the warehouse may not
use `[services]` but has a mailbox too. Add this line to all three groups in
`/etc/asterisk/extensions.d/phones.conf`, above `include = invalid`:

    include = voicemail

## The lamp on the phone

The phone should show that there is a message. The endpoint needs to know
its mailbox. `exercises/28/pjsip.d/phones.conf` is the file from Chapter 11
with three more lines for each phone:

```ini
[101](phone)
context=office
auth=101
aors=101
callerid="Front Desk" <5501>
accountcode=5501
mailboxes=5501@office
moh_suggest=company
```

`mailboxes` is for the lamp, `accountcode` is from Chapter 21, and
`moh_suggest` from Chapter 23. When a message arrives, Asterisk sends a
`NOTIFY` to the phone.

## Install it

::: warn
`phones.conf` and `internal.conf` replace the files you have. If you added
something there since Chapter 13, such as the pickup groups from Chapter 25
or your own prompts and hold music, put it into the new files as well.
:::

```bash
nano exercises/28/voicemail.conf
```

```bash
nano exercises/28/pjsip.d/phones.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/28/voicemail.conf /etc/asterisk/
sudo install -o asterisk -g asterisk -m 640 exercises/28/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo install -o asterisk -g asterisk -m 640 exercises/28/pjsip.d/phones.conf /etc/asterisk/pjsip.d/
sudo asterisk -rx "core reload"
```

Leave a message for 5502 and look at the server:

```bash
sudo asterisk -rx "voicemail show users"
```

Output:

    Context    Mbox  User                      Zone       NewMsg
    office     5501  Front Desk                                0
    office     5502  Office Two                                1
    office     5503  Store                                     0
    office     5504  Warehouse                                 0

The messages are ordinary files:

```bash
sudo ls /var/spool/asterisk/voicemail/office/5502/INBOX
```

Output:

    msg0000.txt  msg0000.wav

The text file contains the caller and the time, the other one the sound.
Add this directory to your backup from the
[Part 2 project](project-01-config-backup.html).

::: try-this
Leave a message of two seconds, then one of five. How many are in the
mailbox? Which setting decides that?
:::

## By e-mail

Asterisk can send each message as an e-mail with the sound attached. It
needs an address for the mailbox and a program on the server that sends
mail:

    5502 = PIN,Office Two,office.two@example.com

with `attach=yes` in `[general]`. Setting up a mail server that other mail
servers trust is a subject of its own and not part of this book. The usual
way is a small program such as `msmtp` that passes the mail on to the
mail account of your company.

## More on this chapter

One page goes deeper, with more examples and homework:

- [28a Greetings, folders and options](28a-greetings-folders-options.html)

## Homework

::: homework
### Problem 1 — Follow the path

103 calls 5504, and the warehouse does not answer. Write down every context
and every step until the recording starts. Which mailbox is it, and how
was its number calculated?

### Problem 2 — A mailbox for everybody

Mailbox 5500 belongs to the whole office. 3282 leaves a message there
without ringing any phone, 3283 listens to it.
`exercises/28/homework/01-shared-mailbox.conf`.

### Challenge — Forwarded to a colleague

5502 has forwarded their calls to 5503, and the store does not answer. In
whose mailbox does the message land? Is that what the caller expects?
Change the dialplan so that it lands in the mailbox of the number that was
dialled.
:::

Stuck or finished? Open the
[homework solutions page](28-voicemail-solutions.html).
