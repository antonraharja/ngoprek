# 19. Calls to the outside — Homework solutions

Try every problem on your own first. `dialplan show NUMBER@CONTEXT` is the
quickest way to check a pattern.

## Problem 1 — Which context?

**Problem.** Find the context and the permitted phones for five numbers.

**How to think about it.** Remove the 9 in your head and look at the
beginning: 11, 00, 08, another 0, or no 0 at all.

**Worked solution.**

1. 9118: `out-emergency`. Everybody.
2. 900999000000: `out-international`. Only the office, with the PIN.
3. 93000000: `out-local`. Office and store.
4. 9022000001: `out-long-distance`, area code 022. Only the office.
5. 5601: `to-branch`. Office and store.

**Common mistakes.** Sending number 1 to `out-local`. `_9NXXXXX.` needs a
digit from 2 to 9 after the 9, and at least eight digits in total.

## Problem 2 — Toll-free

**Problem.** Let every phone dial numbers that start with 0800.

**How to think about it.** The pattern begins with 9, then 0800. Then the
context must be included for every group, including the warehouse.

**Worked solution.**

```ini
[out-toll-free]
exten = _90800XXXX.,1,Gosub(dial-out,s,1(${EXTEN:1}))
    same = n,Hangup()
```

In `phones.conf`, add `include = out-toll-free` to all three contexts,
above `invalid`.

**Common mistakes.** Placing it below `invalid`, where it is never
reached.

## Problem 3 — Not too long

**Problem.** Limit a call to 60 seconds with a warning at 20.

**How to think about it.** `Dial` has an option for this, `L`. Its manual
says that both numbers are in milliseconds and separated by a colon.

**Worked solution.**

```ini
[services]
exten = 3193,1,Set(CALLERID(num)=${OUR_NUMBER})
    same = n,Dial(PJSIP/02100001234@provider,60,L(60000:20000))
    same = n,Hangup()
```

**Common mistakes.** Writing `L(60:20)`. The call ends after 60
milliseconds.

## Challenge — A second provider

**Problem.** Use a second provider when the first one fails.

**How to think about it.** `BUSY` and `NOANSWER` come from the person you
called. A second attempt would only ring them again. `CHANUNAVAIL` means
the provider cannot be reached, `CONGESTION` that it could not complete
the call.

**Worked solution.** After the first `Dial` in `[dial-out]`, the two
results `BUSY` and `NOANSWER` already jump away. What is left is a failure
of the provider. So the new lines go directly above the label `full`. The result of
the second attempt is checked in the same way:

        same = n,GotoIf($["${DIALSTATUS}" = "NOANSWER"]?noanswer)
        same = n,Dial(PJSIP/${ARG1}@provider2,60)
        same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
        same = n,GotoIf($["${DIALSTATUS}" = "NOANSWER"]?noanswer)
        same = n(full),Playback(all-circuits-busy-now)

**Common mistakes.** Adding the second `Dial` directly after the first. A
busy number would be called twice, through both providers.

## Done?

Calls leave the house under control. If your building still has analog
phones or lines, continue with [Chapter 20](20-dahdi-cards.html).
Otherwise go directly to the
[Part 5 project](project-04-two-offices.html).
