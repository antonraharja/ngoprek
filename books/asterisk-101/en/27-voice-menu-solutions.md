# 27. A voice menu — Homework solutions

Try every problem on your own first. If a key does nothing, look at the
console. It tells you in which context Asterisk looked for it.

## Problem 1 — Draw your own

**Problem.** Draw the menu of your office.

**How to think about it.** Start with the calls you really get. What do
the first three people ask for on a Monday morning? Those are your keys.

**Worked solution.** There is no single one. Check your drawing: does every
box have a way out? Is there a path for "wrong key" and for "no key"? Can
somebody who does nothing at all reach a person, or does the call end?

**Common mistakes.** A circle without an exit, for example "wrong key: play
the menu again" without counting.

## Problem 2 — Two levels

**Problem.** A menu with opening hours and a second menu for offices.

**How to think about it.** The key 1 means different things in the two
menus. So each menu needs its own context.

**Worked solution.**

```ini
[services]
exten = 3272,1,Goto(info-menu,s,1)

[info-menu]
exten = s,1,Answer()
    same = n,Wait(1)
    same = n(menu),Background(recordings/prompt-10)
    same = n,WaitExten(5)
    same = n,Hangup()

exten = 1,1,Playback(hours)
    same = n,SayNumber(8)
    same = n,SayNumber(17)
    same = n,Goto(s,menu)

exten = 2,1,Goto(offices-menu,s,1)

exten = i,1,Playback(invalid)
    same = n,Goto(s,menu)

[offices-menu]
exten = s,1,Background(recordings/prompt-11)
    same = n,WaitExten(5)
    same = n,Hangup()

exten = 1,1,Goto(internal,5501,1)
exten = 2,1,Goto(internal,5503,1)
exten = *,1,Goto(info-menu,s,menu)

exten = i,1,Playback(invalid)
    same = n,Goto(s,1)
```

`Goto(info-menu,s,menu)` jumps to a label in another context.

**Common mistakes.** Writing `Goto(s,menu)` in the second context to go
back. Without a context, it looks for the label where it is, and does not
find it.

## Challenge — Closed

**Problem.** A different menu outside office hours.

**How to think about it.** Everybody who calls from outside passes
`[ivr-main]`. The time must be checked there, before the prompt. 5500 is
only one of several ways out of the menu. If you checked there, callers
would first listen to a menu that does not work.

**Worked solution.** Directly after `Wait(1)`:

        same = n,GotoIfTime(08:00-17:00,mon-fri,*,*?open)
        same = n,Goto(ivr-closed,s,1)
        same = n(open),Set(TRIES=0)

`[ivr-closed]` is a small menu of its own with two keys.

**Common mistakes.** Only changing the prompt. The keys of the open menu
would still work, and callers would wait in an empty queue.

## Done?

The menu leads callers to people. When there is nobody, they can leave a
message: [Chapter 28](28-voicemail.html).
