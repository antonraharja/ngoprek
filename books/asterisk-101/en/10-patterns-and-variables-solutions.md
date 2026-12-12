# 10. Patterns and variables — Homework solutions

Try every problem on your own first. For the paper problems, you can check
yourself by writing the pattern into a test context and asking
`dialplan show NUMBER@CONTEXT`.

## Problem 1 — What matches?

**Problem.** Decide which of 5501, 5510, 55010, 0211234, 911 and 110 match
five patterns.

**How to think about it.** Put the number under the pattern, character by
character. Unless the pattern ends with `.` or `!`, both must have the
same length.

**Worked solution.**

1. `_55XX`: 5501 and 5510.
2. `_550[1-5]`: 5501.
3. `_0.`: 0211234.
4. `_[1-9]1X`: 911 and 110.
5. `_55X.`: 5501, 5510 and 55010.

**Common mistakes.** Thinking that 55010 matches `_55XX` because it starts
the same way. It has one digit too many. For number 5, forgetting that
`.` needs at least one character: `_55X.` matches from four digits on.

## Problem 2 — Write the pattern

**Problem.** Write patterns for four descriptions.

**How to think about it.** Write two or three of the numbers below each
other. Columns that never change are literal digits. Columns that change
become `X` or a set in brackets.

**Worked solution.**

1. `_2XXX`
2. `_330[1-38]`. The set contains the range 1 to 3, and 8.
3. `_08XXXXXXXX` for ten digits, and the same with one, two and three more
   `X`. Four patterns in total.
4. `_*72XXXX`

**Common mistakes.** Solving number 3 with `_08.`. It is shorter, but also
accepts numbers that are too short or too long, and a mistake while
dialling goes out to the provider.

## Problem 3 — Say it back

**Problem.** 310 followed by four digits says these four digits.

**How to think about it.** Three fixed digits and four that change give
the pattern. To get the last four, skip the first three.

**Worked solution.**

```ini
[office]
exten = _310XXXX,1,Answer()
    same = n,Wait(1)
    same = n,SayDigits(${EXTEN:3})
    same = n,Hangup()
```

**Common mistakes.** Forgetting the underscore. Asterisk then waits for
somebody to dial the letters.

## Challenge — Who is calling?

**Problem.** 3104 gives phone 101 a different answer than everybody else.

**How to think about it.** Compare the caller's number with 101 and jump
to a label if they are equal. Everyone else continues with the next line.

**Worked solution.**

```ini
[office]
exten = 3104,1,Answer()
    same = n,Wait(1)
    same = n,GotoIf($["${CALLERID(num)}" = "101"]?desk)
    same = n,Playback(tt-monkeys)
    same = n,Hangup()
    same = n(desk),Playback(hello-world)
    same = n,Hangup()
```

**Common mistakes.** Forgetting `Hangup()` before the label. After the
monkeys, the call would go on and play `hello-world` as well.

## Done?

The dialplan became shorter. `pjsip.conf` did not: it still has three
sections for each phone. That is the subject of
[Chapter 11](11-files-and-templates.html).
