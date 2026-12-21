# 19a. Patterns for your own numbers

The patterns in Chapter 19 fit one country and end with a dot, which
accepts any length. This page starts with a list of numbers, turns it into
patterns, and lets a script check the result. No call is made, so no
mistake costs money.

The contexts are in `exercises/19/practice/19a-patterns.conf`. No phone
uses them:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/19/practice/19a-patterns.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## First the list

Ask three questions for each kind of number: how does it start, how long
is the shortest one, how long is the longest one?

| Kind | Starts with | Digits | Example |
|---|---|---|---|
| city | 2 to 9 | 7 or 8 | 2000000 |
| mobile | 08 | 10 to 13 | 084000000001 |
| expensive | 0809 | any | 08090000001 |
| international | 00 | any | 00999000000 |

The provider's price list is the best source. It names every group that
has its own price. Do not guess the lengths: look at the rules of the
telephone authority in your country, or count the digits in your last
bills.

::: note
The lengths in this table are an example for this page. Check them before
you use the patterns in an office.
:::

## From the list to patterns

A fixed length needs one `X` for each digit, and one line for each length:

```ini
; City numbers: 7 or 8 digits, the first one from 2 to 9.
[num-local]
exten = _9NXXXXXX,1,NoOp(local, 7 digits)
exten = _9NXXXXXXX,1,NoOp(local, 8 digits)
```

Count aloud: the 9 for the outside line, `N` for the first digit, then six
or seven `X`. For mobile numbers, four lines from `_908XXXXXXXX` to
`_908XXXXXXXXXXX` cover 10 to 13 digits.

Or a dot? Both have a price:

| | Fixed length | Dot at the end |
|---|---|---|
| Number too short | refused at once | refused if below the minimum |
| Number too long | refused at once | sent to the provider |
| A new length appears | you must add a line | works without a change |
| Use it for | kinds whose length you know | international numbers |

`_9NXXXXX.` from Chapter 19 accepts 9200000012345678 as a city number. Most
providers refuse it, and the caller hears an unclear message a few seconds
later. With fixed lengths, your own dialplan says it immediately.

## The pattern that costs the most

```ini
; One pattern for everything. Never do this.
[wide-open]
exten = _9.,1,NoOp(anything)
```

It is in many examples on the internet, because it always works. It also
works for international numbers and for every expensive number. With this
line, the contexts for groups in Chapter 19 have no effect.

## A block must come first

Numbers with 0809 begin like mobile numbers. `_90809X.` is the more
specific pattern, so it should win:

```ini
[num-blocked]
exten = _90809X.,1,NoOp(blocked)

[try-sales]
include = num-blocked
include = num-address-book
include = num-local
include = num-mobile
include = num-refused

; The same, with the block in the wrong place.
[try-wrong]
include = num-local
include = num-mobile
include = num-blocked
include = num-refused
```

Ask for the same number in both:

```bash
sudo asterisk -rx "dialplan show 908090000001@try-sales"
```

Output:

    [ Included context 'num-blocked' created by 'pbx_config' ]
      '_90809X.' =>     1. NoOp(blocked)

```bash
sudo asterisk -rx "dialplan show 908090000001@try-wrong"
```

Output:

    [ Included context 'num-mobile' created by 'pbx_config' ]
      '_908XXXXXXXXX' => 1. NoOp(mobile, 11 digits)

    [ Included context 'num-blocked' created by 'pbx_config' ]
      '_90809X.' =>     1. NoOp(blocked)

In `[try-wrong]` the expensive number is called. The rule from
[10a](10a-which-pattern-wins.html) holds only **within one context**.
Between included contexts, the order of the `include` lines decides, and
the first context with any match wins. So contexts that forbid something
stand at the top, directly after the emergency numbers.

## Numbers from an address book

In the address book of a mobile phone, numbers look like +6284000000001.
A softphone with access to this address book sends them like that: with
`+`, without 9. No pattern with `X` matches.

```ini
[num-address-book]
exten = _+62X.,1,Goto(90${EXTEN:3},1)
```

`${EXTEN:3}` removes `+62`. Then 9 for the outside line and the 0 are added
in front. `Goto` with two parts stays in the current context, and that is
the context of the **phone**, here `try-sales`, not `num-address-book`:

    Executing [+6284000000001@try-sales:1] Goto("...", "9084000000001,1")
    Executing [9084000000001@try-sales:1] NoOp("...", "mobile, 12 digits")

The number starts again from the top with the includes of this phone. Who
may not call mobile numbers may not call them from the address book
either. If you write the context into the `Goto`, you give every phone the
rights of that context.

## Let the script check it

`check-plan.sh` from [12a](12a-permission-levels.html) reads a list with
group, number and the context that must answer. The list for this page is
`exercises/19/practice/19a-plan.txt`:

Output:

    try-sales   9084000000001     num-mobile
    try-sales   9084000000        num-refused
    try-sales   +6284000000001    num-address-book
    try-sales   900999000000      num-refused
    try-sales   908090000001      num-blocked
    try-wrong   908090000001      num-blocked
    wide-open   900999000000      num-refused

```bash
sudo bash exercises/12/check-plan.sh exercises/19/practice/19a-plan.txt
```

Output:

    ...
    WRONG  try-wrong 908090000001: expected num-blocked, found num-mobile
    ok     try-sales 5501 num-refused
    WRONG  wide-open 900999000000: expected num-refused, found wide-open
    2 wrong

The two mistakes are there on purpose. The rest must say `ok`.

Choose the numbers for your own list like this:

1. One normal number of each kind.
2. The shortest and the longest one.
3. One digit less than the shortest, and one more than the longest.
4. At least one number of each kind that a group must **not** dial.

Number 4 is the most important one. A number that does not work is
reported by your colleagues within an hour. A number that works and should
not is reported by the bill.

::: try-this
Remove the line for 13 digits from `[num-mobile]` and reload. Which line of
the plan catches it? If none does, what is missing in the plan?
:::

## Homework

::: homework
### Problem 1 — Another country

Write the plan for an office in North America.
`exercises/19/homework/19a-01-north-america.conf` describes the kinds of
numbers, and `exercises/19/homework/19a-01-plan.txt` is the list for the
check.

### Problem 2 — Read the patterns

Which numbers does each pattern accept, and what is wrong with it?

1. `_9X.` for city numbers
2. `_9[2-9]XXXXXX!` for city numbers with 7 digits
3. `908XXXXXXXX` for mobile numbers
4. `_900.` for international numbers, included for the store, "because they
   need a PIN anyway"

### Challenge — Check the real plan

Write a list for the contexts `office`, `store` and `warehouse` from
Chapter 19, with at least 12 lines. Add one city number that is far too
long. What does the check find?
:::

Stuck or finished? Open the
[homework solutions page](19a-patterns-for-your-numbers-solutions.html).
