# 13b. Subroutines — Homework solutions

Try every problem on your own first.

## Problem 1 — Goto or Gosub?

**Problem.** Choose the right kind of jump.

**How to think about it.** Ask whether anything happens *after* it at the
place where you came from.

**Worked solution.**

1. `Goto`. The call stays with the support team.
2. `Gosub`. After the log, the call still has to be made.
3. `Goto`. The message ends the call.
4. `Gosub`, with `Return(yes)` and `Return(no)`.

**Common mistakes.** Using `Gosub` everywhere because it can do more. Then
a reader looks for the way back, and there is none.

## Problem 2 — Is it forwarded?

**Problem.** A subroutine that answers yes or no, and an extension that
uses the answer.

**How to think about it.** The subroutine knows nothing about sounds. It
looks into the database and returns a word. The extension knows nothing
about the database.

**Worked solution.**

```ini
[services]
exten = _3137550[1-4],1,Answer()
    same = n,Gosub(is-forwarded,s,1(${EXTEN:4}))
    same = n,GotoIf($["${GOSUB_RETVAL}" = "yes"]?on)
    same = n,Playback(call-forwarding&de-activated)
    same = n,Hangup()
    same = n(on),Playback(call-forwarding&activated)
    same = n,Hangup()

[is-forwarded]
exten = s,1,GotoIf($["${DB(forward/${ARG1})}" = ""]?no)
    same = n,Return(yes)
    same = n(no),Return(no)
```

**Common mistakes.** Using `${EXTEN}` inside the subroutine. There it is
`s`. That is why the number is handed over as an argument.

## Challenge — Three mistakes

**Problem.** 3138 should say 5, 10, 5.

**How to think about it.** Read the `Gosub` line in the console first. If
the argument does not arrive, nothing after it can be right.

**Worked solution.**

```ini
[services]
exten = 3138,1,Answer()
    same = n,Set(NUMBER=5)
    same = n,SayNumber(${NUMBER})
    same = n,Gosub(double,s,1(${NUMBER}))
    same = n,SayNumber(${GOSUB_RETVAL})
    same = n,SayNumber(${NUMBER})
    same = n,Hangup()

[double]
exten = s,1,Set(LOCAL(NUMBER)=$[${ARG1} * 2])
    same = n,Return(${NUMBER})
```

1. The argument was written after a comma instead of in parentheses.
2. Without `LOCAL()`, the subroutine changes the `NUMBER` of the caller,
   and the last number is wrong.
3. `Return()` without a value gives back nothing.

**Common mistakes.** Stopping when 10 is spoken. Without `LOCAL()` you hear
5, 10, 10.

## Done?

The subroutines on this page read the database. The next page looks at
the database itself: [13c](13c-astdb.html).
