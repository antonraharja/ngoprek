# 08. The Asterisk console

You have used the console to watch calls. It can do more: show who is
connected, which calls are running, explain every application, and
change how much it tells you.

## Two ways in

```bash
sudo asterisk -rvvv
```

opens the console and stays there until you type `exit`.

```bash
sudo asterisk -rx "pjsip show contacts"
```

runs one command and returns. This is the form for scripts and for a
quick look. Inside the console you type only the part between the quotes.

`-r` means *connect to the Asterisk that is already running*. `-x` means
*execute this command*. Each `v` after `-r` asks for more detail.

::: note
Leaving the console does not stop Asterisk. The command that does is
`core stop now`. You do not need it: use `systemctl`.
:::

## The keys

- **Tab** completes a command. Pressed twice, it lists what could follow.
  Type `pjsip show ` and press Tab twice.
- **Up arrow** brings back earlier commands.
- `help pjsip show` lists the commands that start with these words, with
  a short explanation.
- `!` runs a command of the Linux shell, for example `!ls /etc/asterisk`.

## What is connected?

| Command | What it shows |
|---|---|
| `pjsip show endpoints` | Every account, and whether a phone is connected. |
| `pjsip show contacts` | The address of each connected phone. |
| `pjsip show endpoint 101` | Every setting of one account. |
| `pjsip show registrations` | The accounts this server has at other servers (Chapter 18). |

`pjsip show endpoint 101` prints more than a hundred settings. Most of
them you never wrote: they are the defaults. If a phone does not behave
the way `pjsip.conf` says, compare the file with this output. It shows
what Asterisk *uses*, not what you think you typed.

## What is going on right now?

While 101 is talking to 102:

```bash
sudo asterisk -rx "core show channels"
```

Output:

    Channel              Location             State   Application(Data)
    PJSIP/102-00000003   (None)               Up      AppDial((Outgoing Line))
    PJSIP/101-00000002   102@office:1         Up      Dial(PJSIP/102,20)
    2 active channels
    1 active call
    2 calls processed

One call, two channels. `Location` shows which line of the dialplan a
channel is at: 101 is still in step 1, the `Dial`. 102 was called, so it
is in no extension at all.

`core show channel PJSIP/101-00000002` shows everything about one channel.
`channel request hangup PJSIP/101-00000002` ends it. Use Tab for the long
names.

::: try-this
Call 1000 and type `core show channels` quickly while the message is
playing. How many channels do you see, and why?
:::

## What does it read from my files?

```bash
sudo asterisk -rx "dialplan show store"
```

Output:

    [ Context 'store' created by 'pbx_config' ]
      '101' =>          1. Dial(PJSIP/101,20)              [extensions.conf:27]
                        2. Hangup()                        [extensions.conf:28]

    -= 1 extension (2 priorities) in 1 context. =-

The right column tells you the file and the line. With many files, this
is the fastest way to find where something comes from.

## Built-in manual

Asterisk contains a description of everything you can write in the
dialplan:

| Command | What it explains |
|---|---|
| `core show applications` | A list of all applications. |
| `core show application Playback` | One application, such as `Playback` or `Dial`. |
| `core show functions` | A list of all functions, such as `CALLERID`. |
| `core show function CALLERID` | One function. |
| `config show help res_pjsip endpoint` | All settings of an endpoint in `pjsip.conf`. |

```bash
sudo asterisk -rx "core show application Playback"
```

Output:

    ...
    [Synopsis]
    Play a file.
    ...
    [Syntax]
    Playback(filename[&filename2[&...]][,options])

Square brackets mean *optional*. So `Playback` needs one file name, can
play several in a row when they are joined with `&`, and takes options
after a comma. The description always matches your version. Pages on the
internet often do not.

## More or less output

The **verbose** level decides how much the console says about calls:

Input:

```text
core set verbose 3
core set verbose 0
```

Level 3 shows every step of every call and is what this book uses. On a
busy server, set it to 0 when you are done. Besides verbose messages there
are *notices*, *warnings* and *errors*. These appear at any level.

## Reload

| You changed | Command |
|---|---|
| `extensions.conf` and the files it includes | `dialplan reload` |
| `pjsip.conf` and the files it includes | `pjsip reload` |
| another file | `module reload NAME`, for example `module reload app_queue` |
| ports and transports | `core restart now` |
| nothing, but you want to restart after the last call has ended | `core restart when convenient` |

Reload after every change. A typing mistake produces a warning at that
moment, and you still know what you changed. But `asterisk -rx` does not show
the warning: it may say `reloaded successfully` while half of the phones are
gone. So keep a console open in a second window, or look after each reload:

```bash
sudo tail /var/log/asterisk/messages.log
```

## Homework

::: homework
### Problem 1 — Three questions

Answer these with console commands:

1. Which address does phone 101 use right now?
2. Which codecs is phone 102 allowed to use?
3. How many calls has Asterisk handled since it was started, and when was
   that?

### Problem 2 — Read the manual

Use `core show application` to find out:

1. What is the difference between `Wait` and `WaitExten`?
2. How do you make `Dial` play hold music to the caller instead of the
   ringing tone?

### Challenge — A small monitor

Write one line for the Linux shell that shows the number of active calls
every two seconds. `watch` repeats a command, `grep` picks a line.
:::

Stuck or finished? Open the
[homework solutions page](08-asterisk-console-solutions.html).
