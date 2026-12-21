# 14a. Five complaints and one log

People do not report log lines. They say "it does not work". This page takes
five such sentences and finds the answer to each in the same file. Then a
script turns the file into a list of calls.

The file is `exercises/14/sample-day.log`: nine minutes of a Saturday, recorded
on a server with the dialplan of Chapter 13.

## The method

1. Ask **who** called, **which number**, and **when**.
2. Find one line of that call.
3. Take all lines with its `C-` number.
4. Read from the end. The last lines say how it ended, the ones before say why.

## "5504 is never there"

The front desk says: "I called the warehouse at 10:54. The voice said at once
that nobody is available. It did not even ring."

```bash
grep 'to 5504' exercises/14/sample-day.log | head -n 1
```

Output:

    [2026-12-12 10:54:11] VERBOSE[1473][C-00000002] pbx.c: Executing [5504@office:1] NoOp(...)

```bash
grep C-00000002 exercises/14/sample-day.log
```

Output:

    NOTICE[1473][C-00000002] app_dial.c: Unable to create channel of type 'PJSIP'
    (cause 3 - No route to destination)
    VERBOSE[1473][C-00000002] app_dial.c: Everyone is busy/congested at this time (1:0/0/1)

There is no line with `Called PJSIP/104`. Asterisk had no address to call. Two
more lines belong to this, but they have no call number, so `grep` left them
out. Look at the same second:

```bash
grep 10:54:11 exercises/14/sample-day.log | grep ERROR
```

Output:

    ... Endpoint '104': Could not create dialog to invalid URI '104'.  Is endpoint
    registered and reachable?

**Answer:** the phone of the warehouse was not registered. Switched off, or
without network.

::: note
Some lines have no `C-` number, because the part of Asterisk that wrote them
works for all calls. When a call ends without a reason, search for the time as
well.
:::

## "I called the office and got the store"

The front desk called 5502 at 10:55, and the store answered.

    ExecIf("PJSIP/101-00000003", "1?Set(TARGET=5503)")
    Gosub("PJSIP/101-00000003", "ring-phone,s,1(103,20)")

The `1` before the `?` says that the condition was true: there was a value in
the database. Who stored it? Search for the place where it is written:

```bash
grep 'DB(forward' exercises/14/sample-day.log
```

Output:

    [2026-12-12 10:53:09] ... Set("PJSIP/102-00000000", "DB(forward/5502)=5503")

**Answer:** 102 switched on forwarding to the store, two minutes before. The
cause of a problem is often in an *earlier* call than the one that people
complain about.

## "78 is silent"

The colleague at 5502 wants to hear their recording and hears nothing. The call
took one second. This time `messages.log` would be enough, because a warning was
written:

```bash
grep WARNING exercises/14/sample-day.log
```

Output:

    ... file.c: File recordings/temp-5502 does not exist in any format
    ... app_playback.c: Playback failed on PJSIP/102-00000005 for recordings/temp-5502

**Answer:** nothing was ever recorded on this phone. Dial 77 first. The warning
does not stop the call: `Playback` fails, the next step is `Hangup()`.

## "My phone rang, and nobody was there"

The store says this about two calls, both at 10:56. Compare the ends:

    [10:56:04] [C-00000006] app_dial.c: PJSIP/103-00000007 is ringing
    [10:56:13] [C-00000006] pbx.c: Spawn extension (ring-phone, s, 1) exited non-zero ...

    [10:56:44] [C-00000007] app_dial.c: PJSIP/103-00000009 is ringing
    [10:57:04] [C-00000007] app_dial.c: Nobody picked up in 20000 ms
    [10:57:04] [C-00000007] pbx.c: Executing [s@ring-phone:2] GotoIf(...)

In the first call there is no next step. The caller hung up after nine seconds,
and the dialplan ended where it was. In the second call the 20 seconds passed,
and the dialplan went on to the message.

**Answer:** one caller was impatient, the other one waited until the end. The
words `exited non-zero` are not an error. They appear at the end of almost every
call.

## "Nothing happens when I dial"

The front desk wanted to forward calls and dialled a code. The phone only showed
"not found". There is no `Executing` line for it at all. Search for the caller
in the notices:

```bash
grep NOTICE exercises/14/sample-day.log | grep 101:
```

Output:

    ... 101: Call (UDP:192.168.1.101:5060) to extension '*725505' rejected because
    extension not found in context 'office'.

**Answer:** 5505 does not exist, and the pattern `_*72550[1-4]` does not accept
it. The context `invalid` did not answer either: its pattern `_X.` needs a digit
at the start, not a star. Such a call never becomes a call, so it has no number.

## All calls at a glance

Reading 144 lines for nine minutes is possible. A whole day is not.
`exercises/14/calls.sh` prints one line for each call:

```bash
bash exercises/14/calls.sh exercises/14/sample-day.log
```

Output:

    start     end       call        from      number         result
    10:53:09  10:53:16  C-00000001  102       *725503        -
    10:54:11  10:54:14  C-00000002  101       5504           failed (1:0/0/1)
    10:54:13  10:54:15  C-00000003  103       1000           -
    10:55:04  10:55:26  C-00000004  101       5502           answered
    10:55:13  10:55:14  C-00000005  102       78             sound file missing
    10:56:04  10:56:13  C-00000006  101       5503           gave up while ringing
    10:56:44  10:57:07  C-00000007  102       5503           no answer
    10:57:53  10:57:56  C-00000008  101       5503           failed (1:0/0/1)
    ...

It uses `awk`, a small language for text files. `awk` reads line by line, and
each rule has the form *when this matches, do that*:

```bash
# Each of these replaces the one before, so the last one stays.
/ is ringing/           { result[id] = "gave up while ringing" }
/ answered PJSIP/       { result[id] = "answered" }
/Nobody picked up/      { result[id] = "no answer" }
```

`id` is the `C-` number of the line, and `result[id]` is a box with that name.
The trick is in the order. A phone that rings is first noted as "gave up". If
somebody answers later, the note is replaced. If nothing else comes, it was
true.

A `-` means that none of the rules matched: for example, the call went to a
service and not to a phone. On your server:

```bash
sudo bash exercises/14/calls.sh /var/log/asterisk/full.log
```

The numbers in `failed (1:0/0/1)` are from the log. They mean: one phone called,
of which 0 busy, 0 congested, 1 unavailable.

::: warn
The script searches for sentences. The next version of Asterisk may write them
differently. For statistics and bills, Chapter 21 has a better source: call
records.
:::

::: try-this
Make three calls on your server: one that is answered, one where you hang up
while it rings, and one to 88. Guess the three lines before you run the script.
:::

## Homework

Use `exercises/14/sample-day.log`.

::: homework
### Problem 1 — The same numbers

Calls `C-00000002` and `C-00000008` both end with `(1:0/0/1)`. In one of them
the phone was not connected. What happened in the other one? Which line shows
the difference?

### Problem 2 — Back again

Since when can the warehouse phone be called again? Find the line, and the first
call that proves it.

### Problem 3 — Closed

At 10:59 the store called 5500 and heard that there is no service, in the middle
of the morning. Is this a fault?

### Challenge — Count the results

Print how often each result appears in the list. `sort` and `uniq -c` count
equal lines.
:::

Stuck or finished? Open the
[homework solutions page](14a-complaints-and-the-log-solutions.html).
