# Final project: Office PBX

You build a complete phone server from an empty machine, according to your
own plan, and hand it over in a state in which somebody else could take
care of it.

## What to build

Start with a fresh Ubuntu Server. Take the plan you wrote in the
[Part 1 project](project-00-office-plan.html), correct what you see
differently now, and build it. The system must have:

**Phones and permissions**

- At least four phones in three groups, with templates.
- A table of who may call what, and contexts that match it.
- Emergency numbers from every phone.

**Outside**

- A trunk. The practice provider from Chapter 18 is enough.
- Incoming calls that reach a menu or the support desk.
- Outside calls with a limit, and a PIN or a block for other countries.

**Services**

- Voicemail for each person.
- A queue or a ring group, a conference room, and your own prompts and hold
  music.

**Safety**

- Only the modules you need, and a firewall.
- Encrypted calls between the phones and the server.
- Fail2ban, with your own networks in `ignoreip`.
- No `CHANGE-ME` anywhere.

**Operation**

- Log files that are rotated.
- A backup every night, with a copy on another computer, that you have
  restored once.
- One page of documentation.

## Files

In `projects/06-office-pbx/`:

- `projects/06-office-pbx/check.sh`: tests the server and prints a list.
- `projects/06-office-pbx/finished/etc-asterisk/`: a complete configuration
  for the example office, put together from all chapters. Use it to compare.

Run the check on the server:

```bash
sudo bash projects/06-office-pbx/check.sh
```

Output:

    --- Services
    ok    asterisk is running
    ok    asterisk starts after a reboot
    ok    fail2ban is running
    ok    the asterisk jail is on
    ok    the firewall is on
    --- Configuration
    ok    no CHANGE-ME is left in /etc/asterisk
    ok    configuration files are not readable by everyone
    ok    the security log is being written
    --- Network
    ok    listening: tcp 0.0.0.0:5061
    ok    listening: udp 0.0.0.0:5060
    ok    port 4569 is closed
    ok    port 2727 is closed
    ok    port 4520 is closed
    ok    port 5000 is closed
    --- Phones and trunks
    ok    2 phones can be reached
    ok    registered with the provider

    All checks passed.

A `FAIL` is not a disaster. It tells you what to read again.

## A good order

Test after each step and take a snapshot when it works.

1. Ubuntu, fixed address, SSH with a key (Chapters 3 and 4).
2. Asterisk, `logger.conf`, `modules.conf`, `rtp.conf` (5, 14, 16, 30).
3. Firewall (30). From the beginning, not at the end.
4. Certificates and phones (31, 11).
5. Internal dialplan (12, 13).
6. Trunk, incoming and outside calls (18, 19).
7. Prompts, music, queue, conference, voicemail (22 to 28).
8. Support desk (Part 6 project).
9. Call records (21), if you want reports.
10. Fail2ban (32), backup (Part 2 project), check script.

## The page of documentation

Write it for somebody who has never seen the server:

- The address, how to log in, and who has a key.
- The table of extensions.
- The name of the provider, its phone number for problems, and the customer
  number. **Not** the password.
- How to add a phone, step by step.
- Where the backups are, and how to restore one.
- What to do when nobody can make calls: the first three commands.

## Hints

- Copy a file only when you know what it does. If you copy everything at
  once and it fails, you will not know where to look.
- `/var/log/asterisk/messages.log` after every restart.
- If the check says that no phone can be reached, look at the firewall
  first: 5061/tcp.
- In the finished configuration, `res_odbc.conf` and
  `cdr_adaptive_odbc.conf` need the database from Chapter 21. Leave both out
  if you do not use it.

## Extra credit

- Add a branch office with the trunk from Chapter 17 through a WireGuard
  VPN.
- Put `/etc/asterisk` under version control with Git, *without* the
  passwords. How do you separate them?
- Watch the server from outside: a script on a second machine that calls
  `pjsip show registrations` through SSH and sends a message when the
  provider is gone.

## Done?

Give the documentation to a friend and turn off the server. Can they bring
it back without asking you? Then you have not only built a phone system,
but one that can be used.

From here on, the best source is the official documentation at
<https://docs.asterisk.org>. After this book you can read it: you know what
an endpoint, a context and a channel are, and how to find out what your
server is doing.
