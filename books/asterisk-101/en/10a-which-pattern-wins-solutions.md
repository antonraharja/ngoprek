# 10a. Which pattern wins — Homework solutions

Try every problem on your own first. You can check all of them with a test
context and `dialplan show NUMBER@CONTEXT`.

## Problem 1 — Who wins?

**Problem.** Decide between `_0X.`, `_08X.`, `_0[27]1X.`, `_021X.` and
`_0N1X.`.

**How to think about it.** First cross out the patterns that do not match.
Then compare the rest from the left. All begin with 0, so the second
character decides.

**Worked solution.**

| Number | Matches | Winner |
|---|---|---|
| 0210000 | `_021X.`, `_0[27]1X.`, `_0N1X.`, `_0X.` | `_021X.`: one digit at the second place |
| 0840000 | `_08X.`, `_0X.` | `_08X.` |
| 0710000 | `_0[27]1X.`, `_0N1X.`, `_0X.` | `_0[27]1X.`: 2 possibilities against 8 and 10 |
| 0550000 | `_0X.` | `_0X.` |

**Common mistakes.** Letting 0840000 match `_0N1X.`. 8 is in `N`, but the
third character has to be a 1.

## Problem 2 — The telephone in the lift

**Problem.** Three groups in 55XX, and nothing else.

**How to think about it.** Colleagues have 0 to 4 at the third place, the
rooms have a 5. The lift is an exception among the rooms, so an exact
number is enough.

**Worked solution.**

```ini
[hw10a]
exten = _55[0-4]X,1,NoOp(a colleague)
exten = _555X,1,NoOp(a meeting room)
exten = 5555,1,NoOp(the lift)
```

`dialplan show 5560@hw10a` answers `There is no existence of 5560@hw10a
extension`.

**Common mistakes.** Writing `_55XX` for the colleagues. It works for all
numbers in the text, but 5560 to 5599 exist as well.

## Challenge — From 17 to 128

**Problem.** Cover 17 to 128 and nothing else.

**How to think about it.** Go up from 17 and take the largest piece that
fits each time: to the end of the ten, to the end of the hundred, and then
down to the last piece.

**Worked solution.** Four patterns:

| Pattern | Numbers |
|---|---|
| `_1[7-9]` | 17 to 19 |
| `_[2-9]X` | 20 to 99 |
| `_1[01]X` | 100 to 119 |
| `_12[0-8]` | 120 to 128 |

`_NX` is another way to write `_[2-9]X`.

**Common mistakes.** Forgetting that patterns with two and with three
characters never compete. `_1[7-9]` cannot take 170.

## Done?

You know which line runs. The next page is about the values inside it:
[10b](10b-working-with-values.html).
