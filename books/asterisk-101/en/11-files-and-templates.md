# 11. Files and templates

Each phone in `pjsip.conf` repeats the same settings. If you want to allow
another codec, you have to change every account. **Templates** hold the
common settings in one place.

## A template

    [phone](!)
    type=endpoint
    disallow=all
    allow=g722,ulaw,alaw

    [101](phone)
    context=office
    auth=101
    aors=101

`(!)` after a section name means: this is a template, do not create
anything from it. `(phone)` means: begin with everything from `[phone]`,
then add the lines below. The result is the same as writing all lines into
`[101]`.

A section can change a value that came from the template, by writing it
again. A template can also be based on another one: `[name](!,phone)`.

## The main file

`exercises/11/pjsip.conf` holds the transport and three templates, and
then includes a directory:

```ini
[transport-udp]
type=transport
protocol=udp
bind=0.0.0.0:5060

; ---- Templates ----
; (!) means "do not create this, only use it as a base". Templates must come
; before the #include line, because the files there use them.

[phone](!)
type=endpoint
disallow=all
allow=g722,ulaw,alaw
direct_media=no
rtp_symmetric=yes
force_rport=yes
rewrite_contact=yes

[phone-auth](!)
type=auth
auth_type=userpass

[phone-aor](!)
type=aor
max_contacts=1
remove_existing=yes
qualify_frequency=60

; ---- Accounts and trunks, one file for each group ----

#include "pjsip.d/*.conf"
```

The template `[phone]` has four new settings:

- `direct_media=no`: sound always goes through Asterisk. Without this
  line, Asterisk tries to connect the two phones directly once a call is
  running. That saves work, but then it can neither record nor play
  anything, and it fails between different networks.
- `rtp_symmetric=yes`, `force_rport=yes`, `rewrite_contact=yes`: answer to
  the address a packet really came from, not to the one written inside
  it. Phones behind a home router need this. Chapter 16 explains it.

The accounts are in `exercises/11/pjsip.d/phones.conf`. Two of them:

```ini
[101](phone)
context=office
auth=101
aors=101
callerid="Front Desk" <5501>

[101](phone-auth)
username=101
password=CHANGE-ME-101

[101](phone-aor)

[102](phone)
context=office
auth=102
aors=102
callerid="Office Two" <5502>

[102](phone-auth)
username=102
password=CHANGE-ME-102

[102](phone-aor)
```

Three things changed compared with Chapter 7:

- Each account has only the lines that are different.
- The caller ID is the extension, 5501, not the account. People see a
  number they can dial back.
- The fourth phone, 104 "Warehouse", is included.

::: warn
Templates must be read before the sections that use them. Files in
`pjsip.d/` are read in alphabetical order, so a template in `phones.conf`
is missing for a file named `branch.conf`. When a section refers to an
unknown template, Asterisk stops reading at this line. Everything after it is
missing, **also the accounts in other files**.
That is why the templates are in `pjsip.conf`, above the `#include`.
:::

## Install it

```bash
nano exercises/11/pjsip.d/phones.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/11/pjsip.conf /etc/asterisk/
sudo install -o asterisk -g asterisk -m 640 exercises/11/pjsip.d/phones.conf /etc/asterisk/pjsip.d/
sudo asterisk -rx "pjsip reload"
sudo asterisk -rx "pjsip show endpoints"
```

Set the passwords to the ones your phones use already. Then compare what
Asterisk made of it:

```bash
sudo asterisk -rx "pjsip show endpoint 103"
```

`direct_media`, `allow` and the others appear there, although the section
`[103]` does not mention them.

::: try-this
Change `allow=` in the template to `allow=opus,g722,ulaw,alaw`, reload, and
look at two endpoints. Both have changed, with one edit. Opus is a codec
that copes well with poor connections. Linphone supports it.
:::

## Which value wins?

Asterisk reads the lines from the template first, then the ones of the section. For most settings,
the last line wins. An example with two levels:

```ini
[store-phone](!,phone)
context=store
direct_media=yes

[103](store-phone)
context=office
auth=103
aors=103
```

The result for 103: `context=office`, from its own lines. `direct_media=yes`, from `store-phone`.
`force_rport=yes`, from `phone`.

Lists of codecs are different. `allow` **adds** to what is already there. Account 103 is meant to use
A-law only, and the template has `allow=g722,ulaw,alaw`:

| Written in `[103]` | `pjsip show endpoint 103` |
|---|---|
| `allow=alaw` | `(g722\|ulaw\|alaw)` |
| `disallow=all`, then `allow=alaw` | `(alaw)` |
| `allow=!all,alaw` | `(alaw)` |
| `allow=!ulaw` | `(g722\|alaw)` |

The first line changes nothing at all. `!` in front of a codec removes it, and `!all` removes
everything. After a change like this, always look at the result, not at the file.

This is what the log says when the name of a template is misspelled:

    WARNING[...] config.c: Inheritance requested, but category 'phon' does not exist, line 1 of /etc/asterisk/pjsip.d/a.conf

It appears many times, and `pjsip reload` still answers `reloaded successfully`.

## Two devices for one account

`max_contacts=1` means that the account can be used by one device. Who
logs in last wins. If somebody wants a desk phone and an app under the
same number, allow two contacts. But `Dial(PJSIP/106)` still rings only
one of them. To ring all of them, let a function list the contacts:

    Dial(${PJSIP_DIAL_CONTACTS(106)},20)

Problem 2 of the homework tries it.

## Homework

::: homework
### Problem 1 — One more phone

Add phone 105, "Meeting Room" <5505>, in the context `office`, with the
templates. `exercises/11/homework/01-phone-105.conf`.

### Problem 2 — Two devices

Account 106, "Manager" <5506>, is used on two devices. Write a template
`two-devices-aor` based on `phone-aor`.
`exercises/11/homework/02-two-devices.conf`.

### Problem 3 — Fix the account

Phone 107 cannot register. Find three mistakes.
`exercises/11/homework/03-fix-the-account.conf`.

### Challenge — One password to find them all

Write a command that prints the names of all accounts whose password
still starts with `CHANGE-ME`, one per line, and nothing else. Try it on
`exercises/11/pjsip.d/phones.conf`. `grep -B` also prints lines before the
match.
:::

Stuck or finished? Open the
[homework solutions page](11-files-and-templates-solutions.html).
