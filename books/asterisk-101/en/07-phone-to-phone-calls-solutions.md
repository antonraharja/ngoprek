# 07. Phone-to-phone calls — Homework solutions

Try every problem on your own first, then compare.

## Problem 1 — A fourth phone

**Problem.** Add the account 104, "Warehouse", in the context
`warehouse`.

**How to think about it.** Every account has the same three parts. Copy
them from 103 and change each place where 103 appears: section names,
`auth`, `aors`, `username`, `callerid`.

**Worked solution.**

```ini
[104]
type=endpoint
context=warehouse
disallow=all
allow=g722,ulaw,alaw
auth=104
aors=104
callerid="Warehouse" <104>

[104]
type=auth
auth_type=userpass
username=104
password=CHANGE-ME-104

[104]
type=aor
max_contacts=1
remove_existing=yes
qualify_frequency=60
```

After `pjsip reload`, `pjsip show endpoints` lists 104.

**Common mistakes.** Leaving one 103 behind. With `aors=103`, calls to the
warehouse ring in the store. With `auth=103`, the phone needs the store's
password.

## Problem 2 — Who may call the warehouse?

**Problem.** The office and the store can call 104. The warehouse can call
101 and 103.

**How to think about it.** Translate each sentence into "context X
contains extension Y". The *caller* decides the context, the *called
phone* is the extension.

**Worked solution.**

```ini
[office]
exten = 104,1,Dial(PJSIP/104,20)
    same = n,Hangup()

[store]
exten = 104,1,Dial(PJSIP/104,20)
    same = n,Hangup()

[warehouse]
exten = 101,1,Dial(PJSIP/101,20)
    same = n,Hangup()

exten = 103,1,Dial(PJSIP/103,20)
    same = n,Hangup()
```

**Common mistakes.** Adding 104 to `[warehouse]`. That would allow the
warehouse to call itself, and nobody else could reach it.

## Challenge — Test every pair

**Problem.** Find out which phone can call which, without calling.

**How to think about it.** A call works if the caller's context contains
the number. `dialplan show NUMBER@CONTEXT` answers that question.

**Worked solution.**

| Caller | 101 | 102 | 103 | 104 |
|---|---|---|---|---|
| 101 (`office`) | yes | yes | yes | yes |
| 102 (`office`) | yes | yes | yes | yes |
| 103 (`store`) | yes | no | no | yes |
| 104 (`warehouse`) | yes | no | yes | no |

For a "no", Asterisk answers:

```bash
sudo asterisk -rx "dialplan show 102@store"
```

Output:

    There is no existence of 102@store extension

**Common mistakes.** Asking `dialplan show 102` without a context. Asterisk
then looks for a *context* named 102, and says that it does not exist.

## Done?

You have a working phone system for an office with four people. Before it
grows, [Chapter 8](08-asterisk-console.html) shows how to look inside it.
