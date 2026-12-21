# 14. Log files

"Yesterday at half past two I called the store and nobody answered."
You did not have the console open yesterday. Asterisk writes the same
information to files, if you tell it to. In this chapter you decide what
goes into which file, keep the files from filling the disk, and search
them.

## What Asterisk can write

Every message has a level:

| Level | Contents |
|---|---|
| `error` | Something does not work. |
| `warning` | Something is probably wrong. |
| `notice` | Something worth knowing, for example a refused login. |
| `verbose` | Each step of each call. |
| `dtmf` | Each key that a caller presses. |
| `security` | Every login, successful or not. |
| `debug` | Details for developers. Very large. |

After the installation, only notices, warnings and errors are written, to
`/var/log/asterisk/messages.log`. They say nothing about calls that went
wrong quietly, and nothing about successful logins.

## Three files

`exercises/14/logger.conf`:

```ini
[general]
dateformat=%F %T
appendhostname=no

[logfiles]
; The console you open with "asterisk -r".
console => notice,warning,error

; Problems only. Short enough to read from start to end.
messages.log => notice,warning,error

; Every dialplan step of every call, plus the keys callers press.
full.log => notice,warning,error,verbose(3),dtmf

; Logins and refused requests. Kept in its own file for Chapter 32.
security.log => security
```

Each line under `[logfiles]` is a file name and the levels that go into
it. `verbose(3)` means verbose messages up to level 3, the same as `-vvv`
on the console.

- `messages.log` is short. Read it when something does not work.
- `full.log` has everything about every call. Search it, do not read it.
- `security.log` records who logged in and who was refused. Chapter 32
  uses it to lock out attackers.

Install it and reload the logger:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/14/logger.conf /etc/asterisk/
sudo asterisk -rx "logger reload"
sudo asterisk -rx "logger show channels"
```

The last command lists the files and their levels. Make a call, then look:

```bash
sudo tail /var/log/asterisk/full.log
```

::: warn
`full.log` contains who called whom, at what time, and every key that was
pressed, including PINs. Let only the people who need it read it. Remove
`dtmf` from the line when you do not need it any more.
:::

## Do not fill the disk

`full.log` grows with every call. `logrotate` starts a new file every day
and deletes the old ones. The package came with a rule that keeps four
weeks, one file per week. Replace it with one that rotates daily:

```ini
/var/log/asterisk/*.log /var/log/asterisk/*_log {
	su asterisk asterisk
	daily
	rotate 30
	missingok
	notifempty
	compress
	delaycompress
	dateext
	sharedscripts
	postrotate
		/usr/sbin/asterisk -rx 'logger reload' > /dev/null 2>&1 || true
	endscript
}
```

After renaming the files, it tells Asterisk to open new ones. Otherwise
Asterisk would keep writing to the old file.

```bash
sudo install -m 644 exercises/14/asterisk.logrotate /etc/logrotate.d/asterisk
sudo logrotate --force /etc/logrotate.d/asterisk
ls /var/log/asterisk
```

You should see `full.log` and, next to it, one with a date. `install -m
644` is important: `logrotate` ignores rules that everybody may write to.

How long you may keep such data, or have to, depends on the law and on
your organisation. Find out before you set `rotate`.

## Read a line

    [2026-12-12 08:24:39] VERBOSE[7600][C-00000003] pbx.c: Executing [s@dial-out:3] ...

| Part | Meaning |
|---|---|
| `2026-12-12 08:24:39` | Date and time. |
| `VERBOSE` | The level. |
| `7600` | The number of the thread. Not needed here. |
| `C-00000003` | The **call**. All lines of one call have the same number. |
| `pbx.c` | The part of Asterisk that wrote the line. |

The call number is what makes the file useful. When several calls run at
the same time, their lines are mixed. One `grep` separates them again.

## Find one call

`exercises/14/sample-full.log` is from a server on which the dialplan of
this book is complete, so some contexts in it are new to you. Somebody
says: "I called a number outside at 08:24 and got a busy tone. My
extension is 5502."

First find a line of the call:

```bash
grep 5502 exercises/14/sample-full.log | head -n 1
```

Output:

    [2026-12-12 08:24:39] VERBOSE[7600][C-00000003] pbx.c: Executing [s@dial-out:1]
    NoOp("PJSIP/102-00000003", "Outside call from 5502 to 02100009999") in new stack

Then take the whole call:

```bash
grep C-00000003 exercises/14/sample-full.log
```

Near the end it says:

    app_dial.c: Called PJSIP/02100009999@provider
    app_dial.c: Everyone is busy/congested at this time (1:1/0/0)

Our server sent the call to the provider, and the answer was "busy". The
number called was busy. The phone system did what it should.

This is why the dialplans in this book start with a `NoOp` that contains
the caller and the number: it is the line you search for later.

## Follow a file

```bash
sudo tail -f /var/log/asterisk/full.log | grep --line-buffered 5503
```

shows new lines that contain 5503 while they are written. Ctrl+C stops
it.

::: try-this
Let somebody call you while you watch `full.log`. Can you tell from the
file alone who hung up first?
:::

## More on this chapter

One page goes deeper, with more examples and homework:

- [14a Five complaints and one log](14a-complaints-and-the-log.html)

## Homework

Use `exercises/14/sample-full.log`.

::: homework
### Problem 1 — How many calls?

How many different calls are in the file? `grep -o` prints only the part
that matches.

### Problem 2 — Refused

Which calls were refused by the dialplan? Find the caller and the number
for each.

### Problem 3 — What did the customer do?

One call came from outside. From which number? What did the caller hear
first, and when?

### Challenge — A table of calls

Print one line for each call with the time and the first thing it did. The
first step of every call has priority 1 in a context for phones or for the
provider.
:::

Stuck or finished? Open the
[homework solutions page](14-log-files-solutions.html).
