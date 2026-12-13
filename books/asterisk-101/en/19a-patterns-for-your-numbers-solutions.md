# 19a. Patterns for your own numbers — Homework solutions

Try every problem on your own first. The check needs no phone and no
provider, so repeat it after every change.

## Problem 1 — Another country

**Problem.** Write patterns for a numbering plan with fixed lengths.

**How to think about it.** Write each number with the 9 in front and
replace the free digits. Then decide the order: toll-free and expensive
numbers have the same form as national ones, so they come first.

**Worked solution.**

```ini
[na-emergency]
exten = 911,1,NoOp(emergency)
exten = 9911,1,Goto(911,1)

[na-blocked]
exten = _91900NXXXXXX,1,NoOp(blocked)

[na-toll-free]
exten = _91800NXXXXXX,1,NoOp(toll-free)
exten = _91888NXXXXXX,1,NoOp(toll-free)

[na-national]
exten = _91NXXNXXXXXX,1,NoOp(national)

[na-international]
exten = _9011ZXXXXX.,1,NoOp(international)
```

The includes of `[na-office]` follow in the same order, with `na-refused`
at the end. The check says `0 wrong`.

**Common mistakes.** Putting `na-national` above `na-blocked`. Every
national number works, and so does every expensive one. Only the line with
919005550123 finds it.

## Problem 2 — Read the patterns

**Problem.** Find the mistake in four patterns.

**How to think about it.** Try one number that should match and one that
should not.

**Worked solution.**

1. It accepts everything that starts with 9 and has at least three digits,
   also international numbers.
2. `!` accepts any rest. Numbers with 8, 9 or 20 digits match too.
3. The underscore is missing. Without it, this is not a pattern but the
   extension with the name `908XXXXXXXX`, which nobody can dial.
4. `_900.` starts the same way as `_900ZXXXXX.`, but it is wider. The main
   problem is the reason: a PIN that everybody in the store knows is no
   protection. Who does not need a kind of number should not have the
   context.

**Common mistakes.** Overlooking number 3. `dialplan show` lists it
without any complaint.

## Challenge — Check the real plan

**Problem.** Test the contexts of Chapter 19 with your own list.

**How to think about it.** Go through the table in "Who may call what"
column by column, and write one line for each permission **and** for each
missing one.

**Worked solution.** One possible list is
`exercises/19/homework/solutions/19a-02-office-plan.txt`. The check finds one line:

    WRONG  store 9200000012345678: expected invalid, found out-local
    1 wrong

This is the dot in `_9NXXXXX.`. To correct it, replace the line in
`[out-local]` by two lines with a fixed length.

**Common mistakes.** Writing only numbers that should work. Such a list
gives `0 wrong` for `[wide-open]` too.

## Done?

You know which numbers leave the office. Who may call them, how often, and
through which provider is the subject of
[19b](19b-limits-and-second-provider.html).
