# 32. Fail2ban

The firewall lets in those whose address you know. If you opened port 5061
to the world, for colleagues at home, everybody can try passwords there. **Fail2ban** reads the log, and when the same address fails
several times, it adds a firewall rule against it.

## What it reads

In Chapter 14 you created `/var/log/asterisk/security.log`. A wrong
password looks like this there (shortened):

    [2026-12-12 09:11:50] SECURITY[...] SecurityEvent="ChallengeResponseFailed",Severity="Error",
    Service="PJSIP",AccountID="101",RemoteAddress="IPV4/TLS/192.168.1.66/49683",...

It contains what is needed: what happened, to which account, and from
which address.

## A jail

    $ sudo apt install fail2ban

A **jail** connects a log file, a filter that recognises failures, and an
action. Fail2ban brings a filter for Asterisk. Its example jail is
switched off and reads a file that does not exist on Ubuntu. So you write
your own, `exercises/32/asterisk.local`:

```ini
[asterisk]
enabled  = true
backend  = auto
logpath  = /var/log/asterisk/security.log
maxretry = 5
findtime = 10m
bantime  = 1d

# Never ban the server itself or the office network.
ignoreip = 127.0.0.1/8 ::1 192.168.1.0/24
```

| Setting | Meaning |
|---|---|
| `backend = auto` | Read a file. Ubuntu's default is the system journal, and Asterisk does not write its security messages there. |
| `maxretry`, `findtime` | Five failures within ten minutes ... |
| `bantime` | ... and the address is blocked for one day. |
| `ignoreip` | These addresses are never blocked. |

::: warn
`ignoreip` contains the office network on purpose. Imagine that somebody
changes the password of a phone on the server and not on the phone. The
phone tries again every minute, and after five minutes it is blocked. If
all phones of a branch office share one public address, all of them are
blocked. Add the addresses of your branches and of your provider.

This also means that password guessing from inside the office is logged but
not blocked. As long as the firewall only lets in the office and the
provider, the jail has nothing to do. It matters as soon as you open a port
to other addresses.
:::

Install it and check the filter against your own log:

    $ sudo install -m 644 exercises/32/asterisk.local /etc/fail2ban/jail.d/
    $ sudo systemctl restart fail2ban
    $ sudo fail2ban-client status asterisk
    $ sudo fail2ban-regex /var/log/asterisk/security.log asterisk

The last command tests the filter without blocking anybody. It says how
many lines match.

## Watch it work

For this test, remove `192.168.1.0/24` from `ignoreip`, restart fail2ban,
and try to register from a device *other than the one you use for SSH*, five
times with a wrong password:

    $ sudo fail2ban-client status asterisk
    Status for the jail: asterisk
    |- Filter
    |  |- Currently failed: 0
    |  |- Total failed:     5
    |  `- File list:        /var/log/asterisk/security.log
    `- Actions
       |- Currently banned: 1
       |- Total banned:     1
       `- Banned IP list:   192.168.1.66

`/var/log/fail2ban.log` tells the story:

    09:11:53 ... [asterisk] Found 192.168.1.66
    09:11:54 ... [asterisk] Found 192.168.1.66
    09:11:54 ... NOTICE  [asterisk] Ban 192.168.1.66

Release the address and put the office back into `ignoreip`:

    $ sudo fail2ban-client set asterisk unbanip 192.168.1.66

## The order of the rules

Fail2ban's blocks come before the rules of `ufw`. An address that is
blocked cannot reach port 5060 and 5061 any more, even if `ufw` allows it.
Other ports, such as SSH, are not affected. Ubuntu's fail2ban has a jail
named `sshd` for those, which is on by default:
`sudo fail2ban-client status` lists all that are active.

## What it cannot do

- An attacker with a thousand addresses tries five passwords from each.
  Only a good password helps.
- Somebody who knows the password does not fail. Watch your call records
  for calls at unusual hours.
- With UDP, the address of a sender can be forged. Somebody could have an
  innocent address blocked. That is one more reason to list your provider
  in `ignoreip`, and to use TLS.

## Know when it happens

A short report every morning helps you notice changes:

    $ sudo zgrep -h 'NOTICE.*Ban' /var/log/fail2ban.log* | awk '{print $NF}' | sort | uniq -c | sort -rn | head

You know every part of this line from Chapter 2, except `awk '{print
$NF}'`, which prints the last word of a line.

::: try-this
Let `sudo tail -f /var/log/asterisk/security.log` run while a phone
registers. Which events do you see for a *successful* registration? Why
does one of them mention a challenge?
:::

## Homework

This chapter has no solutions page.

::: homework
### Problem 1 — Stricter or more relaxed?

What changes for an attacker and for a colleague who mistypes a password if
you set `maxretry = 2`? And with `bantime = 10m`?

### Problem 2 — Longer each time

Find out what `bantime.increment` does (`man jail.conf`), and use it so
that an address that comes back is blocked longer each time.

### Challenge — Which accounts are attacked?

Write a command that lists, from `security.log`, which account names were
tried without success and how often. Which names do attackers try that you
do not have?
:::

Continue with [Chapter 33](33-freepbx.html).
