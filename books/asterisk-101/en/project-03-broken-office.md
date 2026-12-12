# Part 4 mini-project: The broken office

Somebody changed the configuration of the office and went on holiday.
Nothing works as it should. Your task is to find out why, with the tools
of this part, and to repair it.

## What to build

Nothing new. Six faults are hidden in the files in
`projects/03-broken-office/broken/`. Repair them until every line of this
list is right:

| From | Dial | Expected |
|---|---|---|
| 102 | | the phone is registered |
| 101 | 86 | the echo test, with an explanation first |
| 101 | 5504 | the warehouse rings |
| 103 | 5501 | the front desk rings |
| 103 | 88 | the time |
| 101 | 5500, on a working day at 10:00 | the front desk rings |
| 101 | 5500, on a working day at 20:00 | a message |

These are the complaints of the people who work there:

1. "My app says that the login failed." (102)
2. "I cannot call anybody. Not a single number works." (103)
3. "People say that they call me, but my phone does not ring." (104)
4. "Every service number says that it cannot be completed." (101)
5. "Customers complain that we are closed all day." (5500)
6. "The echo test works, but it used to say something first." (You can only
   hear this one after number 4 is repaired.)

## Files

In `projects/03-broken-office/`:

- `broken/`: the configuration with the faults.
- `fixed/`: the repaired one. Compare at the end, not in between.

Install the broken files the way you did in the
[Part 3 project](project-02-office-phone-system.html). Set the passwords of
your phones first. Careful: one of the faults is in an account, so change
only the lines that start with `password`.

## Rules

- For each fault, write down three things: what you saw, where you looked,
  and what the cause was.
- Do not read the files from top to bottom. Start with a complaint, look
  at the log, and let it lead you to the line.
- Change one thing at a time, reload, and test.

## Hints

Read one only when you are stuck.

- Fault 1: `messages.log` tells you that the login failed, not why. Compare
  the username on the phone with `pjsip show auths`.
- Fault 2: read the notice carefully. It contains the name of a context.
- Fault 3: `Everyone is busy/congested` has three numbers in parentheses.
  What does the SIP log say about the second leg?
- Fault 4: `dialplan show 86@office`.
- Fault 5: what does the first line of 5500 mean in words?
- Fault 6: look for a warning at the moment of the call.

## What you cannot use yet

Comparing the two directories with `diff -r broken fixed` is cheating. As
a last check it is the right tool.

## Done?

You have found six faults with the log, the SIP trace and the dialplan
commands. On a real server you will need nothing else for nine out of ten
problems.

This small office has no call forwarding. Install the files from Chapter 13
again before you go on:

    $ sudo install -o asterisk -g asterisk -m 640 ~/exercises/13/extensions.d/*.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "dialplan reload"

Part 5 leaves the office:
[Chapter 17](17-trunk-between-two-servers.html).
