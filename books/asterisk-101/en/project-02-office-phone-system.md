# Part 3 mini-project: Office phone system

You build the internal phone system of an office from the beginning: four
phones in three groups, with permissions, an office number and call
forwarding. Do it without looking at the files of the last chapters. If
you get stuck, look there for *one* line, not for the whole file.

## What to build

| Phone | Extension | Group |
|---|---|---|
| 101 Front Desk | 5501 | office |
| 102 Office Two | 5502 | office |
| 103 Store | 5503 | store |
| 104 Warehouse | 5504 | warehouse |

Requirements:

- Everybody can call everybody.
- If a phone is busy, the caller hears the busy tone. If nobody answers
  for 20 seconds, the caller hears a message.
- 5500 rings the front desk from Monday to Friday, 08:00 to 17:00. At
  other times it plays a message.
- 86 is an echo test and 88 tells the time, but not for the warehouse.
- `*72` with an extension forwards the caller's calls, `*73` ends it. Not
  for the warehouse.
- Any other number with two or more digits plays a message.
- No setting that all phones share is written in an account. Use templates.

## Files

In `projects/02-office-phone-system/`:

- `starter/`: a skeleton with all files and TODO comments.
  `pjsip.conf` and `extensions.conf` are complete.
- `finished/`: a working version.

Make a backup with the script from the last project, then copy your files
to the server:

    $ sudo sh -c 'rm /etc/asterisk/extensions.d/*.conf /etc/asterisk/pjsip.d/*.conf'
    $ cd projects/02-office-phone-system/starter
    $ sudo install -o asterisk -g asterisk -m 640 *.conf /etc/asterisk/
    $ sudo install -o asterisk -g asterisk -m 640 pjsip.d/*.conf /etc/asterisk/pjsip.d/
    $ sudo install -o asterisk -g asterisk -m 640 extensions.d/*.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "core restart now"

## Hints

- Build it in this order: one account and 86; the other accounts; calls
  between phones; the message for wrong numbers; 5500; forwarding. Test
  after each step.
- Give every file one job.
- To test 5500 in the evening, change the hours, not the clock of the
  server.

## Test list

| From | Dial | Expected |
|---|---|---|
| 101 | 5503 | the store rings |
| 103 | 5501, reject it there | busy tone or a message, depending on the phone (Chapter 9) |
| 101 | 5504, do not answer | a message after 20 seconds |
| 104 | 88 | "cannot be completed" |
| 103 | 88 | the time |
| 102 | `*725503`, then call 5502 from 101 | the store rings |
| 102 | `*73`, then call 5502 from 101 | 102 rings |
| 103 | 5500 | the front desk, or a message |
| 101 | 1234 | "cannot be completed" |

## What you cannot use yet

Voicemail, outside calls and ring groups. The message after 20 seconds is
all a caller gets for now.

## Done?

When every line of the test list does what it should, go on to Part 4,
where you learn what to do when it does not:
[Chapter 14](14-log-files.html).
