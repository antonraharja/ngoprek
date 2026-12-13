# 12a. Permission levels — Homework solutions

Try every problem on your own first. `dialplan show NUMBER@CONTEXT` tells
you for each answer whether it is right.

## Problem 1 — Read the levels

**Problem.** Follow a number through nested includes.

**How to think about it.** Go into each include completely before you take
the next one. Write the names down in the order in which you enter them.

**Worked solution.**

1. `big-office`, `level-3`, `level-2`, `level-1`, `front-desk` (no match
   for 5502), then `internal`, which matches.
2. `front-desk`, because `level-1` is included first. The caller does not
   notice. It jumps to `internal` and the phone rings in the same way.
3. All that use a level: `big-lobby`, `big-warehouse`, `big-store` and
   `big-office`. The office had `services` before, so nothing changes
   there. The lobby can now use 77 and leave recordings.

**Common mistakes.** Forgetting `big-store` in number 3. It gets
`services` at any time now, and the time in its own include no longer has
an effect.

## Problem 2 — The meeting room

**Problem.** Every colleague and 86, no other service.

**How to think about it.** `level-2` is right for the colleagues.
`level-3` would be too much. So 86 needs a small context, like the one for
the front desk.

**Worked solution.**

```ini
[echo-only]
exten = 86,1,Goto(services,86,1)

[big-meeting-room]
include = level-2
include = echo-only
include = invalid
```

**Common mistakes.** Writing `exten = 86` directly into
`[big-meeting-room]`. It works, but then the next group needs a copy. A
context with a name can be included again.

## Challenge — Your own plan

**Problem.** Check the contexts of Chapter 12 with the script.

**How to think about it.** Take the includes in `phones.conf` and choose
one number from each context, and one that must be refused.

**Worked solution.** One possible file:

    office      5502    internal
    office      88      services
    office      12345   invalid
    store       88      services
    store       9084000000001  invalid
    warehouse   5501    internal
    warehouse   88      invalid

**Common mistakes.** Checking only what works. The lines with `invalid`
are the important ones. Keep the file. In Chapter 19, when numbers outside
exist, the store must still be refused when it dials the mobile number
9084000000001.

## Done?

The dialplan knows *who* is calling. In
[Chapter 13](13-logic.html) it learns to look at the clock.
