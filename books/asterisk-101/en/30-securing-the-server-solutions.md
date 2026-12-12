# 30. Securing the server — Homework solutions

Try every problem on your own first.

## Problem 1 — Read the rules

**Problem.** Decide which connections the firewall allows.

**How to think about it.** Three things matter: the direction, the address
of the sender, and the port. What no rule allows is refused, but only for
traffic that comes *in* to the server.

**Worked solution.**

1. Allowed: "SIP from the office".
2. Refused. The address is not in 192.168.1.0/24.
3. Allowed: "SIP from the provider".
4. Not affected. This traffic does not go to the phone server at all.

**Common mistakes.** Expecting the firewall of one server to protect the
whole office. It protects the server on which it runs.

## Problem 2 — Find the hole

**Problem.** Find the danger in a context for incoming calls.

**How to think about it.** Follow the include. What does `office` contain?
Everything the office can dial, including outside calls.

**Worked solution.** If the provider passes on the number that was
dialled, or somebody sends a call to the server that looks as if it came
from the provider, the caller can reach every number that the office can,
such as a mobile phone or another country. It costs your money. Remove the
include and refuse the rest:

    [from-provider]
    exten = 02100001000,1,Goto(ivr-main,s,1)
    exten = _X.,1,Hangup(1)

**Common mistakes.** Saying "our provider only sends our own number". That
may be so today. The dialplan must be safe when it is not.

## Challenge — Your own list

**Problem.** A checklist of ten lines.

**How to think about it.** Each line needs a command whose output is either
right or wrong. "Are the passwords good?" is not a check. "Does `grep
CHANGE-ME` print nothing?" is one.

**Worked solution.** The script
`projects/06-office-pbx/check.sh` checks sixteen things. Compare your list
with it. Two lines that a script cannot check: the limits at your provider,
and whether you can restore the backup.

**Common mistakes.** A list that is so long that nobody uses it twice.

## Done?

The server is closed to strangers. But inside your network and on the way
to the phones at home, anybody can still listen. Continue with
[Chapter 31](31-encrypted-calls.html).
