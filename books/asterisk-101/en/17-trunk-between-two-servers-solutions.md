# 17. A trunk between two servers — Homework solutions

Try every problem on your own first. Draw the servers as two boxes and the
call as a line through them.

## Problem 1 — Trace one call

**Problem.** Follow a call from phone 201 to 5502.

**How to think about it.** On each server, ask: in which context does the
call arrive, and which extension matches?

**Worked solution.**

1. Branch: phone 201 has `context=office`. `[office]` includes `internal`
   and `to-main`. `_55XX` in `[to-main]` matches.
2. Branch: `Dial(PJSIP/5502@main,30)`.
3. Main office: the request comes from 192.168.1.22, so `identify` gives
   it to the endpoint `branch`, with the context `from-branch`.
4. Main office: `[from-branch]` includes `internal`. `_550[1-4]` matches.
5. Main office: `Gosub(ring-phone,...)`, then `Dial(PJSIP/102,20)`.

**Common mistakes.** Letting the call arrive in `[office]` of the main
server. The context belongs to the endpoint through which a call *enters*.

## Problem 2 — A second branch

**Problem.** Write the main server's side for a branch at 192.168.1.32.

**How to think about it.** Copy the files of the first branch and replace
three things: the name, the address, the digits.

**Worked solution.**

```ini
[branch2]
type=endpoint
context=from-branch2
disallow=all
allow=g722,ulaw,alaw
direct_media=no
aors=branch2

[branch2]
type=aor
contact=sip:192.168.1.32:5060
qualify_frequency=60

[branch2]
type=identify
endpoint=branch2
match=192.168.1.32

; ---- extensions.d/branch2.conf ----
[to-branch2]
exten = _57XX,1,NoOp(Call from ${CALLERID(num)} to branch 2: ${EXTEN})
    same = n,Dial(PJSIP/${EXTEN}@branch2,30)
    same = n,Hangup()

[from-branch2]
include = internal
```

Include `to-branch2` in `[office]` and `[store]`.

**Common mistakes.** Changing the address in `contact` and forgetting
`match`. Calls to the branch work, calls from it are refused.

## Challenge — Branch to branch

**Problem.** Let the main server connect calls between two branches.

**How to think about it.** A call from branch 1 arrives in `from-branch`.
For it to continue to branch 2, that context must contain 57XX.

**Worked solution.**

    [from-branch]
    include = internal
    include = to-branch2

    [from-branch2]
    include = internal
    include = to-branch

Branch 1 also needs `_57XX` in its `[to-main]`. There is no loop, because
each context only sends calls to the *other* branch. A call to 56XX from
branch 1 finds nothing in `from-branch` and is refused.

**Common mistakes.** Including both `to-branch` and `to-branch2` in both
contexts. It works, until one of the branches sends unknown numbers back to
the main office as well. Then a wrong number goes round in circles.

## Done?

Two offices are connected. The next trunk goes to the rest of the world:
[Chapter 18](18-registering-to-a-provider.html).
