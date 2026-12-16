# 29. Logging security events

The fixes of Chapter 28 close the holes that are known. The next attack
will try something else, and the only way to see it is the log. When the
weekend version was attacked in Chapter 26, its log said this, for every
request in that chapter:

    2026/12/16 12:02:35 listening on localhost:4000

One line at startup, then nothing. Fifty wrong passwords for `ana`, a
read of her private snippet, a scan of the debug page: none of it left a
trace. Nobody would know it happened, or when, or from where.

This chapter adds the log that answers those questions, as the finished
version (v3) has it, and covers what must never be in it.

## Which events

A **security event** is anything that changes who can do what, or that
shows someone trying to do what they may not. For Snipbox:

| Event | Level | When | Fields |
|---|---|---|---|
| `register` | INFO | an account was created | `user`, `ip` |
| `login` | INFO | a login succeeded | `user`, `ip` |
| `login_failed` | WARN | wrong name or password | `user` (as typed), `ip` |
| `login_rate_limited` | WARN | too many attempts from one address | `ip` |
| `logout` | INFO | a session was ended | `user`, `ip` |
| `cross_origin_rejected` | WARN | a POST from another origin was refused | `method`, `path`, `ip`, `origin`, `sec_fetch_site` |
| `private_snippet_denied` | WARN | someone asked for a private snippet that is not theirs | `snippet`, `user`, `ip` |
| `delete_denied` | WARN | someone tried to delete a snippet that is not theirs | `snippet`, `user`, `ip` |

Successes are in the list too. A failed login followed by a successful one
from the same address is the line that tells you a password was guessed.
Denials are WARN, so they can be counted and alerted on separately.

Every entry answers: what happened, to which account or object, from
where, and when (the logger adds the time).

## Structured logs with log/slog

The weekend version used the `log` package: lines of text. Text is fine
to read and bad to search. v3 uses `log/slog` from the standard library
with its JSON handler, created once in `main`:

```go
logger := slog.New(slog.NewJSONHandler(os.Stdout, nil))
```

and passed to the app, which logs key-value pairs:

```go
a.logger.Warn("security", "event", "login_failed", "user", name, "ip", ip)
```

Every security entry has the message `security` and an `event` field.
That makes "all security events" one filter, and "all failed logins"
another. The output is one JSON object per line:

    {"time":"2026-12-16T12:21:14.525782337+07:00","level":"WARN","msg":"security","event":"login_failed","user":"budi","ip":"127.0.0.1"}

Writing to standard output, and not to a file, leaves the question of
where the log goes to whatever runs the program: the terminal now,
systemd's journal or a container runtime on a server (Chapter 30).

The prompt that adds this to an app that has no security logging:

```text
Add security event logging with log/slog (JSON handler, standard output).
Create the logger in main and pass it to the app; do not use a global.

Log these events with the message "security" and a field "event":
register, login, login_failed, login_rate_limited, logout,
cross_origin_rejected, private_snippet_denied, delete_denied.
Fields: user (name, not id) where known, ip, and the snippet id for
snippet events. Successes at INFO, failures and denials at WARN.

Never log: passwords, session tokens or cookies, form bodies, query
strings, or error text that can contain a URL.

Add tests that a failed login writes a login_failed entry and that the
password does not appear in the log.
```

Name the events. A prompt that says "add logging for security events"
gets a reasonable set from Claude, but a different one each time, with
different field names, and a log whose event names change between
releases is hard to search.

## A run, and its log

Start v3 and act out an incident: `ana` and `budi` register, ana saves a
private snippet, budi tries to read and delete it, another site tries to
make ana's browser delete it, ana logs out and in again, and someone
guesses budi's password seven times. The security entries, in order:

    {"time":"2026-12-16T12:21:14.14510017+07:00","level":"INFO","msg":"security","event":"register","user":"ana","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.252211085+07:00","level":"INFO","msg":"security","event":"register","user":"budi","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.273795946+07:00","level":"WARN","msg":"security","event":"private_snippet_denied","snippet":1,"user":"budi","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.28325509+07:00","level":"WARN","msg":"security","event":"private_snippet_denied","snippet":1,"user":"budi","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.293778488+07:00","level":"WARN","msg":"security","event":"delete_denied","snippet":1,"user":"budi","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.302177571+07:00","level":"WARN","msg":"security","event":"cross_origin_rejected","method":"POST","path":"/snippets/1/delete","ip":"127.0.0.1","origin":"https://evil.example.net","sec_fetch_site":"cross-site"}
    {"time":"2026-12-16T12:21:14.310849959+07:00","level":"INFO","msg":"security","event":"logout","user":"ana","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.415917685+07:00","level":"INFO","msg":"security","event":"login","user":"ana","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.525782337+07:00","level":"WARN","msg":"security","event":"login_failed","user":"budi","ip":"127.0.0.1"}
    ...
    {"time":"2026-12-16T12:21:14.861346287+07:00","level":"WARN","msg":"security","event":"login_failed","user":"budi","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.869209876+07:00","level":"WARN","msg":"security","event":"login_rate_limited","ip":"127.0.0.1"}
    {"time":"2026-12-16T12:21:14.876699112+07:00","level":"WARN","msg":"security","event":"login_rate_limited","ip":"127.0.0.1"}

The whole log, with the request lines in between, is
`exercises/29/sample.log`. Every address is `127.0.0.1` because every
request came from the same machine; on a server they differ.

## Reading the log

`jq` reads JSON lines. Install it from your package manager (`brew
install jq`, `apt install jq`, `winget install jqlang.jq`). How many of
each event:

```bash
jq -r 'select(.msg == "security") | .event' sample.log | sort | uniq -c | sort -rn
```

          5 login_failed
          2 register
          2 private_snippet_denied
          2 login_rate_limited
          1 logout
          1 login
          1 delete_denied
          1 cross_origin_rejected

All warnings as a table:

```bash
jq -r 'select(.msg == "security" and .level == "WARN") | [.time[11:19], .event, .user // "-", .ip] | @tsv' sample.log
```

    12:21:14	private_snippet_denied	budi	127.0.0.1
    12:21:14	private_snippet_denied	budi	127.0.0.1
    12:21:14	delete_denied	budi	127.0.0.1
    12:21:14	cross_origin_rejected	-	127.0.0.1
    12:21:14	login_failed	budi	127.0.0.1
    12:21:14	login_failed	budi	127.0.0.1
    12:21:14	login_failed	budi	127.0.0.1
    12:21:14	login_failed	budi	127.0.0.1
    12:21:14	login_failed	budi	127.0.0.1
    12:21:14	login_rate_limited	-	127.0.0.1
    12:21:14	login_rate_limited	-	127.0.0.1

`.user // "-"` prints `-` when the field is missing. Without `jq`,
`grep` works on the fixed field names:

```bash
grep -c '"event":"login_failed"' sample.log
```

    5

This is also a good job for Claude: paste nothing, point it at the file.

```text
Read sample.log. Summarise the security events: who did what, from
which addresses, in what order. Flag anything that looks like an attack,
and say which log lines support each conclusion.
```

"Which log lines support each conclusion" keeps the summary checkable,
for the same reason as the reproductions in Chapter 25.

::: try-this
Run v3 and the requests of `exercises/26/requests.sh` against it (they
use `localhost:4000`). Then use `jq` to list every security event the
script caused. Which of the script's attacks left no security entry, and
why is that acceptable?
:::

## What never goes in a log

A log is copied: to a log service, to backups, into tickets, into a
prompt. Whatever is in it has as many readers as the log. So:

- **Passwords**, also wrong ones. A wrong password is often a correct
  password for another account, or the user's password with a typo.
- **Session tokens and cookies.** A token in the log is a login for
  whoever reads the log. v3 logs the user name, never the cookie.
- **Full request bodies and forms.** They contain passwords and snippet
  bodies, which may be private.
- **Query strings.** v3's request log writes `r.URL.Path`, not
  `r.URL.String()`. The weekend's `/export?key=...` is the example of a
  secret in a query string.
- **Error text you did not read.** Chapter 28 found that the error from
  `http.Client` starts with the request URL, and the webhook URL is a
  secret.
- **More personal data than needed.** A user name and an address answer
  "who and from where". An email address, a full user agent and a
  location usually do not add to that.

`exercises/29/security_log_test.go` turns two of these rules into tests.
It runs the app with the log written to a buffer, then checks that a
failed login produced a `login_failed` entry for the right user, and that
neither the password nor the session cookie appears anywhere in the log:

```bash
go test -race -run SecurityLog -v ./...
```

    --- PASS: TestSecurityLogFailedLogin (2.09s)
    --- PASS: TestSecurityLogNoSessionToken (1.15s)
    ok  	example.com/snipbox	5.163s

To check that the test can fail, add `"password", password` to the
`login_failed` line and run it again:

    --- FAIL: TestSecurityLogFailedLogin (0.14s)
        security_log_test.go:82: the password is in the log
    FAIL

Then remove it. A test that guards a rule like this is worth more than
the rule in `CLAUDE.md`: the next time Claude adds "more logging to debug
login problems", the test fails.

::: note
The JSON handler also protects against **log injection**. A user name
with a newline and a fake entry in it stays inside one string value
(`"user":"nobody\n{\"level\":...}"`); see Chapter 26, Problem 3. With
`log.Printf` and a text format, the same input would start a new line.
:::

## Rate limiting the login

A log that shows a thousand failed logins is good; a server that allows
them is not. v3 limits login attempts per client address: five per
minute. The limiter is a map from address to a counter and a reset time,
guarded by a mutex (`middleware.go`):

```go
func (l *limiter) allow(key string) bool {
	l.mu.Lock()
	defer l.mu.Unlock()
	now := time.Now()
	// Drop old buckets so the map does not grow without limit.
	for k, b := range l.seen {
		if now.After(b.reset) {
			delete(l.seen, k)
		}
	}
	b, ok := l.seen[key]
	if !ok {
		b = &bucket{reset: now.Add(l.window)}
		l.seen[key] = b
	}
	b.count++
	return b.count <= l.max
}
```

`login` asks it first, and answers `429 Too Many Requests` with a
`Retry-After` header when the address is over the limit. A successful
login resets the counter for that address. The effect, seven wrong
passwords in a row:

    401 401 401 401 401 429 429

Choices to know about, and to state in a prompt if you want them
differently:

- **Per address, not per account.** An attacker with many addresses is
  slowed less; a per-account limit would stop that, but lets anyone lock
  `ana` out by guessing her password badly on purpose. Both have a cost.
- **In memory.** A restart clears it, and two copies of the server would
  each have their own. For one process on one server, that is enough.
- **The address of the connection.** Behind a reverse proxy, every
  request comes from the proxy, and the limit would apply to all users
  together. Chapter 30 covers reading the client address from the proxy,
  and why only from a proxy you trust.
- **The cleanup loop** walks the whole map on every attempt. With a few
  hundred addresses that costs nothing; at much larger scale, a cleanup
  on a timer is cheaper.

## Summary

- Log security events with fixed names and fields: successes and
  failures, from where, by whom.
- Use `log/slog` with the JSON handler, so the log can be filtered with
  `jq` and is safe against log injection.
- Never log passwords, tokens, cookies, form bodies, query strings, or
  error text that can contain a secret. Test the rule.
- Rate limit the login, log the limit, and know which trade-offs the
  limiter makes.

## Homework

Files: `exercises/29/sample.log` and `exercises/29/homework/`.

::: homework
### Problem 1 — Questions for the log

Write `jq` commands for `sample.log` that answer: (a) which addresses
have more than three failed logins; (b) every event that involves
`budi`, with the time; (c) how many requests ended with each status
code.

### Problem 2 — Review a logging diff

`exercises/29/homework/02-logging-diff.txt` is a diff Claude proposed
after the prompt "add more logging so we can debug login problems". For
each added line, decide: accept, change, or reject, and why.

### Problem 3 — Test the rate limit entry

Using the helpers in `exercises/29/security_log_test.go`, write a test
that sends six wrong logins and checks that the sixth answers 429 and
that the log has five `login_failed` and one `login_rate_limited` entry.

### Challenge — An alert

Write a shell command, to run every minute, that prints a warning when
the last 1000 lines of the log contain more than 20 `login_failed`
entries for one user name. Then explain what it would miss.
:::

Stuck or finished? Open the
[homework solutions page](29-logging-security-events-solutions.html).
