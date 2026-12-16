# 26. A security review — Homework solutions

## Problem 1 — Classify the starter

**How to think about it.** Go through the categories one by one and ask,
for each route of the app, whether it falls into that category. Write
down only what you proved with a request.

**Worked solution.** A complete list, with the commands from the chapter:

| Finding | Category | Severity | Proof |
|---|---|---|---|
| Titles in the list are not escaped | Injection (XSS) | High | `curl -s localhost:4000/ \| grep onerror` |
| `sort` is pasted into `ORDER BY` | Injection (SQL) | Critical | the `CASE WHEN ...` request returns `integer overflow` for a right guess |
| `/raw` skips the visibility check | Access control (IDOR) | High | `curl -s localhost:4000/snippets/1/raw` without a cookie |
| `next` is not checked | Redirect | Medium | login with `next=https://evil.example.net/` answers `303 https://evil.example.net/` |
| `/debug/vars` prints config and environment | Information disclosure | High | `curl -s localhost:4000/debug/vars` |
| Export key in the source and in `.env` | Secret | High | `grep -rn sk-fake .` and the `/export?key=...` request |
| Database errors in responses | Information disclosure | Medium | `curl -s "localhost:4000/?sort=nosuchcol"` |
| No origin check on POST | Cross-site request | Low | cross-site `POST /snippets/2/delete` with a cookie answers `303` |
| Unknown names fail 100 times faster | Authentication | Low | timed logins for `ana` and `nobody` |
| No limit on login attempts | Authentication | Medium | fifty wrong passwords, fifty `401` |

The last three are older than the weekend; Problem 2 is about them.

Severities are a judgement. A reasonable rule: **critical** gives an
attacker data or control without any help from a user; **high** does
the same for one class of data, or with a little help (a user who opens
the home page); **medium** needs a user to be tricked, or leaks
information that helps another attack; **low** is defence in depth.

**Common mistake.** Listing the XSS twice, once for search and once for
titles. It is one bug: `template.HTML` around a user-controlled string.

## Problem 2 — Older than the diff

**How to think about it.** The weekend commit did not touch the login or
the server setup. Read those parts of v2 with the categories in mind.

**Worked solution.** Run v2 (`projects/04-snipbox-v2/finished/`) on
`localhost:4000` and register `ana`.

**No limit on login attempts.** Twenty wrong passwords in a row:

```bash
for i in $(seq 20); do
  curl -s -o /dev/null -w '%{http_code}\n' -d "name=ana&password=wrong$i" localhost:4000/login
done | sort | uniq -c
```

        20 401

Nothing slows a password guesser down except bcrypt's own cost.

**Failed logins reveal which names exist:**

    ana 401 0.054662s
    nobody 401 0.000422s

**No security headers:**

```bash
curl -s -I localhost:4000/
```

    HTTP/1.1 200 OK
    Content-Type: text/html; charset=utf-8
    Date: Wed, 16 Dec 2026 05:13:27 GMT
    Content-Length: 652

No `Content-Security-Policy` (which would have blocked the inline
`onerror` script of the weekend XSS), no `X-Frame-Options` or
`frame-ancestors` (the pages can be framed by another site), no
`X-Content-Type-Options`.

Also acceptable: no server timeouts (`slowheader.py` prints
`still open after 30s`), which is a denial-of-service finding, and no
origin check on POST.

## Problem 3 — One false positive

**How to think about it.** Log injection works when the attacker can end
the current log line and start a new one that looks real. That depends
on how the logger writes values.

**Worked solution.** The finished version logs with
`slog.NewJSONHandler`. Send a name with a newline and a fake entry:

```bash
curl -s -o /dev/null -w '%{http_code}\n' \
  --data-urlencode $'name=nobody\n{"level":"INFO","msg":"security","event":"login","user":"admin"}' \
  -d "password=x" localhost:4000/login
```

    401

The log has one line for it:

    {"time":"2026-12-16T12:13:12.792412133+07:00","level":"WARN","msg":"security","event":"login_failed","user":"nobody\n{\"level\":\"INFO\",\"msg\":\"security\",\"event\":\"login\",\"user\":\"admin\"}","ip":"127.0.0.1"}

The JSON handler escapes the newline and the quotes, so the whole input
stays inside the `user` value of one entry. A tool that reads the log as
JSON sees a failed login with a strange name, not a successful login of
`admin`. Not exploitable here.

It would be exploitable with a plain text format such as
`log.Printf("login failed for %s", name)`: the newline would start a new
line in the file. This is a reason to keep structured logging (Chapter
29), and a reason a review flags the pattern: the same line in a
different codebase is a real finding.
