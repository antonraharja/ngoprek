# 06a. An account, setting by setting — Homework solutions

Try every problem on your own first. `pjsip show endpoints` shows which parts Asterisk
has found: `InAuth` for the password, `Aor` for the address.

## Problem 1 — Four accounts, four mistakes

**Problem.** Find one mistake in each account and predict what it does.

**How to think about it.** For each account, follow the names: from the endpoint to the
auth, from the endpoint to the aor. Then read every word before an equals sign.

**Worked solution.**

| Account | Mistake | Connects? | Dial 1000 |
|---|---|---|---|
| 111 | The aor is called `111-aor`. | no, `AOR '111' not found` | works |
| 112 | `auth=112` is missing. | yes, with any password | works |
| 113 | `context=ofice` | yes | fails, `not found in context 'ofice'` |
| 114 | `remove_exisiting` | no, `AOR '114' not found` | works |

111 and 114 show the same message for different reasons. The log has one more line for
114, written at the start:

    ERROR[...] config_options.c: Could not find option suitable for category '114' named 'remove_exisiting' at line 86 of /etc/asterisk/hw06a-1.conf

Remove the file and its `#include` line afterwards. 112 is open to everybody.

**Common mistakes.** Calling it finished when all four can dial 1000. 112 could do that
from the beginning.

## Problem 2 — A name that is hard to guess

**Problem.** A different name for the login, and the same number.

**How to think about it.** The endpoint, the aor and the caller ID stay as they are. Only
the auth section knows the login name.

**Worked solution.**

```ini
[101]
type=auth
auth_type=userpass
username=desk-7f3k
password=CHANGE-ME-101
```

On the phone there are now two different fields: the *username* is still 101, and the
*authentication name* (also *auth ID* or *login*) is `desk-7f3k`. If it enters 101 in both,
the log says `Failed to authenticate`. If it enters `desk-7f3k` in both, it says
`No matching endpoint found`.

This makes guessing harder. It does not replace a long password.

**Common mistakes.** Renaming the section as well. Then `auth=101` in the endpoint points
to a section that does not exist. The log says `Couldn't find auth '101'`, and the phone is
refused. That is at least safe, unlike an endpoint without any `auth=`.

## Challenge — The open door

**Problem.** Find the endpoint without a password.

**How to think about it.** Below each `Endpoint:` line there must be an `InAuth:` line. Print
each endpoint with the line below it.

**Worked solution.**

```bash
sudo asterisk -rx "pjsip show endpoints" | grep -A 1 'Endpoint:  [0-9]'
```

Output:

     Endpoint:  111/111                                  Unavailable   0 of inf
         InAuth:  111/111
    --
     Endpoint:  112/112                                  Unavailable   0 of inf
            Aor:  112                                                1

With 80 accounts you do not want to read pairs. `awk` can remember the line before:

```bash
sudo asterisk -rx "pjsip show endpoints" | awk '/Endpoint:  [0-9]/ { e = $2; next } e { if ($1 != "InAuth:") print e; e = "" }'
```

Output:

    112/112

**Common mistakes.** Searching the file for accounts without `password=`. 112 has a
password. Nobody asks for it.

## Done?

You know what each line of an account does. Next, more phones:
[Chapter 7](07-phone-to-phone-calls.html).
