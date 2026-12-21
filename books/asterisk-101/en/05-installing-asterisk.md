# 05. Installing Asterisk

Ubuntu 26.04 includes Asterisk 22, so installing it takes one command. In
this chapter you install it, find its files, and put them in order for
the rest of the book.

## Versions

Asterisk releases a new major version every year. Every second one is an
**LTS** release (long-term support). Asterisk 22 is an LTS release: it
receives bug fixes until October 2028 and security fixes for one more
year. For a phone system that should run for years, choose an LTS
release.

The version in Ubuntu is not the newest version 22 there is, but Ubuntu
tests it together with the rest of the system and `apt upgrade` updates
it. The package is in the part of Ubuntu named *universe*. The community looks
after it, so security fixes may come later than for the rest of the system.
Chapter 30 comes back to this. Older books compile Asterisk from source code. That is only needed if
you want a newer version or a part that the package leaves out.

## Install

```bash
sudo apt update
sudo apt install asterisk
systemctl status asterisk
```

The output should contain two things:

    Loaded: loaded (/usr/lib/systemd/system/asterisk.service; enabled; preset: enabled)
    Active: active (running) since ...

`enabled` means it starts with the server. `active (running)` means it
runs now. Press `q` to leave the status screen.

Ask Asterisk itself for its version:

```bash
sudo asterisk -rx "core show version"
```

Output:

    Asterisk 22.5.2~dfsg+~cs6.15.60671435-1 built by nobody @ buildd.debian.org ...

`asterisk -rx "..."` sends one command to the running Asterisk and prints
the answer. You will use it all the time.

## What is where

The package created a user called `asterisk`. The program runs as that
user, not as root, so that a security hole in Asterisk does not give
somebody the whole server.

| Path | Contents |
|---|---|
| `/etc/asterisk` | about 100 configuration files |
| `/var/log/asterisk/messages.log` | warnings and errors |
| `/var/lib/asterisk` | data, for example your own recordings |
| `/var/spool/asterisk` | voicemail and recorded calls |
| `/usr/share/asterisk/sounds/en` | the spoken messages |

Two files do most of the work:

- **`pjsip.conf`** describes the phones and the connections to other
  servers.
- **`extensions.conf`** is the dialplan.

## Keep a copy of the originals

The installed configuration files are full of examples and explanations.
You will replace some of them, so copy the directory first:

```bash
sudo cp -a /etc/asterisk /etc/asterisk.original
```

When you want to read about an option, look in the original:

```bash
sudo less /etc/asterisk.original/pjsip.conf
```

## Room for your own files

From Chapter 9 on, the configuration is split into small files in two
directories. Create them now:

```bash
sudo install -d -o asterisk -g asterisk -m 750 /etc/asterisk/pjsip.d
sudo install -d -o asterisk -g asterisk -m 750 /etc/asterisk/extensions.d
```

`install -d` creates a directory with the owner and permissions you give
it. Asterisk runs as the user `asterisk` and must be able to read the
files. Nobody else should, because they contain passwords.

In the next chapters you will copy files from your home directory to
`/etc/asterisk` again and again, always with the same owner and
permissions:

```bash
sudo install -o asterisk -g asterisk -m 640 FILE /etc/asterisk/
```

## How a file is written

All files in `/etc/asterisk` have the same form:

    ; a comment
    [section]
    name=value
    name=value

A section starts with a name in square brackets and ends where the next
one starts. A semicolon starts a comment. The lines `name = value` and
`name=value` mean the same.

After you change a file, Asterisk has to read it again. It does not
notice the change by itself. There are three ways:

| Command | What it does | Ends calls? |
|---|---|---|
| `dialplan reload` | Reads the dialplan. | no |
| `pjsip reload` | Reads the phones and trunks. | no |
| `core restart now` | Starts Asterisk again. | yes |

Some settings, such as network ports, are only read at the start.

## "Reloaded" does not mean "accepted"

Try this now, while no phone depends on it.
`exercises/05/practice/extensions.conf` is a dialplan with one number:

```ini
[test]
exten = 4051,1,Answer()
    same = n,Hangup()
```

Install it, load it, and look at what Asterisk has read:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/05/practice/extensions.conf /etc/asterisk/
sudo asterisk -rx "dialplan reload"
```

Output:

    Dialplan reloaded.

```bash
sudo asterisk -rx "dialplan show test"
```

Output:

    [ Context 'test' created by 'pbx_config' ]
      '4051' =>         1. Answer()                                   [extensions.conf:5]
                        2. Hangup()                                   [extensions.conf:6]
    -= 1 extension (2 priorities) in 1 context. =-

`extensions.conf:5` is the file and the line. Chapters 6 and 7 explain what the
lines do, and Chapter 6 replaces this file.

Now add a second number to the file in your home directory with `nano`:

    exten = 4052,1,Answer()
        same = n,Hangup()

Copy it, but "forget" the owner:

```bash
sudo install -m 640 exercises/05/practice/extensions.conf /etc/asterisk/
sudo asterisk -rx "dialplan reload"
```

Output:

    Dialplan reloaded.

It looks the same as before. But `dialplan show test` still lists only 4051. The
file now belongs to `root`, Asterisk may not read it, and goes on with the
old dialplan. It writes no message about this, not even in the log. After the
next restart it has no old dialplan to fall back on, and the command itself is
gone:

    No such command 'dialplan reload' (type 'core show help dialplan reload' for other possible commands)

Repeat the `install` line with `-o asterisk -g asterisk`, and
restart Asterisk if you restarted it before.

We made other mistakes in the same file. Each time the answer was
`Dialplan reloaded.`:

| The mistake | `messages.log` | What Asterisk uses |
|---|---|---|
| The owner is `root` | nothing | the old dialplan |
| `[test` without the closing bracket | `parse error: no closing ']', line 4 of ...` | the old dialplan |
| `same n,Hangup()` without `=` | `No '=' (equal sign) in line 6 of ...` | the new one without this line |
| `Hangupp()` | nothing | the new one. The mistake shows up when somebody calls. |

So make a habit of three steps: copy, reload, and **look**.

```bash
sudo asterisk -rx "dialplan show test"
sudo tail -n 5 /var/log/asterisk/messages.log
```

For phones, the second step is `pjsip reload` and the third
`pjsip show endpoints`. There, an unreadable file does leave a message:
`Unable to load config file 'pjsip.conf'`.

::: note
Do not be alarmed by the log of a fresh installation. With the original
files, our server wrote about 50 warnings and errors at its first start,
for example about databases and cards that do not exist. Look at the *last* lines
after a change, not at all of them.
:::

::: try-this
Count the configuration files with `ls /etc/asterisk | wc -l`. Then open
two whose names you do not understand, and find out what they are for
from the comments at the top.
:::

## When it does not work

| What you see | What to do |
|---|---|
| `Unable to locate package asterisk` | Run `sudo apt update` first. If it stays, the *universe* repository is off: `sudo add-apt-repository universe`. |
| `Unable to connect to remote asterisk (does /var/run/asterisk/asterisk.ctl exist?)` | Asterisk is not running, or you left out `sudo`. |
| `status` shows `failed` | Read the reason at the end of `/var/log/asterisk/messages.log`, for example `'modules.conf' invalid or missing`. `journalctl -u asterisk -n 50` only says that the program ended: Asterisk's own messages do not go there. |
| `No such command 'dialplan reload'` | At its start, Asterisk could not read `extensions.conf`. Check the owner, then `sudo systemctl restart asterisk`. |

## Homework

This chapter has no solutions page.

::: homework
### Problem 1 — Stop and start

Stop Asterisk, check its status, try `sudo asterisk -rx "core show
uptime"`, start it, and try again. Read the error message you get while
it is stopped. You will see it again some day.

### Problem 2 — After a restart

Restart the whole server with `sudo reboot`. Log in and check that
Asterisk is running without your help.

### Challenge — What is listening?

Find out on which network ports Asterisk waits for traffic:
`sudo ss -lntup | grep asterisk`. Keep the output. In Chapter 30 you will
close the ports you do not use, and compare.
:::

Continue with [Chapter 6](06-hello-friend.html).
