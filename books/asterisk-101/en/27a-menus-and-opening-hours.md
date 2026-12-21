# 27a. Two levels, opening hours and wrong keys

Chapter 27 has one menu. This page builds the next size: a menu for the day,
one for the night, and a second level that both share. The difficult part is
not the keys. It is to keep the same lines from being copied into every
menu.

The file is `exercises/27/practice/27a-menus.conf`. Its first lines contain the
text for five prompts. Record them with 7530 to 7534 (Chapter 22), then:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/27/practice/27a-menus.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## The map

```flowchart
N a oval 0 1 Call arrives
N b decision 1 1 Open?
N c action 2 0 menu-open
N d action 2 2 menu-closed
N e action 3 0 1: queue|0: front desk
N f action 3 1 menu-info
N g action 3 2 1: emergency
N h action 4 1 1: hours|2: address
E a b
E b c label=yes
E b d label=no
E c e
E c f label=2
E d f label=2
E d g
E f h
```

Draw such a map before you write the first line. Each menu becomes a context.
In every menu, `*` goes back to the first menu and `#` repeats the prompt.

## One door

All callers come in through `[front-door]`. Only this context knows the
opening hours:

```ini
[front-door]
exten = s,1,Answer()
    same = n,Wait(1)
    same = n,Set(HOME_MENU=menu-closed)
    same = n,GotoIf(${DB_EXISTS(office/closed)}?go)
    same = n,GotoIfTime(08:00-16:59,mon-fri,*,*?open:go)
    same = n(open),Set(HOME_MENU=menu-open)
    same = n(go),Goto(${HOME_MENU},s,1)
```

The variable `HOME_MENU` stays with the call. "Back to the beginning" is then
the same line in every menu, by day and by night. It begins with *closed*, so a
mistake in the conditions leads to the closed menu and not to an empty
office. `office/closed` is the night switch `*74` from
[13c](13c-astdb.html).

## What all menus share

A wrong key, no key, `*` and `#` mean the same everywhere. They are in one
context:

```ini
[menu-common]
exten = *,1,Goto(${HOME_MENU},s,1)
exten = #,1,Goto(s,again)
exten = i,1,Playback(invalid)
    same = n,Goto(s,again)
exten = t,1,Goto(s,again)
exten = bye,1,Log(NOTICE,${CALLERID(num)} chose nothing in ${CONTEXT})
    same = n,Playback(vm-goodbye)
    same = n,Hangup()
```

and every menu includes it:

```ini
[menu-info]
exten = s,1,Set(TRIES=0)
    same = n(again),Set(TRIES=$[${TRIES} + 1])
    same = n,GotoIf($[${TRIES} > 3]?bye,1)
    same = n,Background(recordings/prompt-31)
    same = n,WaitExten(5)
exten = 1,1,Gosub(count-key,s,1(${CONTEXT},${EXTEN}))
    same = n,Playback(recordings/prompt-32)
    same = n,Goto(s,1)
exten = 2,1,Gosub(count-key,s,1(${CONTEXT},${EXTEN}))
    same = n,Playback(recordings/prompt-33)
    same = n,Goto(s,1)
include = menu-common
```

Why does `Goto(s,again)` find the right menu? It names no context, so it
stays in the current one. With `include`, the current context is the one where
the call *is*, not the one where the line is written. The console shows it:

    -- Executing [i@menu-open:1] Playback("PJSIP/103-000000e4", "invalid") in new stack
    -- Executing [i@menu-open:2] Goto("PJSIP/103-000000e4", "s,again") in new stack
    -- Executing [s@menu-open:3] GotoIf("PJSIP/103-000000e4", "0?bye,1") in new stack

`i@menu-open`, although the line is in `[menu-common]`. A subroutine with
`Gosub` is different: it does change the context.

`Goto(s,again)` after a wrong key keeps the count of `TRIES`. `Goto(s,1)`
after a right one starts again at zero. Somebody who listens to the address
twice has not done anything wrong.

## Test every path

You do not have to come back at night. 4272 takes a moment of the year 2026,
as in [13a](13a-opening-hours.html): month, day, hour, minute. 4271 takes the
real time.

| Dial | Keys | Where does it end? |
|---|---|---|
| 427212141000 (Monday, 10:00) | 1 | queue 2100 |
| 427212141000 | 2, 1, `*`, 0 | opening hours, back, front desk |
| 427212141000 | nothing | after 27 seconds: "goodbye" |
| 427212141000 | 7, `#`, 0 | "invalid", the menu twice, front desk |
| 427212142000 (20:00) | 2, `*`, 1 | address menu, back to the *closed* menu, emergency |
| 427212141000 after `*74` | nothing | the closed menu, at ten in the morning |

Nothing at all is the most important test. A machine that dials you by
mistake presses no key. With a prompt of four seconds, each round takes
nine. Then:

    NOTICE[5153][C-00000063] Ext. bye: 5503 chose nothing in menu-open

Many of these lines for real customers mean that they do not understand the
prompt, or that their keys do not arrive.

## Which keys do people use?

`count-key` adds one to a counter in AstDB:

```ini
[count-key]
exten = s,1,Set(KEY=menu/${ARG1}/${ARG2})
    same = n,Set(DB(${KEY})=$[${IF(${DB_EXISTS(${KEY})}?${DB(${KEY})}:0)} + 1])
    same = n,Return()
```

After the tests:

```bash
sudo asterisk -rx "database show menu"
```

Output:

    /menu/menu-closed/1                               : 2
    /menu/menu-closed/2                               : 1
    /menu/menu-info/1                                 : 1
    /menu/menu-open/0                                 : 2
    /menu/menu-open/1                                 : 1
    /menu/menu-open/2                                 : 1

Look at it after a month. The key with the largest number belongs to the front
of the prompt. A key that nobody presses can go. If most callers press
0, they do not find what they want in the menu.

## The waiting key

Chapter 27 adds `include = internal` to the menu, so that callers can dial 5502
directly. It has a price. We pressed 5 and nothing else:

| Menu | Key 5 | Key 1 |
|---|---|---|
| without `internal` | "invalid" at once | at once |
| with `internal` | "invalid" after about 5 seconds | at once |

5 could be the beginning of 5502, so Asterisk waits for more. The caller hears
nothing during this time. If your menu has an option 5, it will always feel
slow. Use the first digit of your extensions for nothing else, or shorten the
wait at the beginning of the menu:

    same = n,Set(TIMEOUT(digit)=2)

Two seconds between two digits are enough for most people, but not for all.

::: warn
`menu-common` is included in every menu, so every stranger reaches what is in
it. Never include a context there for convenience. `*` and `#` are keys of
the menu here. `*74`, the night switch, stays out of reach.
:::

::: try-this
Let the menu close at 16:00 on Fridays. In how many places do you change
something? Test Friday 15:59 and 16:00 with 4272.
:::

## Homework

::: homework
### Problem 1 — Find the mistakes

This menu has four mistakes. What does the caller notice?

    [menu-shop]
    exten = s,1,Answer()
        same = n(again),Background(recordings/prompt-50)
    exten = 1,1,Goto(services,2100,1)
    exten = 2,1,Playback(recordings/prompt-51)
        same = n,Hangup
    exten = i,1,Goto(s,again)
    exten = t,1,Goto(s,again)
    include = services

### Problem 2 — Two languages

3275 asks for the language first: 1 for English, 2 for Indonesian. Then comes
**one** menu that plays the prompt of this language.
`exercises/27/homework/27a-02-languages.conf`.

### Challenge — Good customers skip the menu

A customer whose number is in AstDB, in the family `direct`, should reach one
extension immediately, without a menu. At night they get the closed menu like
everybody else. Which lines, and where?
:::

Stuck or finished? Open the
[homework solutions page](27a-menus-and-opening-hours-solutions.html).
