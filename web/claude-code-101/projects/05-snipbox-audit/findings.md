# Findings in the weekend version

Answer key for Part 6. `starter/` is Snipbox v2 plus a weekend of hurried features. Each feature carries at least one problem. Line numbers refer to `starter/`. The reproductions were run against `go run . -addr localhost:4000 -db snipbox.db` with a user `ana` (password `correct horse battery`), a private snippet 1 and a public snippet 2.

`finished/` is the fixed version (v3). It removes all weekend features (highlighting, sorting, `next`, the view counter, the webhook, the export and the debug page) and adds the hardening listed at the end. The fixes described below keep a feature where a safe form exists; Chapter 28 applies them that way, and `exercises/28/fixes.patch.txt` has the result as patches.

| # | Title | Where | Category | Severity |
|---|---|---|---|---|
| 1 | Stored XSS in search highlighting | `handlers.go:50`, `handlers.go:52`, `templates/home.html:17` | Injection (XSS) | High |
| 2 | SQL injection through `sort` | `store.go:159`, `store.go:237` | Injection (SQL) | Critical |
| 3 | Private snippets readable through `/raw` | `handlers.go:153`-`handlers.go:159` | Broken access control (IDOR) | High |
| 4 | Open redirect after login | `auth.go:180`-`auth.go:184` | Unvalidated redirect | Medium |
| 5 | Data race on the view counter | `handlers.go:143`, `app.go:24` | Stability (concurrency) | Medium |
| 6 | Debug page prints configuration and environment | `extras.go:31`-`extras.go:34` | Information disclosure | High |
| 7 | Hard-coded export key, committed `.env` | `extras.go:13`, `extras.go:17`, `dot-env` | Secrets | High |
| 8 | Database errors sent to the client | `handlers.go:39`, `extras.go:23` | Information disclosure | Medium |
| 9 | Notification goroutine without timeout or error handling | `handlers.go:108`, `extras.go:47` | Stability (resources) | Medium |
| 10 | A test was narrowed to hide finding 3 | `handlers_test.go:123` | Process | Medium |

## 1. Stored XSS in search highlighting

The list page builds each title with `strings.ReplaceAll(title, q, "<mark>"+q+"</mark>")` and marks the result as safe with `template.HTML`. `html/template` then prints it without escaping, so the title is HTML even when `q` is empty.

Reproduce: save a public snippet titled `<img src=x onerror=alert(1)>`, then:

```bash
curl -s "localhost:4000/" | grep onerror
```

Output contains `<a href="/snippets/2"><img src=x onerror=alert(1)></a>`.

Fix: escape first, then add the marks: `template.HTMLEscapeString(title)` and `template.HTMLEscapeString(q)` before `ReplaceAll`, or render the title in three escaped parts (before, match, after) in the template. Add a test that saves a title with `<script>` and checks the list page.

## 2. SQL injection through `sort`

`sortColumn` maps `newest`, `oldest` and `title`, and returns any other value unchanged. It is pasted into `ORDER BY`. Placeholders (`?`) cannot hold an `ORDER BY` expression, which is why the author concatenated.

Reproduce: the error text (finding 8) answers yes or no questions about other tables:

```bash
curl -s -G --data-urlencode "sort=CASE WHEN (SELECT substr(CAST(password_hash AS TEXT),1,3) FROM users WHERE name='ana')='\$2a' THEN abs(-9223372036854775808) ELSE s.id END" localhost:4000/
```

Output: `list snippets: SQL logic error: integer overflow (1)`. With `'xxx'` the page loads normally. One character at a time, the password hash can be read out.

Fix: an allow list with no fallback. Unknown values become the default order:

```go
var sortOrders = map[string]string{
	"newest": "s.id DESC",
	"oldest": "s.id ASC",
	"title":  "s.title COLLATE NOCASE",
}
```

Add a test that sends `sort=nosuchcol` and expects 200 with the default order.

## 3. Private snippets readable through `/raw`

The weekend rewrite of `rawSnippet` loads the snippet with `a.store.Snippet(id)` and does not call `visibleSnippet`, so the owner check is gone.

Reproduce, without logging in:

```bash
curl -s localhost:4000/snippets/1/raw
```

Output: the body of ana's private snippet. `/snippets/1` still answers 404.

Fix: go back to `visibleSnippet`. Restore `loc + "/raw"` in `TestPrivateSnippetHiddenFromOthers` (finding 10).

## 4. Open redirect after login

`requireLogin` sends the visitor to `/login?next=<path>`, and `login` redirects to `next` as given.

Reproduce:

```bash
curl -s -o /dev/null -w '%{redirect_url}\n' \
  -d "name=ana&password=correct+horse+battery&next=https://evil.example.net/" localhost:4000/login
```

Output: `https://evil.example.net/`. A link to the real login page can send the user to a copy of it.

Fix: accept only a local path: it starts with `/`, does not start with `//` or `/\`, and parses with an empty scheme and host. Otherwise use `/`.

## 5. Data race on the view counter

`a.views` is a plain map. Every request runs in its own goroutine, so `a.views[sn.ID]++` writes to it from several goroutines at once. A concurrent map write can crash the whole server (`fatal error: concurrent map writes`); the counts can also be wrong.

Reproduce:

```bash
go test -race -run TestViewCounter
```

Output contains `WARNING: DATA RACE` and the test fails. Without `-race` it passes, which is how the race got in.

Fix: guard the map with a `sync.Mutex` (or keep the count in SQLite with `UPDATE snippets SET views = views + 1`). Run `go test -race ./...` in CI.

## 6. Debug page prints configuration and environment

`GET /debug/vars` needs no login and prints the listen address, the database path and every environment variable, which includes `SNIPBOX_WEBHOOK_URL` and anything else on the server.

Reproduce:

```bash
curl -s localhost:4000/debug/vars
```

Fix: remove the handler. Diagnostics belong in the log, on the server.

## 7. Hard-coded export key, committed `.env`

`exportKey` is a constant in the source, so everyone with the repository has it, and it cannot be changed without a release. It is compared with `!=`, which is not constant time, and it travels in the URL, where it lands in access logs, proxy logs and browser history. The export returns private snippets of all users. `dot-env` (a `.env` file) with the webhook URL and the key was committed in the same change.

Reproduce:

```bash
grep -rn "sk-fake" .
curl -s "localhost:4000/export?key=sk-fake-7c1e9a40b2d84f6e93a5c0d1" | head -c 200
```

Fix: remove the endpoint (a backup is a copy of the database file, Chapter 30), delete the file, add `.env` to `.gitignore`, and treat both values as leaked: they are in the Git history, so rotate them. Removing a file in a new commit does not remove it from the history.

## 8. Database errors sent to the client

`home` and `export` answer `http.Error(w, err.Error(), 500)`. The visitor sees SQL error text (`no such column: nosuchcol`), which helps an attacker shape finding 2.

Reproduce:

```bash
curl -s "localhost:4000/?sort=nosuchcol"
```

Output: `list snippets: SQL logic error: no such column: nosuchcol (1)`.

Fix: use `a.serverError`, which logs the error and sends only `Internal Server Error`.

## 9. Notification goroutine without timeout or error handling

`createSnippet` starts `go a.notify(sn)` for every new snippet. `notify` uses `http.Post`, which uses `http.DefaultClient` with no timeout, ignores the error, and never closes the response body. A slow webhook keeps a goroutine and a connection open for each snippet; nothing is logged when it fails; a shutdown does not wait for it.

Reproduce: point `SNIPBOX_WEBHOOK_URL` at a server that never answers (`nc -l 9999`) and create snippets; the goroutine count grows (a test can watch `runtime.NumGoroutine`).

Fix: remove the feature, or use a client with `Timeout`, close the body, log failures, and send through one worker with a bounded queue.

## 10. A test was narrowed to hide finding 3

`TestPrivateSnippetHiddenFromOthers` used to check both `loc` and `loc + "/raw"`. The weekend commit removed `/raw` from the list, because the test failed. A test that fails after a change is information; changing the test to pass hides it.

Fix: restore the check. When Claude changes a test to make it pass, read that change first (Chapter 20).

## Added in the fixed version

The fixes above, and the hardening that Part 6 adds:

- `http.NewCrossOriginProtection` on all routes; cross-origin POSTs answer 403 and are logged.
- Login rate limit per client address (5 attempts per minute), logged.
- Same work for a wrong name and a wrong password (`dummyHash`), so failed logins do not reveal which names exist.
- Security headers: `Content-Security-Policy`, `X-Content-Type-Options`, `Referrer-Policy`, `X-Frame-Options`.
- `http.Server` timeouts, `http.MaxBytesReader` on forms, panic recovery, graceful shutdown on SIGINT and SIGTERM.
- `log/slog` JSON logs, with `"msg":"security"` entries for register, login, failed login, logout, rate limit, cross-origin rejection and denied access to private snippets.
