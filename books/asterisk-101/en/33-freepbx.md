# 33. FreePBX

You have written every line of your phone system yourself. Many companies
use **FreePBX** instead: a web interface that writes the Asterisk files
for you. This chapter explains what it does, when it is a good choice, and
how to read what it writes.

::: note
The commands in this chapter come from the instructions of the FreePBX
project, as of December 2026. They were not run for this book. Read the
current instructions at <https://www.freepbx.org> before you start.
:::

## What it is

FreePBX stores the settings in a database. When you click **Apply
Config**, it generates `pjsip.conf`, `extensions.conf` and the others from
them, and reloads Asterisk. The Asterisk below it is the same program you
know.

| In this book | In FreePBX |
|---|---|
| `[101]` with three sections | *Extensions* |
| `pjsip.d/provider.conf` | *Trunks* |
| `out-local`, `out-mobile` | *Outbound Routes*, with dial patterns |
| `incoming.conf` | *Inbound Routes* |
| `GotoIfTime` | *Time Conditions* and *Time Groups* |
| `ringgroups.conf` | *Ring Groups* |
| `queues.conf` | *Queues* |
| `ivr.conf` | *IVR* |
| 75XX | *System Recordings* |
| `confbridge.conf` | *Conferences* |

After this book, most pages explain themselves, because you know what
they are for.

## Should you use it?

| | Your own files | FreePBX |
|---|---|---|
| Changes by people who do not know Asterisk | difficult | easy |
| You understand every line | yes | no, several thousand lines are generated |
| Unusual wishes | no limits | within what the modules offer |
| History of changes | with Git, simple | backups |
| Attack surface | Asterisk and SSH | additionally a web server, PHP, a database |
| Updates | `apt upgrade` | `apt upgrade`, and the modules of FreePBX |

FreePBX is a good choice when several people change settings, or when you
hand over the system to a customer. Your own files are a good choice for a
small system that rarely changes, and for everything special.

Do not mix them. FreePBX overwrites files you edit by hand.

## Use a separate machine

FreePBX 17 is installed by a script that expects a **fresh Debian 12**
server on a 64-bit PC. It does not support Ubuntu, and it installs its own
Asterisk, web server and database. So do not run it on the server you have
built. Create a new virtual machine:

| Setting | Value |
|---|---|
| System | Debian 12, without a desktop |
| Memory | 4096 MB |
| Disk | 40 GB |
| Network | bridged adapter, a fixed address that is still free |

Debian 12 uses `/etc/network/interfaces` for the address, not netplan. Give
the server a full name with a domain during the installation, for example
`freepbx.example.com`. The script stops if there is none.

## Install

Log in as root on the new server. Download the script, **read it**, and
then run it:

    # wget https://github.com/FreePBX/sng_freepbx_debian_install/raw/master/sng_freepbx_debian_install.sh -O /tmp/sng_freepbx_debian_install.sh
    # less /tmp/sng_freepbx_debian_install.sh
    # bash /tmp/sng_freepbx_debian_install.sh

It adds package sources, installs Asterisk 22 and everything around it,
and takes from half an hour to an hour. Its log is in `/var/log/pbx/`.

::: warn
A script that runs as root can do anything. That is true for this one and
for every other you find. Look at what it downloads and from where, and run
it only on a machine that contains nothing else.
:::

Then open `http://` and the address of the server in a browser, and create
an administrator with a long password.

## The first steps

The order is the same as in this book:

1. *Extensions*: create two PJSIP extensions, connect two phones, call.
2. *Trunks*: one trunk of the type `pjsip`, with the data from your
   provider.
3. *Outbound Routes*: one for each kind of number. The *prefix* is the 9
   that is removed, the *match pattern* is the rest, such as `NXXXXX.`.
4. *Inbound Routes*: your number, and where the call goes.

Red **Apply Config** at the top means that a change is saved, and Asterisk
does not know it yet. Forgetting it is the most common mistake.

## Look below the surface

All your tools still work. FreePBX has no other Asterisk:

    # asterisk -rvvv
    # asterisk -rx "pjsip show endpoints"
    # asterisk -rx "dialplan show from-internal"

Calls from phones start in `from-internal`, and calls from trunks in
`from-trunk`. Most generated files have `_additional` in their names, but
not all, for example `pjsip.endpoint.conf`. What counts is the text at the
top, which says that you must not edit the file. Files that end with `_custom.conf`
are for your own additions and are not overwritten. An extension of your own
goes into `extensions_custom.conf`, in the context
`[from-internal-custom]`.

## Protect it

Chapter 30 applies twice, because there is a web interface:

- Never make the web interface reachable from the internet. Allow only the
  office network or a VPN.
- Turn on the FreePBX *Firewall* module. Do not use `ufw` at the same time.
- Install updates of the modules: *Admin, Module Admin*, or on the command
  line `fwconsole ma upgradeall`.
- Remove modules you do not use.

::: try-this
Create a ring group in FreePBX. Then find it in the dialplan with
`dialplan show` and compare it with your own from Chapter 25. How many lines
are there, and what do the additional ones do?
:::

## Homework

This chapter has no solutions page.

::: homework
### Problem 1 — Decide

A school with 15 phones, a hotel with 80 rooms where the reception changes
names every day, and a workshop with three phones. FreePBX or your own
files? Give one reason for each.

### Problem 2 — Translate

Write down how you would set up the support desk from the Part 6 project in
FreePBX: which pages, in which order?

### Challenge — Both worlds

In FreePBX, add an extension that tells the time, in
`extensions_custom.conf`. Does it survive **Apply Config**? Does it survive
an update?
:::

You have reached the last project:
[Office PBX](project-06-office-pbx.html).
