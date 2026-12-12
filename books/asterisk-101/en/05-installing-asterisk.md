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

    $ sudo apt update
    $ sudo apt install asterisk
    $ systemctl status asterisk

The output should contain two things:

    Loaded: loaded (/usr/lib/systemd/system/asterisk.service; enabled; preset: enabled)
    Active: active (running) since ...

`enabled` means it starts with the server. `active (running)` means it
runs now. Press `q` to leave the status screen.

Ask Asterisk itself for its version:

    $ sudo asterisk -rx "core show version"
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

    $ sudo cp -a /etc/asterisk /etc/asterisk.original

When you want to read about an option, look in the original:

    $ sudo less /etc/asterisk.original/pjsip.conf

## Room for your own files

From Chapter 9 on, the configuration is split into small files in two
directories. Create them now:

    $ sudo install -d -o asterisk -g asterisk -m 750 /etc/asterisk/pjsip.d
    $ sudo install -d -o asterisk -g asterisk -m 750 /etc/asterisk/extensions.d

`install -d` creates a directory with the owner and permissions you give
it. Asterisk runs as the user `asterisk` and must be able to read the
files. Nobody else should, because they contain passwords.

In the next chapters you will copy files from your home directory to
`/etc/asterisk` again and again, always with the same owner and
permissions:

    $ sudo install -o asterisk -g asterisk -m 640 FILE /etc/asterisk/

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
| `status` shows `failed` | Read the reason: `journalctl -u asterisk -n 50`. |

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
