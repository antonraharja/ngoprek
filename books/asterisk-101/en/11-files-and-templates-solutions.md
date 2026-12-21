# 11. Files and templates — Homework solutions

Try every problem on your own first. After each reload, check
`pjsip show endpoints` and the end of `/var/log/asterisk/messages.log`.

## Problem 1 — One more phone

**Problem.** Add phone 105, "Meeting Room" <5505>, with the templates.

**How to think about it.** Only what is different from other phones has to
be written: context, the names of the auth and aor sections, caller ID,
username and password.

**Worked solution.**

```ini
[105](phone)
context=office
auth=105
aors=105
callerid="Meeting Room" <5505>

[105](phone-auth)
username=105
password=CHANGE-ME-105

[105](phone-aor)
```

**Common mistakes.** Leaving out `[105](phone-aor)` because it has no
lines of its own. The section is still needed. `aors=105` refers to it.

## Problem 2 — Two devices

**Problem.** Let account 106 be used on two devices at the same time.

**How to think about it.** Everything in `phone-aor` is right except one
value. So start from it and change that value.

**Worked solution.**

```ini
[two-devices-aor](!,phone-aor)
max_contacts=2

[106](phone)
context=office
auth=106
aors=106
callerid="Manager" <5506>

[106](phone-auth)
username=106
password=CHANGE-ME-106

[106](two-devices-aor)
```

In the dialplan, ring both with
`Dial(${PJSIP_DIAL_CONTACTS(106)},20)`.

**Common mistakes.** Writing `(phone-aor)` without `!`. That creates a real
aor named `two-devices-aor`, which nobody uses.

## Problem 3 — Fix the account

**Problem.** Find three mistakes in the account 107.

**How to think about it.** Follow the references. The endpoint names an
auth and an aor: do both exist? Then compare the option names with an
account that works.

**Worked solution.**

```ini
[107](phone)
context=office
auth=107
aors=107
callerid="Lobby" <5507>

[107](phone-auth)
username=107
password=CHANGE-ME-107

[107](phone-aor)
```

1. `aors=170` must be `107`.
2. The option is `username`, not `user`.
3. The template is called `phone-aor`, not `phone_aor`.

**Common mistakes.** Fixing the first two and being surprised that
other phones stop working. At the unknown template in number 3, Asterisk stops
reading. `phones.conf` comes later in the alphabet, so 101 to 104 are gone.

## Challenge — One password to find them all

**Problem.** Print the names of accounts with a `CHANGE-ME` password.

**How to think about it.** `grep` finds the password line, but the name is
in the line before it, in `username=`. Print one line before each match,
keep only those lines, and cut off the first part.

**Worked solution.**

```bash
grep -B1 'password=CHANGE-ME' exercises/11/pjsip.d/phones.conf | grep username | cut -d= -f2
```

Output:

    101
    102
    103
    104

**Common mistakes.** Relying on it blindly. It only works while `username`
is directly above `password`.

## Done?

The accounts are short and easy to read. The dialplan deserves the same
care: [Chapter 12](12-structured-dialplan.html) gives it a structure in
which permissions are visible.
