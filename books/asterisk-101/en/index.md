# Asterisk 101

This book shows how to build an office phone system with Asterisk, the
open source telephone software. It starts with an empty server and ends
with a working system: phones in several departments, calls to and from
the outside world, a voice menu, a queue, voicemail, conference rooms,
call records, encryption and a firewall. No knowledge of telephony is
needed. It helps if you have used a command line before, but Chapter 2
covers the commands the book uses.

The book uses Asterisk 22, a long-term support release, installed from
the packages of Ubuntu Server 26.04. Phones are connected with PJSIP, the
SIP driver of current Asterisk versions. Older tutorials use a file
called `sip.conf` and commands that start with `sip`. They belong to a
driver that was removed in Asterisk 21, so they do not work here.

## How the book is organised

The book is split into seven parts. Each part ends with a project that
only uses the things taught up to that point.

- **Part 1.** Getting ready: what a phone system does, the Linux command
  line, a server with a fixed address, remote access with SSH.
- **Part 2.** First calls: installing Asterisk, connecting a phone,
  calls between phones, the Asterisk console.
- **Part 3.** The dialplan: extensions and priorities, patterns and
  variables, templates and included files, permissions, and decisions
  that depend on time, stored values or the result of a call.
- **Part 4.** Finding problems: log files, reading SIP messages, and
  calls without sound.
- **Part 5.** The outside world: connecting two servers, registering with
  a provider, rules for outside calls, and analog lines with DAHDI.
- **Part 6.** Services: call records, recorded prompts, hold music,
  conference rooms, ring groups, queues, voice menus, voicemail, video.
- **Part 7.** Running it safely: closing what is not used, encrypted
  calls, banning attackers, FreePBX, and a final project that puts
  everything together.

## How each chapter is laid out

- A short explanation of one subject.
- Configuration files from the `exercises/` folder that you copy to your
  server, read, and change.
- A few **Try this** prompts, small experiments to do right away.
- A **Homework** section with problems and one optional **Challenge**.
- A separate page with homework solutions that explains how to think
  about each problem before it shows the answer.

## What you need

- A computer with Windows 10 or 11, 8 GB of memory and 25 GB of free
  disk space. The server runs on it as a virtual machine. A spare PC for
  the server works too.
- Two or three devices to use as phones: a program on the computer, an
  app on a mobile phone, or a desk phone that supports SIP.
- A network where you may connect a server and choose its address, for
  example at home.
- For Part 5, a second virtual machine. It plays the role of a branch
  office and of a phone company, so you do not need a paid account.

Every configuration and every output in this book comes from a running
Asterisk 22 server, except where a page says otherwise. Names and
phone numbers are made up, and addresses come from private or
documentation ranges.

::: warn
Do not connect the practice server to a real phone line or a paid
provider before Part 7. A server that can make paid calls and is not
protected is found and abused within hours, and the bill is yours.
:::

If you have a Linux server and know SSH already, skip to
[Chapter 5](05-installing-asterisk.html), which installs Asterisk. Copy the
exercise files to the server first, as in
[Chapter 4](04-remote-access-ssh.html).
