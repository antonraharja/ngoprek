# 06. Hello, Friend — Homework solutions

Try every problem on your own first. Keep the console open while you
work: `sudo asterisk -rvvv`. Most answers are printed there.

## Problem 1 — Break it on purpose

**Problem.** Make three mistakes and write down the message of each.

**How to think about it.** The first two fail before the dialplan is
read, because Asterisk does not accept the phone. The third one fails
*in* the dialplan. So expect two different kinds of messages.

**Worked solution.**

1. Wrong password:

        NOTICE: ... Request 'REGISTER' from '<sip:101@192.168.1.12>' failed for
        '192.168.1.101:5060' ... - Failed to authenticate

2. Unknown username:

        NOTICE: ... Request 'REGISTER' from '<sip:110@192.168.1.12>' failed for
        '192.168.1.101:5060' ... - No matching endpoint found

   The message appears twice. A third line follows, with `Failed to
   authenticate`. The first message is the useful one.

3. Unknown extension:

        NOTICE: ... 101: Call (UDP:192.168.1.101:5060) to extension '1005' rejected
        because extension not found in context 'office'.

**Common mistakes.** Thinking that the phone tells you the difference. Most
phones show the same text for 1 and 2. That is intended: a stranger should
not learn which usernames exist. Only the server's log has the reason.

## Problem 2 — Make 1000 say three things

**Problem.** Play `hello-world`, wait a second, then play `demo-thanks` and
`vm-goodbye`.

**How to think about it.** Each step is one line. The steps run from top to
bottom, so add the new lines between the first `Playback` and `Hangup`.

**Worked solution.**

```ini
[office]
exten = 1000,1,Answer()
    same = n,Wait(1)
    same = n,Playback(hello-world)
    same = n,Wait(1)
    same = n,Playback(demo-thanks)
    same = n,Playback(vm-goodbye)
    same = n,Hangup()
```

Then read the dialplan again:

```bash
sudo asterisk -rx "dialplan reload"
```

**Common mistakes.**

- Forgetting the reload. Asterisk keeps using the old version without any
  message.
- Writing the new lines after `Hangup()`. They are never reached.

## Challenge — Choose your own sound

**Problem.** Let 1000 play a sound of your choice, also from a
subdirectory.

**How to think about it.** `Playback` looks for files in
`/usr/share/asterisk/sounds/en`. The name you give it is the path from
there.

**Worked solution.** Write the name without the ending `.gsm`, with the
subdirectory in front:

    same = n,Playback(digits/7)

**Common mistakes.** Writing `digits/7.gsm`. Asterisk adds the ending
itself and looks for `7.gsm.gsm`. The console says
`File digits/7.gsm does not exist in any format`.

## Done?

Your server answers calls. In [Chapter 7](07-phone-to-phone-calls.html) it
connects two phones.
