# 10b. Working with values — Homework solutions

Try every problem on your own first. You can check problem 1 with a test
extension that has one `NoOp` for each line.

## Problem 1 — On paper

**Problem.** Five expressions with `NUM=02100001000` and `N=12`.

**How to think about it.** For `:`, count characters: first skip, then
take. For `$[ ]`, look at the quotes first.

**Worked solution.**

1. `021`
2. `10`. Go back four characters from the end, to `1000`, and take two.
3. `2`. 12 is two times 5, and 2 is left.
4. `0`. With quotes these are texts, and `1` comes before `9`.
5. `8`. Without the first three characters, eight are left.

**Common mistakes.** Answering 1 in number 4. As quantities, 12 is
greater than 9. The quotes change the question.

## Problem 2 — From 0 to 62

**Problem.** Replace a 0 at the front by 62.

**How to think about it.** Compare the first character. If it is 0, put 62
in front of everything after it.

**Worked solution.**

```ini
[office]
exten = _3105X.,1,Set(NUMBER=${EXTEN:4})
    same = n,ExecIf($["${NUMBER:0:1}" = "0"]?Set(NUMBER=62${NUMBER:1}))
    same = n,NoOp(The number is ${NUMBER})
    same = n,Answer()
    same = n,SayDigits(${NUMBER})
    same = n,Hangup()
```

Test it with 3105084000000001, which gives 6284000000001, and with
310562840, which stays 62840.

**Common mistakes.** Using `${EXTEN:0:1}` in the condition. The first
character of `EXTEN` is the 3 of 3105.

## Challenge — 12 hours

**Problem.** Say an hour from 00 to 23 on a clock with 12 hours.

**How to think about it.** 15 and 3 differ by 12, so the rest after
dividing by 12 is almost the answer. It is wrong for 0 and 12, where the
rest is 0 and the clock shows 12.

**Worked solution.**

```ini
[office]
exten = _3106XX,1,Set(HOUR=$[${EXTEN:4} % 12])
    same = n,ExecIf($[${HOUR} = 0]?Set(HOUR=12))
    same = n,Answer()
    same = n,SayNumber(${HOUR})
    same = n,Hangup()
```

**Common mistakes.** Subtracting 12 when the hour is greater than 12. This
is right for 13 to 23 and for 12, and wrong for 00.

## Done?

The dialplan no longer repeats itself. The accounts still do. That is the
topic of [Chapter 11](11-files-and-templates.html).
