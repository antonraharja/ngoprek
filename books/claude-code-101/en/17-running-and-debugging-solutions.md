# 17. Running and debugging — Homework solutions

The complete set of fixes for the broken copy is in
`exercises/17/homework/solutions/fixes.patch.txt`. Applied to a fresh
copy of `exercises/17/broken/` with `git apply`, it gives
`projects/03-snipbox-v1/finished/`, and `go test ./...` passes. Look at
it after you have found the bugs yourself.

## Problem 1 — The 500 on the snippet page

**Problem.** A new snippet's page answers 500. Find the cause, write
the prompt, fix it.

**How to think about it.** Reproduce with the fewest steps, then read
the log line as a chain of "while doing X".

**Worked solution.** Reproduce:

```bash
rm -f snipbox.db*
go run . -addr localhost:4000 -db snipbox.db
curl -s -o /dev/null -w "%{http_code} %{redirect_url}\n" \
  -d 'title=Hello&body=hello+world' localhost:4000/snippets
curl -s -i localhost:4000/snippets/1 | head -1
```

    303 http://localhost:4000/snippets/1
    HTTP/1.1 500 Internal Server Error

The server log:

    2026/12/16 12:12:09 GET /snippets/1: snippet 1: bad created time "hello world": parsing time "hello world" as "2006-01-02 15:04:05": cannot parse "hello world" as "2006"

The created time of snippet 1 is `"hello world"`, which is the body.
Either the body was stored in the `created` column, or it was read back
into the wrong variable. Check which with `sqlite3`:

```bash
sqlite3 snipbox.db 'SELECT id, title, body, created FROM snippets'
```

    1|Hello|hello world|2026-12-16 05:12:09

The data is stored correctly, so the problem is on the reading side.
The list page works (it shows the right date), so it is a query that
only the snippet page uses: `Snippet` in `store.go`, which selects
`id, title, created, body` while `scanSnippet` scans into ID, Title,
Body, created. The columns are in the wrong order.

The prompt, with what you found:

```text
GET /snippets/1 answers 500. Log:
GET /snippets/1: snippet 1: bad created time "hello world": ...
The row in SQLite is correct (sqlite3 shows body "hello world",
created "2026-12-16 05:12:09"), and the list page shows the right
time, so the problem is in reading one snippet. Find the cause and
fix it there. Do not change scanSnippet's error handling.
```

The fix is one line: the `SELECT` in `Snippet` lists
`id, title, body, created`.

The last sentence of the prompt is there because of Problem 3.

**Common mistakes.** Changing the order of the `Scan` arguments in
`scanSnippet` instead. That makes `Snippet` work and breaks
`ListSnippets`, which selects in the correct order. Two queries share
one scanner; the query that differs from the others is the one to fix.

## Problem 2 — The next 500

**Problem.** After Problem 1, the page still answers 500.

**Worked solution.** The log now says:

    2026/12/16 12:02:57 GET /snippets/1: template: view.html:3:14: executing "main" at <.Snippet.Titel>: can't evaluate field Titel in type interface {}

`view.html`, line 3, column 14: `{{.Snippet.Titel}}`. The field is
`Title`. Fix the typo, restart the server (templates are embedded),
and the page loads.

You did not see this error before because the handler never got that
far. `viewSnippet` returned at the store error, before rendering. One
bug hid the other. This is common: after every fix, run the
reproduction again and read the new output from the top.

**Common mistakes.** Not restarting the server after fixing the
template, and concluding that the fix did not work.

## Problem 3 — A wrong fix

**Problem.** Why is the fix in
`exercises/17/homework/03-wrong-fix.txt` wrong?

**Worked solution.** With the wrong fix (and the template typo fixed),
the snippet page answers 200 and shows:

```html
<h1>Hello</h1>
<p class="meta">1 Jan 0001 00:00 - <a href="/snippets/1/raw">raw</a></p>
<pre><code>2026-12-16 05:11:18</code></pre>
```

and the raw view returns `2026-12-16 05:11:18` instead of the body.
The body and the time are still swapped. The fix removed the error
message, not the cause:

- The explanation ("some rows have a created value that is not a valid
  time") is a guess the evidence contradicts. The `sqlite3` check shows
  the row is correct.
- `t, _ := time.Parse(...)` drops the error, so the zero time
  (`1 Jan 0001`) is shown without any sign that something is wrong.
- The check that caught the bug is gone. The next time the columns or
  the format disagree, nothing will say so.

A fix that makes an error disappear without explaining the error is
suspect. Ask for the cause in one sentence and check it against the
evidence. Here the cause is "the SELECT in `Snippet` lists the columns
in a different order than `scanSnippet` scans them", and the
`sqlite3` output supports it.

**Common mistakes.** Accepting a fix because the page loads. "It loads"
was not the requirement; the requirement was the spec: title, time and
body of the snippet.

## Challenge — Let the tests find them

**Worked solution.** With only the embed pattern fixed, `go test ./...`
gives (the stack trace lines shortened):

    http: panic serving 127.0.0.1:35596: runtime error: index out of range [0] with length 0
    ...
    --- FAIL: TestHomeEmpty (0.00s)
        handlers_test.go:53: Get "http://127.0.0.1:39195/": EOF
    GET /snippets/1: snippet 1: bad created time "hello, world": ...
    --- FAIL: TestCreateAndView (0.00s)
        handlers_test.go:68: view /snippets/1: got 500 "Internal Server Error\n"
    GET /snippets/1: snippet 1: bad created time "<script>alert(1)</script>": ...
    --- FAIL: TestCreateAndGet (0.00s)
        store_test.go:26: snippet 1: bad created time "world": ...
    FAIL
    FAIL	example.com/snipbox	0.007s

- **Bug 2, the panic**: `TestHomeEmpty` fails with `EOF`, the test
  client's view of "Empty reply from server", and the panic is in the
  log above it.
- **Bug 3, the column order**: `TestCreateAndView` (500 on the view)
  and `TestCreateAndGet` (the store test, with the error text) both
  fail. The store test points at the store directly, without HTTP in
  between.
- **Bug 4, the template typo**: not reported. It is hidden behind bug 3
  in exactly the same way as in the browser. Fix bug 3 and run the
  tests again, and `TestCreateAndView` fails with the template error.
- `TestBodyIsEscaped` produces the third log line (its body is the
  script) but passes: it only checks that the raw script text is not on
  the page, and a 500 page does not contain it. A test that passes for
  the wrong reason is the subject of
  [Chapter 18](18-tests.html).

Three of four bugs were found in under a second, without starting a
server or a browser. That is the argument for the next chapter.
