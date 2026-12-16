# 29. Logging security events — Homework solutions

The files are in `exercises/29/homework/solutions/`.

## Problem 1 — Questions for the log

**How to think about it.** `jq` selects entries with `select(...)` and
prints fields with `-r`. Counting is easiest with the shell:
`sort | uniq -c`.

**Worked solution.**

(a) Addresses with more than three failed logins:

```bash
jq -r 'select(.event == "login_failed") | .ip' sample.log | sort | uniq -c | awk '$1 > 3'
```

          5 127.0.0.1

(b) Every event that involves `budi`:

```bash
jq -c 'select(.user == "budi") | {time: .time[11:19], event}' sample.log
```

    {"time":"12:21:14","event":"register"}
    {"time":"12:21:14","event":"private_snippet_denied"}
    {"time":"12:21:14","event":"private_snippet_denied"}
    {"time":"12:21:14","event":"delete_denied"}
    {"time":"12:21:14","event":"login_failed"}
    {"time":"12:21:14","event":"login_failed"}
    {"time":"12:21:14","event":"login_failed"}
    {"time":"12:21:14","event":"login_failed"}
    {"time":"12:21:14","event":"login_failed"}

Note what is missing: the `login_rate_limited` entries have no `user`
field (the limiter acts before the form is read), so they do not match.
To see them as part of budi's story, you join on the address and the
time.

(c) Requests per status code:

```bash
jq -r 'select(.msg == "request") | .status' sample.log | sort | uniq -c
```

          5 303
          5 401
          1 403
          3 404
          2 429

**Common mistake.** `select(.user == "budi")` on a line without `user`
is simply false, not an error. A query that finds nothing may be a
query on the wrong field name; check one line by hand
(`head -3 sample.log | jq .`).

## Problem 2 — Review a logging diff

**How to think about it.** For each line ask: does it contain a secret
or more personal data than needed, and does it help answer "who did
what, from where"?

**Worked solution.**

1. `a.logger.Debug("login attempt", "form", r.PostForm)`: **reject.**
   The form contains the password. Debug level does not help: one
   configuration change and it is in the production log.
2. `login_failed` with `"reason", "no such user"`: **change.** A log
   entry may say more than the page does, so this is not a leak to the
   visitor. But v3 already logs `login_failed` for every failure, so this
   writes a second entry for the same attempt, and counts in Problem 1
   would double. Add the reason as a field to the one existing entry if
   you need it.
3. `"session created", "token", token`: **reject.** The token is a
   login. Log `user_id` alone (or the existing `login` event, which
   already covers it).
4. Request log with `"url", r.URL.String()`: **reject** this part. The
   query string can hold search terms and, as the weekend export showed,
   keys. Keep `r.URL.Path`.
5. `"cookie", r.Header.Get("Cookie")`: **reject.** It is the session
   token again, for every request.
6. `"user_agent", r.UserAgent()`: **accept, if you need it.** It helps
   tell a script from a browser in an incident. It is also more data per
   line; decide, and write the decision down.

Five of six lines would have made the log worse. This is the normal
result of an open prompt like "more logging": the model adds what is
nearby. The tests in `exercises/29/security_log_test.go` catch 1, 3 and
5; a review catches the rest.

## Problem 3 — Test the rate limit entry

**Worked solution.** `exercises/29/homework/solutions/rate_limit_log_test.go`:

```go
func TestSecurityLogRateLimit(t *testing.T) {
	srv, logs := newLoggedServer(t)
	c := newClient(t, srv)
	form := url.Values{"name": {"budi"}, "password": {"wrong password"}}

	var codes []int
	for range 6 {
		code, _ := c.post("/login", form)
		codes = append(codes, code)
	}
	if codes[5] != http.StatusTooManyRequests {
		t.Fatalf("status codes %v, want the sixth to be 429", codes)
	}

	counts := map[string]int{}
	for _, e := range securityEvents(t, logs) {
		counts[e["event"].(string)]++
	}
	if counts["login_failed"] != 5 || counts["login_rate_limited"] != 1 {
		t.Errorf("got %v, want 5 login_failed and 1 login_rate_limited", counts)
	}
}
```

With `security_log_test.go` in the same folder:

```bash
go test -race -run SecurityLogRateLimit -v ./...
```

    --- PASS: TestSecurityLogRateLimit (4.28s)
    ok  	example.com/snipbox	6.231s

It takes four seconds because each failed login runs bcrypt; the test is
slow on purpose, like the attack it describes.

## Challenge — An alert

**Worked solution.**

```bash
tail -n 1000 snipbox.log \
  | jq -r 'select(.event == "login_failed") | .user' \
  | sort | uniq -c \
  | awk -v max=20 '$1 > max { print "WARNING: " $1 " failed logins for " $2 }'
```

Run with `max=3` on `sample.log`:

    WARNING: 5 failed logins for budi

Run it every minute from cron or a systemd timer, and send its output
somewhere a person reads.

What it misses:

- **Slow guessing.** Twenty attempts a minute is below the threshold,
  and so are five per minute from each of a hundred addresses; the last
  1000 lines cover a varying amount of time.
- **Many accounts, one password each** ("password spraying"): one
  failure per user name never reaches the threshold. Count per address
  as well.
- **Successful guesses.** The alert counts failures; the important line
  is the `login` that follows them. A check for "a `login` for a user
  with more than N `login_failed` in the 10 minutes before" finds it.
- **Rotated or truncated logs**, and anything when the log is not where
  the command looks.

An alert is a heuristic. It is still much better than the weekend
version's one line at startup.
