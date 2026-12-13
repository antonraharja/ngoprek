# 07a. Dial in detail — Homework solutions

Try every problem on your own first. The console shows the `Dial` line exactly as Asterisk
understood it. Compare it with what you wanted to say.

## Problem 1 — What is wrong here?

**Problem.** Find the mistake in three lines.

**How to think about it.** Take each line apart at the commas: whom, how long, options. Then
ask for each part whether it has the right form and the right unit.

**Worked solution.**

1. `L` counts in milliseconds. The console says `Setting call duration limit to 0.060
   seconds`, and the call ends as soon as somebody answers. A minute is `L(60000)`.
2. `g` is in the place of the time. The console says `Invalid answer timeout specified`. The
   phone rings without a limit, and the option has no effect. Right is `Dial(PJSIP/102,,g)`.
3. Each phone needs its own driver: `PJSIP/102&PJSIP/103`. Without it, the call ends at once,
   and not even 102 rings.

**Common mistakes.** Thinking that number 1 cannot be wrong because the phone rings. It fails
only after the answer.

## Problem 2 — First one, then the other

**Problem.** Two phones, and two options for the second.

**How to think about it.** Nothing needs to be tested: the second `Dial` runs only if the first
found nobody. Options are written one after the other, without a comma.

**Worked solution.**

```ini
[office]
exten = 3075,1,NoOp(Office Two, then the store)
    same = n,Dial(PJSIP/102,10)
    same = n,Dial(PJSIP/103,15,A(beep)L(120000))
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

When the store answers:

    -- Setting call duration limit to 120.000 seconds.
    -- PJSIP/103-0000001c answered PJSIP/101-0000001a
    -- <PJSIP/103-0000001c> Playing 'beep.gsm' (language 'en')

**Common mistakes.** `A(beep),L(120000)`. The comma ends the options, and the limit is lost.

## Challenge — How long was it?

**Problem.** Say the number of seconds after the call.

**How to think about it.** The dialplan has to go on after the call, so you need `g`. The number is
in `ANSWEREDTIME`.

**Worked solution.**

```ini
[office]
exten = 3076,1,NoOp(Say the seconds)
    same = n,Dial(PJSIP/102,20,g)
    same = n,SayNumber(${ANSWEREDTIME})
    same = n,Hangup()
```

The caller hears nothing in two cases:

- The caller hangs up first.
- Nobody answered. `ANSWEREDTIME` is empty, and the console says `SayNumber requires an
  argument (number)`. With `GotoIf` from Chapter 9 you can give this case its own message.

**Common mistakes.** Using `DIALEDTIME`. It also contains the seconds of ringing.

## Done?

Your calls have an order, a limit and an end. Continue with the
[Asterisk console](08-asterisk-console.html).
