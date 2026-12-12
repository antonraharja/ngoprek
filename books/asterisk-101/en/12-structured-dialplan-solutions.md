# 12. A structured dialplan — Homework solutions

Try every problem on your own first. `dialplan show 88@lobby` tells you
what a phone in `[lobby]` would get, so you do not need a phone there.

## Problem 1 — A phone in the lobby

**Problem.** A context that can call 5501 and 86 and nothing else.

**How to think about it.** Including `[internal]` would allow all phones,
so the two numbers must be written one by one. But their steps exist
already. `Goto(context,extension,priority)` continues the call there.

**Worked solution.**

```ini
[lobby]
exten = 5501,1,Goto(internal,5501,1)
exten = 86,1,Goto(services,86,1)
include = invalid
```

**Common mistakes.** Copying the steps of 86 into `[lobby]`. It works, until
somebody changes the echo test in one place and not in the other.

## Problem 2 — Wrong order

**Problem.** Find out why 88 does not work in `[meeting-room]`.

**How to think about it.** The context includes `services`, so 88 is in
there. Something else must match first. `dialplan show 88@meeting-room`
lists the matches in order, and `invalid` is at the top.

**Worked solution.**

```ini
[meeting-room]
include = internal
include = services
include = invalid
```

**Common mistakes.** Expecting that 88 wins because it is more specific
than `_X.`. That is true within one context, not between two includes.

## Challenge — A safer plan

**Problem.** Write `phones.conf` for your own office plan.

**How to think about it.** One context for each row of your table, one
include for each "yes", and `invalid` at the end.

**Worked solution.** There is no single answer. If two groups have the
same includes today, ask whether that will stay so. The store and the
office are equal in this chapter, but from Chapter 19 on only one of them
may call mobile numbers. If two groups are equal for good, one context is
enough.

**Common mistakes.** Creating one context per *phone*. Groups are easier to
check. With twenty contexts, nobody notices a wrong line.

## Done?

You can now read off who may call what. Next, the dialplan learns to
decide by time and to remember things:
[Chapter 13](13-logic.html).
