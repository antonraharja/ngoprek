# 10. Patterns and variables

With fifty phones, you do not want to write fifty extensions that only
differ in one number. A **pattern** describes many numbers at once, and
**variables** tell you which one was dialled.

## Patterns

An extension that starts with an underscore is a pattern:

| Character | Matches |
|---|---|
| `X` | one digit from 0 to 9 |
| `Z` | one digit from 1 to 9 |
| `N` | one digit from 2 to 9 |
| `[14-6]` | one of the characters listed: 1, 4, 5 or 6 |
| `.` | one or more characters of any kind, only at the end |
| `!` | zero or more characters, only at the end |
| any other | itself |

Examples:

| Pattern | Matches | Does not match |
|---|---|---|
| `_55XX` | 5500 to 5599 | 550, 55001 |
| `_550[1-4]` | 5501 to 5504 | 5505 |
| `_9ZXXXXXX` | 9 and seven digits, the first of them not 0 | 90234567 |
| `_0X.` | 0, a digit, and at least one more | 01 |

Without the underscore, `55XX` is not a pattern. It would be the extension
with the letters X.

If several extensions match, Asterisk takes the **most specific** one, not
the first one in the file. An exact number wins against a pattern, and
`_550X` wins against `_55XX`.

::: warn
Do not use the pattern `_.`. It also matches internal extensions that
Asterisk uses itself, such as `h` for a call that ended. Use `_X.` for
"anything that starts with a digit".
:::

## Variables about the call

| Variable | Value |
|---|---|
| `${EXTEN}` | the number that was dialled |
| `${CONTEXT}` | the current context |
| `${CHANNEL}` | the name of the channel, such as `PJSIP/101-00000000` |
| `${CALLERID(num)}` | the number of the caller |
| `${CALLERID(name)}` | the name of the caller |

The last two are **functions**: a name with an argument. In the dialplan
they are used like variables.

Parts of a value are cut out with colons:

    ${EXTEN:start:length}

`start` is the number of characters to skip. A negative start counts from
the end. Without `length`, you get everything to the end. This extension
in `exercises/10/extensions.d/10-patterns.conf` prints the possibilities:

```ini
; Show how ${EXTEN} is cut up. Dial 7 and any digits, and watch the console.
exten = _7X.,1,NoOp(EXTEN is ${EXTEN})
    same = n,NoOp(without the first digit: ${EXTEN:1})
    same = n,NoOp(the first three digits: ${EXTEN:0:3})
    same = n,NoOp(the last two digits: ${EXTEN:-2})
    same = n,NoOp(with 62 in front: 62${EXTEN:1})
    same = n,Answer()
    same = n,SayDigits(${EXTEN:1})
    same = n,Hangup()
```

Dial 7081234:

    Executing [7081234@office:1] NoOp("PJSIP/101-00000000", "EXTEN is 7081234")
    Executing [7081234@office:2] NoOp("PJSIP/101-00000000", "without the first digit: 081234")
    Executing [7081234@office:3] NoOp("PJSIP/101-00000000", "the first three digits: 708")
    Executing [7081234@office:4] NoOp("PJSIP/101-00000000", "the last two digits: 34")
    Executing [7081234@office:5] NoOp("PJSIP/101-00000000", "with 62 in front: 62081234")

## One extension for all phones

From now on, people dial four digits, 5501 for phone 101, 5502 for phone
102, and so on. The accounts keep their names. One pattern handles all of
them:

```ini
; 5501 rings phone 101, 5502 rings phone 102, and so on.
exten = _55XX,1,NoOp(Call from ${CALLERID(num)} to ${EXTEN})
    same = n,Set(PHONE=1${EXTEN:2})
    same = n,Dial(PJSIP/${PHONE},20)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

For 5502:

1. `${EXTEN:2}` skips two characters of 5502 and leaves `02`.
2. `PHONE` becomes `1` followed by `02`, which is `102`.
3. `Dial` calls `PJSIP/102`.

A new phone 105 now needs an account and nothing else in the dialplan.
5505 works already. (From Chapter 12 on, only extensions that exist can be
dialled.)

## Three kinds of variables

- **Channel variables** belong to one call and disappear with it:
  `Set(PHONE=102)`.
- **Global variables** are written in `[globals]` of `extensions.conf` and
  are the same for every call. Use them for values that appear in many
  places, for example the number of the office.
- **Functions** such as `CALLERID()` read or change something inside
  Asterisk. `Set(CALLERID(name)=Support)` changes the name that the
  called phone shows.

Names of variables are case-sensitive. `${Phone}` and `${PHONE}` are two
different ones. A variable that does not exist gives an empty text and no
error.

## Install it

The two dialplan files use the same extensions, so remove the old one:

    $ sudo install -o asterisk -g asterisk -m 640 exercises/10/extensions.d/10-patterns.conf /etc/asterisk/extensions.d/
    $ sudo rm /etc/asterisk/extensions.d/09-basics.conf
    $ sudo asterisk -rx "dialplan reload"

::: try-this
Ask Asterisk which extension a number would use, without calling:
`dialplan show 5502@office`, `dialplan show 7081234@office`,
`dialplan show 1234@office`.
:::

::: note
When the dialplan consists of several files, the file name in the output
of `dialplan show` is correct, but the line number counts on from one
file to the next.
:::

## More on this chapter

Two pages go deeper, with more examples and homework:

- [10a Which pattern wins](10a-which-pattern-wins.html)
- [10b Working with values](10b-working-with-values.html)

## Homework

The first two problems are on paper.

::: homework
### Problem 1 — What matches?

Which of the numbers 5501, 5510, 55010, 0211234, 911 and 110 does each
pattern match?

1. `_55XX`
2. `_550[1-5]`
3. `_0.`
4. `_[1-9]1X`
5. `_55X.`

### Problem 2 — Write the pattern

1. All numbers from 2000 to 2999.
2. The numbers 3301, 3302, 3303 and 3308.
3. Every number that starts with 08 and has ten to thirteen digits. One
   pattern is not enough.
4. `*72` followed by exactly four digits.

### Problem 3 — Say it back

310 followed by four digits reads these four digits back.
`exercises/10/homework/01-say-it-back.conf`.

### Challenge — Who is calling?

3104 plays `hello-world` for phone 101 and `tt-monkeys` for everybody
else. `exercises/10/homework/02-who-is-calling.conf`.
:::

Stuck or finished? Open the
[homework solutions page](10-patterns-and-variables-solutions.html).
