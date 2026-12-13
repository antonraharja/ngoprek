# 27a. Two levels, opening hours and wrong keys — Homework solutions

Try every problem on your own first. Follow the calls in the console: the part
after `@` is the menu in which the caller is.

## Problem 1 — Find the mistakes

**Problem.** Four mistakes in a menu.

**How to think about it.** Go through it as three callers: one who presses 1,
one who presses nothing, and one with bad intentions.

**Worked solution.**

1. `WaitExten` is missing after `Background`. Whoever does not press a key
   during the prompt is disconnected at its end.
2. Nothing counts the rounds. `i` goes back to `again` for ever, and after you
   have added `WaitExten`, so does `t`. A machine can occupy the line all day.
3. `include = services`: a stranger can dial `*80` and log in to the queue, or
   `*74` and close the office.
4. The prompt begins directly after `Answer()`. Without `Wait(1)`, the first
   word is often lost.

`Hangup` without parentheses is not a mistake. Asterisk accepts it.

**Common mistakes.** Finding only number 1, because you hear it. Number 3 does
not disturb any honest caller.

## Problem 2 — Two languages

**Problem.** One menu, two languages.

**How to think about it.** The menus differ only in the name of the sound. Put
the part that differs into a variable, and write the menu once.

**Worked solution.**

```ini
[services]
exten = 3275,1,Answer()
    same = n,Wait(1)
    same = n,Set(HOME_MENU=menu-language)
    same = n,Goto(menu-language,s,1)

[menu-language]
exten = s,1,Set(L=1)
    same = n,Background(recordings/prompt-40)
    same = n,WaitExten(5)
exten = 1,1,Goto(menu-two,s,1)
exten = 2,1,Set(L=2)
    same = n,Goto(menu-two,s,1)
exten = i,1,Goto(1,1)
exten = t,1,Goto(1,1)

[menu-two]
exten = s,1,Set(TRIES=0)
    same = n(again),Set(TRIES=$[${TRIES} + 1])
    same = n,GotoIf($[${TRIES} > 3]?bye,1)
    same = n,Background(recordings/prompt-4${L})
    same = n,WaitExten(5)
exten = 1,1,Goto(services,2100,1)
exten = 0,1,Goto(internal,5501,1)
include = menu-common
```

`HOME_MENU` is the language menu here, so `*` from `menu-common` leads back to
the choice of the language without any new line.

**Common mistakes.** Writing two complete menus. It works, until you change a
key and forget one of them.

## Challenge — Good customers skip the menu

**Problem.** Some numbers go directly to a person, but only when the office is
open.

**How to think about it.** In `[front-door]`, the lines after `open` run only
during opening hours. `go` is reached by everybody.

**Worked solution.** Between `open` and `go`:

        same = n(open),Set(HOME_MENU=menu-open)
        same = n,Set(DIRECT=${DB(direct/${CALLERID(num)})})
        same = n,GotoIf($["${DIRECT}" != ""]?internal,${DIRECT},1)
        same = n(go),Goto(${HOME_MENU},s,1)

Enter a customer with `database put direct 084000000001 5502`.

**Common mistakes.** Trusting the number. A caller ID can be forged, so this
is a convenience and not a proof of who is calling. Nothing that costs money
may depend on it.

## Done?

Your callers find their way by day and by night. At night there should also be
somebody who listens: [Chapter 28](28-voicemail.html).
