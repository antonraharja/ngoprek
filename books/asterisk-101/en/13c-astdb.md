# 13c. A memory for the dialplan

In Chapter 13, AstDB remembered who forwards their calls. This page uses it
for two more things that every office asks for, a night switch and short
numbers, and shows how to look into the database, correct it, and back
it up.

The examples are in `exercises/13/practice/13c-astdb.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/13/practice/13c-astdb.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Where to keep a value

| | Lives until | Same for all calls | Changed by |
|---|---|---|---|
| Channel variable, `Set(X=1)` | the end of the call | no | the dialplan |
| Global variable, `[globals]` | a restart or the next reload of the file | yes | you, with an editor |
| AstDB, `Set(DB(a/b)=1)` | somebody deletes it | yes | the dialplan or the console |

If people should change a value **with their phone**, it belongs into
AstDB.

## Four operations

| In the dialplan | What it does |
|---|---|
| `Set(DB(office/closed)=yes)` | store, replaces an old value |
| `${DB(office/closed)}` | read, empty if it does not exist |
| `${DB_EXISTS(office/closed)}` | `1` if it exists, otherwise `0` |
| `${DB_DELETE(office/closed)}` | delete, and give back the old value |

`DB_DELETE` is a function, so it needs a line around it. That is the
reason for `Set(OLD=${DB_DELETE(...)})`, even if nobody uses `OLD`.

The same from the console:

```bash
sudo asterisk -rx "database put office closed 5502"
sudo asterisk -rx "database show office"
```

Output:

    /office/closed                                    : 5502
    1 results found.

```bash
sudo asterisk -rx "database del office closed"
```

In the dialplan, a slash separates family and key. In the console, it is a
space.

## A night switch

The office closes earlier today. Somebody dials `*74`, and the office
number says so until somebody dials `*74` again:

```ini
exten = *74,1,Answer()
    same = n,Wait(1)
    same = n,GotoIf(${DB_EXISTS(office/closed)}?reopen)
    same = n,Set(DB(office/closed)=${CALLERID(num)})
    same = n,Playback(activated)
    same = n,Hangup()
    same = n(reopen),Set(OLD=${DB_DELETE(office/closed)})
    same = n,Playback(de-activated)
    same = n,Hangup()
```

One number does both. If the value exists, it is deleted, otherwise it is
created. The value is the extension of the person who closed, because a
plain `yes` would say less.

4137 is the office number with this question in front:

```ini
exten = 4137,1,GotoIf(${DB_EXISTS(office/closed)}?closed)
    same = n,Goto(internal,5500,1)
    same = n(closed),NoOp(Closed by ${DB(office/closed)})
    same = n,Playback(ss-noservice)
    same = n,Hangup()
```

102 dials `*74`, then 101 dials 4137:

    -- Executing [4137@office:1] GotoIf("PJSIP/101-0000002c", "1?closed") in new stack
    -- Goto (office,4137,3)
    -- Executing [4137@office:3] NoOp("PJSIP/101-0000002c", "Closed by 5502") in new stack

::: warn
Somebody will forget to open again, and the whole next day callers hear
that nobody is there. The value survives a restart. If you use
a night switch, check it every morning: `database show office`.
:::

## Short numbers for each phone

`*7515503` stores 5503 under the digit 1. From then on, `*761` calls it.
Every phone has its own ten digits:

```ini
exten = _*75X550[1-4],1,Answer()
    same = n,Set(DB(short/${CALLERID(num)}/${EXTEN:3:1})=${EXTEN:4})
    same = n,Wait(1)
    same = n,Playback(speed-dial&is-set-to)
    same = n,SayDigits(${EXTEN:4})
    same = n,Hangup()

exten = _*76X,1,Set(TARGET=${DB(short/${CALLERID(num)}/${EXTEN:3})})
    same = n,GotoIf($["${TARGET}" = ""]?empty)
    same = n,Goto(internal,${TARGET},1)
    same = n(empty),Playback(speed-dial-empty)
    same = n,Hangup()
```

The key has two parts, `short/5501/1`: who, and which digit. Because the
number of the caller is in the key, two people can use the same digit
without disturbing each other:

```bash
sudo asterisk -rx "database show short"
```

Output:

    /short/5501/1                                     : 5503

Cut `*7515503` into parts to see where the key comes from:

| Part | Written | Value |
|---|---|---|
| code | `${EXTEN:0:3}` | `*75` |
| digit | `${EXTEN:3:1}` | `1` |
| target | `${EXTEN:4}` | `5503` |

The pattern `550[1-4]` only lets in our own extensions, for the same
reason as with forwarding: nobody can store an expensive number.

## Good names

You choose the names of families and keys. A plan avoids trouble:

- One family for one purpose: `forward`, `dnd`, `short`, `holiday`.
- The key says *for whom or what*: an extension, a date.
- The same order everywhere. `short/5501/1` in one place and
  `short/1/5501` in another are two different values.
- Write the list of families into your office plan.

## Look inside and repair

| Command | Use |
|---|---|
| `database show` | everything |
| `database show forward` | one family |
| `database showkey 5502` | everything stored under this key, in all families |
| `database deltree short/5501` | all short numbers of one phone |

When a colleague leaves, look for their extension and delete what belongs
to it. Otherwise the next person at this desk wonders why their calls go
somewhere else.

`database show` without a family also lists `/registrar/contact/...`.
Asterisk stores the addresses of the registered phones there. Leave these
entries alone.

The whole database is one file, `/var/lib/asterisk/astdb.sqlite3`. It is
not in `/etc/asterisk`, so the backup script from the
[Part 2 project](project-01-config-backup.html) does not contain it. Add
it: forwardings and short numbers cannot be typed again by anybody but
their owners.

::: try-this
Store 5502 under digit 1 on phone 101 and 5504 under the same digit on
phone 102. Predict the output of `database show short`, then check.
:::

## Clean up

Remove the practice files from this chapter before you start the project:

```bash
sudo sh -c 'rm -f /etc/asterisk/extensions.d/13?-*.conf /etc/asterisk/extensions.d/hw13*.conf'
sudo asterisk -rx "database deltree office"
sudo asterisk -rx "database deltree short"
sudo asterisk -rx "dialplan reload"
```

If you want to keep the night switch or the short numbers, copy them into
a file with your own name, such as `office-extras.conf`.

## Homework

::: homework
### Problem 1 — Which kind?

Channel variable, global variable or AstDB?

1. The number of attempts in a loop.
2. Whether the cleaner has finished the meeting room, set from the phone
   there.
3. The number that the office shows to people outside.
4. The extension that the caller has dialled, for use after a `Gosub`.

### Problem 2 — Call back

3139 and an extension calls it and remembers the caller. 3139 alone calls
back the last person who called you this way.
`exercises/13/homework/13c-01-call-back.conf`.

### Challenge — Open again by itself

Change the night switch so that it stores the date, and only counts as
closed on the same day. `STRFTIME` is explained in
[13a](13a-opening-hours.html).
:::

Stuck or finished? Open the
[homework solutions page](13c-astdb-solutions.html).
