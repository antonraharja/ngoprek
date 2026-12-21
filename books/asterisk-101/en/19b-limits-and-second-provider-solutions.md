# 19b. Limits, personal PINs and a second provider — Homework solutions

Try every problem on your own first. For the tests, lower the limits, for
example to two calls a day.

## Problem 1 — Read the log

**Problem.** Explain four kinds of lines and choose a reaction.

**How to think about it.** Ask for each line: is it a person, an attack, or
a fault? The time and the number of lines help more than the text.

**Worked solution.**

1. Somebody tries PINs at night from the store. Each line stands for up to
   three attempts. Find out who was in the building. If nobody was, the
   account of 103 is in the wrong hands: change its password.
2. The first provider has been down since 09:00. The calls work through the
   second one, so nobody complains. Call the provider, and watch the prices
   of the second one.
3. Perhaps a second call is part of this person's work. Ask, and raise the
   limit for this phone if there is a reason.
4. A wrong number, dialled once. Nothing to do.

**Common mistakes.** Ignoring number 2 because everything works. If the
second provider fails too, there is no third one.

## Problem 2 — Calls for one day

**Problem.** Count the calls of each phone and stop at 20.

**How to think about it.** The number must survive the end of the call, so
it belongs into AstDB. If the date is part of the key, every day starts
with a new counter.

**Worked solution.**

```ini
[globals]
MAX_CALLS_PER_DAY=20

[services]
exten = _3195NXXXXX.,1,NoOp(${CALLERID(num)} wants ${EXTEN:4})
    same = n,Set(KEY=calls/${STRFTIME(,,%Y%m%d)}/${CALLERID(num)})
    same = n,Set(COUNT=${IF(${DB_EXISTS(${KEY})}?${DB(${KEY})}:0)})
    same = n,GotoIf($[${COUNT} >= ${MAX_CALLS_PER_DAY}]?refuse)
    same = n,Set(DB(${KEY})=$[${COUNT} + 1])
    same = n,Gosub(dial-out,s,1(${EXTEN:4}))
    same = n,Hangup()
    same = n(refuse),Log(WARNING,${CALLERID(num)} has used ${COUNT} outside calls today, wanted ${EXTEN:4})
    same = n,Playback(all-circuits-busy-now)
    same = n,Hangup()
```

With a limit of two, the third call:

Output:

    WARNING[4163][C-00000038] Ext. 31952000005: 5501 has used 2 outside calls today, wanted 2000005

```bash
sudo asterisk -rx "database show calls"
```

Output:

    /calls/20261212/5501                              : 2

**Common mistakes.** Forgetting the old days. Each day leaves one entry for
each phone. Delete them from time to time:
`database deltree calls/20261212`.

## Challenge — The wrong number

**Problem.** Do not try the second provider for a number that does not
exist.

**How to think about it.** The decision belongs between `Dial` and the
label `failed`, like the one for `BUSY`.

**Worked solution.** One line after the test for `NOANSWER`, and one
answer at the end:

        same = n,GotoIf($["${HANGUPCAUSE}" = "1"]?nonumber)
        ...
        same = n(nonumber),Playback(cannot-complete-as-dialed)
        same = n,Return()

**Common mistakes.** Testing for `CHANUNAVAIL` in place of the cause. Then
a provider that cannot be reached is never replaced by the second one.

## Done?

Your calls to the outside have limits, names and a second way. Continue
with [Chapter 20](20-dahdi-cards.html) for analog lines, or with the
[Part 5 project](project-04-two-offices.html).
