# 28. Fixing findings

Chapters 25 to 27 produced a list of confirmed findings. This chapter
fixes them, with Claude doing most of the typing and you deciding the
order, the shape of each fix, and when it is done.

The method is the same for every finding:

1. A test that fails because of the finding.
2. One prompt that fixes that finding and nothing else.
3. Read the diff.
4. All tests pass, with `-race`.
5. One commit, which names the finding.

Doing ten findings in one prompt is faster for about ten minutes. Then a
test fails and nobody can say which of the ten changes broke it, the diff
is 300 lines long and you read it less carefully than ten diffs of 30,
and a fix you want to revert takes the other nine with it.

## Triage

Sort the confirmed findings by severity, then look at the order once
more:

| # | Finding | Severity |
|---|---|---|
| 2 | SQL injection through `sort` | Critical |
| 1 | Stored XSS in the list | High |
| 3 | Private snippets through `/raw` | High |
| 6 | Debug page prints the environment | High |
| 7 | Hard-coded export key | High |
| 4 | Open redirect after login | Medium |
| 5 | Data race on the view counter | Medium |
| 8 | Database errors sent to the client | Medium |
| 9 | Webhook call without timeout | Medium |
| 10 | Test narrowed to hide finding 3 | Medium |

Two adjustments. Finding 8 makes finding 2 easy to exploit (the error
text answers the attacker's questions), and its fix is two lines, so it
goes right after 2. Finding 10 is fixed together with 3: the test that
was narrowed is the test for 3.

For each finding there are three possible decisions:

- **Fix** it and keep the feature.
- **Remove** the feature. Some features have no safe form worth the
  effort: a page that prints the environment, an export authorised by a
  key in the URL.
- **Accept** it, in writing, with a reason and a date to look again.
  Accepting is a legitimate decision for a low finding; leaving it on the
  list without a decision is not.

This chapter fixes the weekend features that have a safe form (search
highlighting, sorting, `next`, the view counter, the webhook) and
removes the debug page and the export. The finished version in
`projects/05-snipbox-audit/finished/` decided differently: it removed all
weekend features and went back to v2, plus the hardening at the end of
this chapter. Both are reasonable. Writing down which one you chose, and
why, is part of the work.

## Regression tests first

A **regression test** fails while the bug exists and passes once it is
fixed. It stays in the test suite, so the bug cannot come back unnoticed,
for example when Claude rewrites the function six months later.

`exercises/28/regression_test.go` has one test for each finding that can
be shown through HTTP: 1, 2 and 8, 3, 4, 6 and 7. Finding 5 already has
its test (`TestViewCounter` under `-race`). Copy it into the repository
and run it before you change anything:

```bash
cp <book>/exercises/28/regression_test.go .
go test -run Regression ./...
```

    --- FAIL: TestRegressionListEscapesTitle (0.07s)
        regression_test.go:27: /: title was not escaped
    --- FAIL: TestRegressionSortParameter (0.00s)
        regression_test.go:40: sort="nosuchcol": got 500, want 200
        regression_test.go:43: sort="nosuchcol": database error sent to the client
        regression_test.go:40: sort="s.id; DROP TABLE users": got 500, want 200
        regression_test.go:43: sort="s.id; DROP TABLE users": database error sent to the client
    --- FAIL: TestRegressionRawHidesPrivate (0.12s)
        regression_test.go:60: budi: got 200, want 404
        regression_test.go:60: visitor: got 200, want 404
    --- FAIL: TestRegressionLoginRedirectStaysLocal (0.30s)
        regression_test.go:84: next="https://evil.example.net/": got 303 to "https://evil.example.net/", want 303 to "/"
        regression_test.go:84: next="//evil.example.net/": got 303 to "//evil.example.net/", want 303 to "/"
        regression_test.go:84: next="/\\evil.example.net/": got 303 to "/\\evil.example.net/", want 303 to "/"
        regression_test.go:84: next="javascript:alert(1)": got 303 to "javascript:alert(1)", want 303 to "/"
    --- FAIL: TestRegressionNoDebugOrExport (0.00s)
        regression_test.go:95: /debug/vars: got 200, want 404
        regression_test.go:95: /export?key=sk-fake-7c1e9a40b2d84f6e93a5c0d1: got 200, want 404
    FAIL
    FAIL	example.com/snipbox	0.491s

Every test fails, and each failure says what is wrong in the words of
the finding. That is the check that the tests test the right thing: a
regression test that passes before the fix proves nothing. Commit the
file on its own:

```bash
git add regression_test.go
git commit -m "Add regression tests for the weekend findings"
```

When you ask Claude to write a regression test, say that it must fail
first, and ask to see it fail:

```text
Write a test for finding 4 (open redirect after login) in
regression_test.go. Run it and show me that it fails on the current
code. Do not change any other file.
```

## One finding, one prompt

A prompt for a fix names the finding, the test, the shape of the fix if
you have one in mind, and what must keep working:

```text
Fix finding 1: the list page wraps titles in template.HTML so the search
match can be highlighted, which turns off escaping.

Keep the highlighting. Escape every piece of user text (the title and
the query) and only add the <mark> tags as trusted HTML. Put it in a
function highlight(title, q string) template.HTML in handlers.go.

Done when TestRegressionListEscapesTitle passes, go test -race ./...
passes except TestViewCounter, and a search still shows <mark> around
the match. Change nothing else.
```

The function Claude writes should look like this one:

```go
// highlight escapes title and wraps each match of q in <mark>. Every piece
// of user text is escaped; only the <mark> tags are trusted HTML.
func highlight(title, q string) template.HTML {
	if q == "" {
		return template.HTML(template.HTMLEscapeString(title))
	}
	var b strings.Builder
	for {
		i := strings.Index(title, q)
		if i < 0 {
			break
		}
		b.WriteString(template.HTMLEscapeString(title[:i]))
		b.WriteString("<mark>" + template.HTMLEscapeString(q) + "</mark>")
		title = title[i+len(q):]
	}
	b.WriteString(template.HTMLEscapeString(title))
	return template.HTML(b.String())
}
```

It splits the raw title at each match and escapes every piece before it
joins them. A tempting shorter version, escaping the title and then
replacing the escaped query in it, breaks on queries like `amp`: it puts
`<mark>` tags inside `&amp;`. Ask about edge cases like this when you
read a diff: "what happens when q is `amp` and the title contains `&`?"

### Read the diff, run the test

```bash
git diff
go test -run TestRegressionListEscapesTitle ./...
```

    ok  	example.com/snipbox	0.082s

Before the fix, the same command printed:

    --- FAIL: TestRegressionListEscapesTitle (0.08s)
        regression_test.go:27: /: title was not escaped
    FAIL
    FAIL	example.com/snipbox	0.079s

### Check that the feature still works

A fix that deletes the feature also makes the test pass. Look at the
feature itself:

```bash
curl -s "localhost:4000/?q=Deploy" | grep -o '<a href="/snippets/[0-9]*">.*</a>'
```

    <a href="/snippets/1"><mark>Deploy</mark> checklist</a>

and the attack:

```bash
curl -s "localhost:4000/?q=%3Cimg" | grep -o '<a href="/snippets/[0-9]*">.*</a>'
```

    <a href="/snippets/3"><mark>&lt;img</mark> src=x onerror=alert(1)&gt;</a>

Then commit, with the finding in the message:

```bash
git commit -am "Escape titles before highlighting search matches (finding 1)"
```

## The other findings

The same loop, one commit each. The prompts are in
`exercises/28/prompts.txt`; the shape of each fix:

**Finding 2, sort.** Placeholders cannot hold an `ORDER BY` expression,
so the fix is an allow list with no fallthrough. The diff Claude should
produce:

```diff
-// sortColumn turns the sort parameter into an ORDER BY clause. Anything
-// else is passed through, so other columns can be sorted on too.
+// sortOrders maps the sort parameter to an ORDER BY clause. Placeholders
+// cannot hold an ORDER BY expression, so only these fixed strings reach
+// the SQL text.
+var sortOrders = map[string]string{
+	"newest": "s.id DESC",
+	"oldest": "s.id ASC",
+	"title":  "s.title COLLATE NOCASE",
+}
+
+// sortColumn returns the ORDER BY clause for sort. Unknown values get the
+// default order.
 func sortColumn(sort string) string {
-	switch sort {
-	case "", "newest":
-		return "s.id DESC"
-	case "oldest":
-		return "s.id ASC"
-	case "title":
-		return "s.title COLLATE NOCASE"
+	if order, ok := sortOrders[sort]; ok {
+		return order
 	}
-	return sort
+	return sortOrders["newest"]
 }
```

After this commit, `TestRegressionSortParameter` passes too: with no SQL
error, there is no error text to leak on that path.

**Finding 8, error text.** `home` and `export` call `a.serverError(w, r,
err)`, which logs the error and sends `Internal Server Error`. Ask Claude
to search for every other `http.Error(w, err.Error()` while it is there.

**Findings 3 and 10, `/raw`.** `rawSnippet` calls `visibleSnippet` like
`viewSnippet` does, and the test gets its `loc + "/raw"` back. Ask why the
check was lost: a handler that does its own loading will lose it again.
One function that loads *and* checks access, used by every route, is the
structural fix.

**Finding 4, `next`.** Accept only a local path:

```go
// localPath returns next if it is a path on this site, else "/".
// "//host" and "/\host" are rejected: browsers read both as another host.
func localPath(next string) string {
	if !strings.HasPrefix(next, "/") || strings.HasPrefix(next, "//") || strings.HasPrefix(next, `/\`) {
		return "/"
	}
	u, err := url.Parse(next)
	if err != nil || u.Scheme != "" || u.Host != "" {
		return "/"
	}
	return next
}
```

**Finding 5, the counter.** A `sync.Mutex` next to the map, locked around
the increment and the read. Then `go test -race ./...` passes for the
first time in this part.

**Findings 6 and 7.** Remove `debugVars`, `export`, `exportKey`,
`AllSnippets` and their routes. The regression test checks for 404.

**Finding 9, the webhook.** A client with a timeout, the error logged,
the body closed:

```go
// notifyClient gives up on a webhook that does not answer in time.
var notifyClient = &http.Client{Timeout: 5 * time.Second}
```

The script and `ss` from Chapter 25 now show the connections closing.
Five snippets saved, one second later `5` connections, six seconds later
`0`, and the log says why:

    2026/12/16 12:20:24 notify snippet 1: context deadline exceeded (Client.Timeout exceeded while awaiting headers)

The first version of this fix logged `err` as it came back from the
client, and that error text starts with `Post "<the webhook URL>"`. The
webhook URL is a secret (Chapter 27), so the fix unwraps the
`*url.Error` and logs only the cause. Read log lines in a diff with the
same suspicion as responses.

A goroutine per snippet remains, now bounded by 5 seconds each. A queue
with one worker would bound the number too; that is a further step, and
a reasonable item to accept for now, in writing.

The history after the fixes:

```bash
git log --oneline origin/main..
```

    abef648 Give the webhook call a timeout, close the body, log failures (finding 9)
    df1c831 Remove the debug page and the export endpoint (findings 6 and 7)
    006ed9f Guard the view counter with a mutex (finding 5)
    745784b Redirect only to local paths after login (finding 4)
    5982b95 Check visibility on /raw again, restore its test (findings 3 and 10)
    ca55bef Log database errors, send only a generic 500 (finding 8)
    50e4640 Allow only known sort orders (finding 2)
    b65a4b2 Escape titles before highlighting search matches (finding 1)
    f02ed0d Add regression tests for the weekend findings
    9b32013 Stop tracking .env
    afffd87 Weekend: search highlight, sort, export, debug page, notifications, view counter

Each line is one decision, and each can be reverted alone. The whole
series, as patches, is in `exercises/28/fixes.patch.txt`; `git am` applies
it to the audit repository after Chapter 27.

## Scan again

The findings list said what was wrong. Whether it is fixed is a new
question, answered by the same tools:

```bash
go vet ./...
staticcheck ./...
go test -race ./...
govulncheck ./...
```

All quiet; the tests pass:

    ok  	example.com/snipbox	9.439s

and `govulncheck` (with the toolchain from Chapter 27):

    No vulnerabilities found.

Then run `exercises/26/requests.sh` against the fixed build. The parts
that changed:

    == stored XSS
        <a href="/snippets/3">&lt;img src=x onerror=alert(1)&gt;</a>
    == SQL injection: right guess gives an error, wrong guess a page
    $2a 200
    xxx 200
    == open redirect
    303 http://localhost:4000/
    == debug page
    404 page not found

And the parts that did not:

    == login timing: existing and unknown name
    ana 401 0.057155s
    nobody 401 0.000483s
    == cross-site POST with ana's cookie
    303 http://localhost:4000/

Those were never weekend findings: they came from v2 (Chapter 26,
Problem 2). A new scan of the whole app would list them again. Last, ask
for a review of your fixes:

```text
Review the commits since origin/main. For each finding named in a commit
message, check that the fix closes it, that the regression test would
fail without the fix, and that the fix did not remove functionality
other than the debug page and the export.
```

## Hardening

The finished version adds protections that were missing in v2, so that
the next mistake does less damage. Each was one prompt and one commit:

- **Cross-origin check.** Go 1.25 added `http.NewCrossOriginProtection`,
  which rejects unsafe requests (POST and the like) that a browser marks
  as coming from another origin:

  ```go
  csrf := http.NewCrossOriginProtection()
  ...
  h = csrf.Handler(h)
  ```

  The cross-site delete from Chapter 26 now answers `403`.
- **Server timeouts** on `http.Server` (`ReadHeaderTimeout`,
  `ReadTimeout`, `WriteTimeout`, `IdleTimeout`), and **graceful
  shutdown** on SIGINT and SIGTERM.
- **Body limits** with `http.MaxBytesReader` on every form.
- **Security headers**: `Content-Security-Policy` (which would have
  stopped the inline `onerror` script even with the XSS bug in place),
  `X-Content-Type-Options`, `Referrer-Policy`, `X-Frame-Options`.
- **Login**: a dummy bcrypt comparison for unknown names, and a rate
  limit. Chapter 29 covers the rate limit and the logging.

Read `projects/05-snipbox-audit/finished/main.go`, `app.go` and
`middleware.go` for the code.

## Summary

- Triage by severity, then adjust for dependencies between findings.
  Decide for each: fix, remove, or accept in writing.
- Regression test first; see it fail.
- One finding per prompt, per diff, per commit, with the finding in the
  commit message.
- Check the feature as well as the attack.
- Scan again with the same tools; a fix list is not a scan result.

## Homework

::: homework
### Problem 1 — A test for the view counter

`TestViewCounter` only checks that the page shows a view count. Write a
test that requests the page of one snippet 20 times concurrently, then
once more, and checks that the page shows `21 views`. Does it find the
race without `-race`?

### Problem 2 — Accept in writing

Write the entry for your findings file that accepts the remaining risk of
finding 9 (one goroutine per saved snippet, each up to 5 seconds). Include
what would make you revisit the decision.

### Problem 3 — The shorter highlight

Write the shorter version of `highlight` described in the chapter
(escape the title, then replace the escaped query with a marked one).
Find an input where it produces broken HTML, and decide whether that
input is also an XSS.

### Challenge — The structural fix for finding 3

Change Snipbox so that no handler can load a snippet without the access
check. Describe the change and how a test could catch a new route that
forgets it.
:::

Stuck or finished? Open the
[homework solutions page](28-fixing-findings-solutions.html).
