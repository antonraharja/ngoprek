# Part 6 mini-project: The support desk

You build a complete support desk, from the first ring to the report for
the boss. It combines almost everything in this part.

## What to build

```flowchart
N a oval 0 0 Customer calls
N b decision 1 0 Office|hours?
N c action 1 1 "We are closed"
N d action 2 0 Menu
N e action 3 0 1: queue|3 minutes at most
N f action 3 1 Voicemail 5500
N g oval 4 0 Talks to support
E a b
E b c label=no
E b d label=yes
E c f
E d e
E d f
E e f route=down
E e g
```

Requirements:

- Customers reach the support desk at 02100001000. Colleagues can try it
  with 2200.
- Outside office hours, the caller hears a prompt and can leave a message.
- During office hours, a menu: 1 for the queue, 2 to leave a message. The
  menu is played three times at most.
- The queue takes at most four callers, for at most three minutes. If
  all phones of the queue are switched off or paused, the caller does not
  wait.
- If nobody answers in time, the caller can leave a message.
- All messages land in one shared mailbox, 5500.
- A report shows for each day how many callers chose the queue, how many of
  them talked to somebody, and how long. A second list shows who reached the
  voicemail.

## Files

In `projects/05-support-desk/` you find one solution:

- `projects/05-support-desk/extensions.d/support.conf`
- `projects/05-support-desk/queues.conf`
- `projects/05-support-desk/voicemail.conf`
- `projects/05-support-desk/report.sql.txt`

There is no starter. Draw the flowchart with the names of your contexts
first. Then write the dialplan, and only then look.

`queues.conf` and `voicemail.conf` replace the files from Chapters 26 and
28. If you want to keep your homework queue and your PINs, copy only the
sections you need into your own files. So that customers get there, change
the number 02100001000 in `/etc/asterisk/extensions.d/incoming.conf`:

        same = n,Goto(support-desk,s,1)

## Hints

- Record the prompts first (Chapter 22). The project files use 20 for the
  menu, 21 for "closed", and 22 for "everyone is busy".
- Put everything in one context. The keys 1 and 2, `s`, `i` and `t` are its
  extensions. An extension may also have a word as its name, for example
  `message`. No caller can dial it.
- Three paths end in voicemail. Write it once and jump there.
- To test it in the evening, change the hours for a moment.
- `joinempty=strict` and `leavewhenempty=strict` keep callers out of a queue
  that nobody can answer. With `no`, a phone that is switched off still
  counts as present.
- For the report: what are `dst` and `dstchannel` when a caller was
  connected, and when not? Make one call of each kind and look at the rows.

## Test list

| Situation | Expected |
|---|---|
| 1, somebody answers | conversation, one row with `talked` |
| 1, nobody answers for three minutes | prompt 22, then voicemail |
| 1, all phones of the queue are paused or off | prompt 22 at once, then voicemail |
| 2 | voicemail |
| No key, three times | voicemail |
| 7 | "invalid", then the menu again |
| On Sunday | prompt 21, then voicemail |

## What you cannot use yet

Nothing is missing. But the system is not protected yet, so keep it in
your own network until you have read the next part.

## Done?

Let somebody call who does not know the system. Do not help. Where do they
hesitate? Improve the prompt, not the caller. Then go on to Part 7:
[Chapter 30](30-securing-the-server.html).
