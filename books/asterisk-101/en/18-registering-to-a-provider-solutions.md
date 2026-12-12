# 18. Registering with a provider — Homework solutions

Try every problem on your own first. To test an incoming call, use the
phone at the practice provider. For problem 2 and the challenge, the
provider must also know the new numbers: copy its extension 02100001000,
and let it dial `PJSIP/customer1/sip:02100001001@192.168.1.12`.

## Problem 1 — Which section?

**Problem.** Find the section that belongs to each of four problems.

**How to think about it.** Which step fails: logging in, recognising the
caller, agreeing on the sound, or finding the address?

**Worked solution.**

1. `auth`, or `client_uri` in `registration`.
2. `identify`: the call comes from an address that is not listed.
3. `endpoint`: the `allow` line.
4. Three of them: `server_uri` in `registration`, `contact` in `aor`, and
   `match` in `identify`. `from_domain` too, if it contains the address.

**Common mistakes.** Changing only `server_uri` in number 4. The
registration succeeds, and calls still go to the old address.

## Problem 2 — A second number

**Problem.** Let 02100001001 ring the store.

**How to think about it.** It is another extension in the context in which
calls from the provider arrive. The steps for ringing 5503 exist already.

**Worked solution.**

```ini
[from-provider]
exten = 02100001001,1,NoOp(Outside call from ${CALLERID(num)} to the store)
    same = n,Goto(internal,5503,1)
```

The number is exact, so it wins against `_X.` in the same context.

**Common mistakes.** Writing `Dial(PJSIP/103)` again. It works, but the
store loses its call forwarding on this number.

## Challenge — Hidden callers

**Problem.** Refuse callers without a number.

**How to think about it.** Two values mean "hidden": nothing at all, and
the word `anonymous`. Each gets its own test. Both jump to the same label.

**Worked solution.**

```ini
[from-provider]
exten = 02100001002,1,NoOp(Call from "${CALLERID(num)}")
    same = n,GotoIf($["${CALLERID(num)}" = ""]?hidden)
    same = n,GotoIf($["${CALLERID(num)}" = "anonymous"]?hidden)
    same = n,Goto(internal,5501,1)
    same = n(hidden),Playback(privacy-unident)
    same = n,Hangup()
```

**Common mistakes.** Leaving out the quotes in the comparison. With an
empty number, `$[ = ]` is an error, and it happens exactly in the case you
want to catch.

## Done?

The world can call you. Calling the world costs money, so it needs rules
first: [Chapter 19](19-outbound-routes.html).
