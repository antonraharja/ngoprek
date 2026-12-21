# 10b. Working with values

Variables hold numbers that were dialled, results, and counters. This page
shows how to cut them, calculate with them, compare them, and what happens
when one is empty. Most mistakes in a dialplan are mistakes with values,
so each section shows the wrong form too.

The examples are in `exercises/10/practice/10b-variables.conf`. Most
of them only print to the console:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/10/practice/10b-variables.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Cut a number into parts

`${NAME:start:length}` from Chapter 10 has more forms. 4101 prints them
for the number 084000000001:

| Written | Meaning | Result |
|---|---|---|
| `${NUMBER}` | all of it | `084000000001` |
| `${NUMBER:1}` | skip 1 | `84000000001` |
| `${NUMBER:0:4}` | the first 4 | `0840` |
| `${NUMBER:4:4}` | skip 4, take 4 | `0000` |
| `${NUMBER:-4}` | the last 4 | `0001` |
| `${NUMBER:0:-4}` | without the last 4 | `08400000` |
| `${LEN(${NUMBER})}` | how many characters | `12` |

Read the numbers as *skip* and *take*. A minus sign counts from the end.

In Asterisk a phone number is a **text**, not a quantity. The 0 at the
front belongs to it. Never calculate with a phone number: `$[084 + 0]` is
84, and the 0 is gone.

## A number in two forms

The same mobile number can be written as 084000000001 or, with the country
code of Indonesia, as 6284000000001. 4104 accepts both and makes the
first form out of them:

```ini
exten = _4104X.,1,Set(NUMBER=${EXTEN:4})
    same = n,ExecIf($["${NUMBER:0:2}" = "62"]?Set(NUMBER=0${NUMBER:2}))
    same = n,NoOp(The number to dial is ${NUMBER})
    same = n,Answer()
    same = n,SayDigits(${NUMBER})
    same = n,Hangup()
```

`ExecIf(condition?application)` runs one application if the condition is
true. Unlike `GotoIf`, it does not jump. Chapter 13 uses it again.

Dial 4104 and then 6284000000001:

    -- Executing [41046284000000001@office:1] Set("PJSIP/101-0000001a", "NUMBER=6284000000001") in new stack
    -- Executing [41046284000000001@office:2] ExecIf("PJSIP/101-0000001a", "1?Set(NUMBER=084000000001)") in new stack
    -- Executing [41046284000000001@office:3] NoOp("PJSIP/101-0000001a", "The number to dial is 084000000001") in new stack

Look at step 2. The value is already replaced before `ExecIf` runs. The
console shows the line as Asterisk saw it.

The method works for every such task: cut off the beginning, compare it,
put something else in front of the rest.

## Calculate

`$[ ... ]` calculates. Without it, you only have text:

| Written, with `A=7` | Result |
|---|---|
| `$[${A} + 3]` | `10` |
| `$[${A} * 3]` | `21` |
| `$[${A} / 2]` | `3.5` |
| `$[${A} % 2]` | `1`, the rest after dividing |
| `${A} + 3` | `7 + 3` |

The last line is the usual mistake. `Set(TRY=${TRY} + 1)` does not give 2
but the text `1 + 1`, and the loop from [09a](09a-labels-and-loops.html)
never ends as planned.

`%` answers the question "every second one?". `$[${COUNT} % 2]` is 1 for
odd numbers and 0 for even ones.

## Compare

A comparison gives `1` for true and `0` for false:

| Written | Meaning |
|---|---|
| `$["${A}" = "${B}"]` | equal |
| `$["${A}" != "${B}"]` | not equal |
| `$[${A} > 5]` | greater. Also `<`, `>=`, `<=`. |
| `$[${A} > 5 & ${A} < 10]` | both |
| `$[${A} = 1 \| ${A} = 7]` | at least one of them |

Quotes decide *how* Asterisk compares. 4102 shows it with 7 and 10:

    -- Executing [4102@office:6] NoOp("PJSIP/101-00000018", "7 > 10 as numbers: 0") in new stack
    -- Executing [4102@office:7] NoOp("PJSIP/101-00000018", "7 > 10 as texts: 1") in new stack

With quotes, both are texts and are sorted as in a dictionary: 7 comes
after 10, because 7 comes after 1. So:

- **Texts** (`DIALSTATUS`, phone numbers, names): with quotes, and only
  `=` and `!=`.
- **Quantities** (counters, seconds): without quotes for `>` and `<`.

## Empty values

A variable that was never set is empty. 4103 shows what that does:

    -- Executing [4103@office:1] NoOp("PJSIP/101-00000019", "The value is: []") in new stack
    -- Executing [4103@office:2] NoOp("PJSIP/101-00000019", "with quotes: 0") in new stack
    -- Executing [4103@office:3] NoOp("PJSIP/101-00000019", "is it empty: 1") in new stack
    -- Executing [4103@office:4] NoOp("PJSIP/101-00000019", "a default: nobody") in new stack
    WARNING[...]: ast_expr2.fl: ast_yyerror():  syntax error: syntax error, unexpected '=', expecting $end; Input:
     = BUSY
     ^
    -- Executing [4103@office:5] NoOp("PJSIP/101-00000019", "without quotes: ") in new stack

In the last line, `$[${NOTSET} = BUSY]` became `$[ = BUSY]`. There is
nothing on the left side, so it is not a valid question. The call goes on,
the condition counts as false, and only the warning tells you. That is why
the book writes quotes around texts everywhere.

Two useful forms:

| Written | Use |
|---|---|
| `$["${X}" = ""]` | Is it empty? |
| `${IF($["${X}" = ""]?nobody:${X})}` | The value, or `nobody` if it is empty. |

`IF(condition?yes:no)` is a function. It gives back one of two texts, and
you can use it in the middle of a line. A counter that may be empty gets a
0 in front, `$[0${X} + 1]`: nothing becomes 0, and 7 becomes 07, which is
still 7.

::: warn
Names are case-sensitive, and a typing mistake gives an empty value
without any message. If a condition never becomes true, print the variable
with `NoOp([${X}])` first.
:::

## Values for the whole dialplan

`PHONE` in Chapter 10 belongs to one call. A value that is the same for
all calls belongs to `[globals]` in `/etc/asterisk/extensions.conf`:

```ini
[globals]
RING_SECONDS=20
```

Every extension can then use it:

    same = n,Dial(PJSIP/${PHONE},${RING_SECONDS})

To ring for 25 seconds, you change one line and reload. Print all global
variables with:

```bash
sudo asterisk -rx "dialplan show globals"
```

Use capital letters and a name that says what the number means.
`RING_SECONDS` explains itself, `T1` does not.

::: try-this
Call 4101, 4102 and 4103 and cover the console with your hand. Write down
for each line what you expect, then compare. Every difference is
something that this page can explain.
:::

## Homework

::: homework
### Problem 1 — On paper

`NUM=02100001000` and `N=12`. What is the result?

1. `${NUM:0:3}`
2. `${NUM:-4:2}`
3. `$[${N} % 5]`
4. `$["${N}" > "9"]`
5. `${LEN(${NUM:3})}`

### Problem 2 — From 0 to 62

The other direction of 4104: 3105 and a number that starts with 0 becomes
a number that starts with 62. Every other number stays as it is.
`exercises/10/homework/10b-01-add-country-code.conf`.

### Challenge — 12 hours

310615 says 3, 310608 says 8, 310612 and 310600 say 12.
`exercises/10/homework/10b-02-twelve-hours.conf`.
:::

Stuck or finished? Open the
[homework solutions page](10b-working-with-values-solutions.html).
