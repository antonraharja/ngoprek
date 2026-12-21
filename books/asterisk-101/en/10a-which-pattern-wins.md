# 10a. Which pattern wins

In a real dialplan, a number often matches several patterns. Chapter 10
said that the most specific one wins. This page explains what "specific"
means, shows how to ask Asterisk, and how to choose numbers so that the
question does not come up.

The contexts are in `exercises/10/practice/10a-pattern-test.conf`. No
phone uses them. They are only there for `dialplan show`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/10/practice/10a-pattern-test.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Six patterns for one number

```ini
[pattern-test]
exten = _X.,1,NoOp(anything with two or more digits)
exten = _5X.,1,NoOp(5 and at least two more)
exten = _55XX,1,NoOp(55 and two digits)
exten = _550X,1,NoOp(550 and one digit)
exten = _550[1-4],1,NoOp(5501 to 5504)
exten = 5501,1,NoOp(exactly 5501)
```

5501 matches all of them. Ask which one is used:

```bash
sudo asterisk -rx "dialplan show 5501@pattern-test"
```

Output:

      '5501' =>         1. NoOp(exactly 5501)
      '_550[1-4]' =>    1. NoOp(5501 to 5504)
      '_550X' =>        1. NoOp(550 and one digit)
      '_55XX' =>        1. NoOp(55 and two digits)
      '_5X.' =>         1. NoOp(5 and at least two more)
      '_X.' =>          1. NoOp(anything with two or more digits)

`dialplan show` lists every match in the order in which Asterisk would
take them. **The first line is the one that runs.** In the file, the order
was the other way round. The order in the file does not matter.

Other numbers drop out of the list from the top:

| Number | First match | Why the ones above do not match |
|---|---|---|
| 5501 | `5501` | |
| 5504 | `_550[1-4]` | it is not 5501 |
| 5507 | `_550X` | 7 is not in `[1-4]` |
| 5512 | `_55XX` | the third digit is not 0 |
| 55012 | `_5X.` | it has five digits, the others four |
| 12 | `_X.` | it does not start with 5 |

## The rule

Compare two patterns from the left, character by character. At the first
place where they differ, the one that **allows fewer characters** wins.
What comes after that place does not count any more.

From strong to weak:

| Character | Allows |
|---|---|
| a digit, such as `5` | 1 character |
| a set, such as `[1-4]` | as many as it lists |
| `N` | 8 |
| `Z` | 9 |
| `X` | 10 |
| `.` | any rest, at least one character |
| `!` | any rest, also none |

In `_550[1-4]` and `_550X`, the first three characters are equal. At the
fourth place, four possibilities stand against ten.

"From the left" matters. Which one wins for 5501?

```ini
[pattern-test-2]
exten = _5X01,1,NoOp(5X01)
exten = _55XX,1,NoOp(55XX)
```

Most people say `_5X01`, because it has three fixed digits and the other
one has only two. Asterisk says:

```bash
sudo asterisk -rx "dialplan show 5501@pattern-test-2"
```

Output:

      '_55XX' =>        1. NoOp(55XX)
      '_5X01' =>        1. NoOp(5X01)

The second character decides: `5` is stronger than `X`. The `01` at the
end is never compared.

::: try-this
Cover the second column and decide for each pair which pattern wins. Then
write the pairs into a test context and ask Asterisk.

| Pair | Winner |
|---|---|
| `_55.` and `_55XX` | `_55XX`, at the third character |
| `_5N1` and `_5X1` | `_5N1`, 8 against 10 |
| `_9X.` and `_90X.` | `_90X.`, at the second character |
:::

## Sets are lists of characters

A set in square brackets stands for **one** character:

| Set | Matches | Does not match |
|---|---|---|
| `_[135]` | 1, 3, 5 | 13 |
| `_[1-3]` | 1, 2, 3 | 4 |
| `_[1-38]` | 1, 2, 3, 8 | 7, 38 |

`[1-38]` does not mean "from 1 to 38". It is the range 1 to 3, and the 8.
For 1 to 38 you need three patterns: `_Z` for 1 to 9, `_[12]X` for 10 to
29, and `_3[0-8]` for 30 to 38.

This is the general method for a range that does not end at a round
number: cut it into pieces in which only the last digits change.

| Range | Patterns |
|---|---|
| 200 to 299 | `_2XX` |
| 200 to 249 | `_2[0-4]X` |
| 200 to 255 | `_2[0-4]X`, `_25[0-5]` |

## Choose numbers that do not overlap

If each first digit has one meaning, you never need the rule:

| First digit | Meaning | Pattern |
|---|---|---|
| 2 | groups and queues | `_2XXX` |
| 5 | colleagues | `_55XX` |
| 6 | conference rooms | `_61XX` |
| 7, 8 | services | `_7X`, `_8X` |
| 9 | a number outside | `_9X.` |

The rest of the book follows this plan. Two rules keep it tidy:

- Do not give a colleague a number that starts with 9. The 9 is for calls
  to the outside.
- Reserve more than you need. An office with 30 people takes 5500 to 5599,
  not 5501 to 5530.

Overlaps are useful in one case: a general rule with an exception. `_55XX`
rings a phone, and `5555` is the lift, which is answered by another
company. The exact number wins, so the exception needs no extra condition.

## Before you trust a pattern

Test with more than the number you think of:

1. A number in the middle of the range.
2. The first and the last one.
3. The numbers right before and after the range. They must **not** match.
4. A number with one digit more, and with one digit less.

For `_550[1-4]` these are 5502, 5501, 5504, 5500, 5505, 55011 and 550.
One line of shell asks for all of them and prints only the winner:

```bash
for n in 5502 5501 5504 5500 5505 55011 550; do echo "$n:"; sudo asterisk -rx "dialplan show $n@pattern-test" | grep -m 1 "=>"; done
```

`grep -m 1` stops after the first match. The first three numbers must show
`_550[1-4]` or the exact `5501`, the others something else.

## Homework

::: homework
### Problem 1 — Who wins?

A context contains `_0X.`, `_08X.`, `_0[27]1X.`, `_021X.` and `_0N1X.`.
Write down for each number which patterns match, and which one wins.

1. 0210000
2. 0840000
3. 0710000
4. 0550000

### Problem 2 — The telephone in the lift

5500 to 5549 are colleagues, 5550 to 5559 meeting rooms, 5555 is the
lift. Every other number must not exist.
`exercises/10/homework/10a-01-overlap.conf`.

### Challenge — From 17 to 128

Write as few patterns as possible for the numbers 17 to 128.
:::

Stuck or finished? Open the
[homework solutions page](10a-which-pattern-wins-solutions.html).
