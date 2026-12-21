# 08. The Asterisk console — Homework solutions

Try every problem on your own first. Tab twice shows what can follow the
words you have typed.

## Problem 1 — Three questions

**Problem.** Find the address of phone 101, the codecs of phone 102, and
the number of calls since the start.

**How to think about it.** The first is about a phone that is connected
*now*, so it is a contact. The second is a setting, so it belongs to the
endpoint. The third is about Asterisk as a whole, and those commands start
with `core show`.

**Worked solution.**

1. `pjsip show contacts`. The address follows the `@`.
2. `pjsip show endpoint 102`, in the line `allow`: `(g722|ulaw|alaw)`.
3. `core show channels` ends with `... calls processed`, and
   `core show uptime` says how long Asterisk has been running.

**Common mistakes.** Looking for the codecs in `pjsip.conf`. That is the
file. Asterisk uses what it read at the last reload, which can be
different.

## Problem 2 — Read the manual

**Problem.** Find the difference between `Wait` and `WaitExten`, and the
`Dial` option for hold music.

**How to think about it.** The synopsis gives the purpose in one line. The
options are listed under `[Arguments]`, one letter each.

**Worked solution.**

1. `Wait` does nothing for some seconds and then goes to the next step.
   `WaitExten` waits for the caller to press keys, and then jumps to the
   extension that was typed.
2. The option is `m`: `Dial(PJSIP/102,20,m)`. With a name in parentheses,
   `m(company)`, it uses that music class. Chapter 23 sets one up.

**Common mistakes.** Putting the option in the place of the time. The
arguments are separated by commas and have a fixed order. To leave the
time empty, keep its comma: `Dial(PJSIP/102,,m)`.

## Challenge — A small monitor

**Problem.** Show the number of active calls every two seconds.

**How to think about it.** Build it in three steps: the command that shows
the calls, the filter that keeps one line, then the repetition.

**Worked solution.**

```bash
sudo watch -n 2 'asterisk -rx "core show channels" | grep "active call"'
```

**Common mistakes.** Forgetting the outer quotes. Without them, `watch`
gets only the part before the `|`, and the filter is applied to its
screen.

## Done?

Part 2 ends here. Before you write a longer dialplan, protect what you
have: the [Part 2 project](project-01-config-backup.html) is a backup.
