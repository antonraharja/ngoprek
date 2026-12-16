# 18. Tests — Homework solutions

The solution files are in `exercises/18/homework/solutions/`. They are
in package `main` and use the helpers from `handlers_test.go`
(`newTestServer`, `create`, `get`), so copy them into your Snipbox
directory next to the existing tests.

## Problem 1 — The body limit

**Problem.** Test acceptance criterion 8, prove the test detects a
missing check, and catch a byte count.

**How to think about it.** A limit has two sides: the largest valid
value and the smallest invalid one. Test both. A third case targets a
specific wrong implementation: `len(body)` counts bytes, so a body of
20000 two-byte characters (`é` is two bytes in UTF-8) is 40000 bytes
and would be rejected.

**Worked solution.**
[`body_limit_test.go`](../exercises/18/homework/solutions/body_limit_test.go):

```go
func TestBodyLengthLimit(t *testing.T) {
	srv := newTestServer(t)
	tests := []struct {
		name string
		body string
		want int
	}{
		{"at the limit", strings.Repeat("a", maxBody), http.StatusSeeOther},
		{"one over", strings.Repeat("a", maxBody+1), http.StatusUnprocessableEntity},
		// Characters, not bytes: 20000 two-byte characters are allowed.
		{"multibyte at the limit", strings.Repeat("é", maxBody), http.StatusSeeOther},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			res := create(t, srv, "limit", tt.body)
			if res.StatusCode != tt.want {
				t.Errorf("got %d, want %d", res.StatusCode, tt.want)
			}
		})
	}
}
```

With the body length check removed from `createSnippet`:

    --- FAIL: TestBodyLengthLimit (0.00s)
        --- FAIL: TestBodyLengthLimit/one_over (0.00s)
            body_limit_test.go:28: got 303, want 422

With `len(body) > maxBody` instead of `utf8.RuneCountInString`:

    --- FAIL: TestBodyLengthLimit (0.00s)
        --- FAIL: TestBodyLengthLimit/multibyte_at_the_limit (0.00s)
            body_limit_test.go:28: got 422, want 303

Each mutation is caught by exactly the case written for it.

**Common mistakes.** Using `maxBody` in the test is deliberate: if the
limit changes in the spec and the constant, the test follows. Writing
`20000` in the test is also defensible (the test then pins the
number). Using a much larger body like 50000 for the "over" case is not:
it passes for a limit of 30000 too.

## Problem 2 — A test that passes for the wrong reason

**Problem.** Make `TestBodyIsEscaped` fail on the broken copy.

**How to think about it.** The test checks that something is *absent*.
An error page, an empty page, a 404 page: all of them lack the script,
so all of them pass. A test of absence needs a check that the page is
the right page, and a check that the expected escaped text is
*present*.

**Worked solution.**
[`escaped_test.go`](../exercises/18/homework/solutions/escaped_test.go):

```go
func TestBodyIsEscaped(t *testing.T) {
	srv := newTestServer(t)
	res := create(t, srv, "xss", "<script>alert(1)</script>")
	code, body := get(t, srv, res.Header.Get("Location"))
	if code != http.StatusOK {
		t.Fatalf("got status %d, want 200", code)
	}
	if strings.Contains(body, "<script>alert(1)") {
		t.Error("snippet body was not escaped")
	}
	if !strings.Contains(body, "&lt;script&gt;alert(1)&lt;/script&gt;") {
		t.Error("escaped snippet body not found on the page")
	}
}
```

On the broken copy (embed fixed):

    --- FAIL: TestBodyIsEscaped (0.00s)
        escaped_test.go:17: got status 500, want 200

On the working copy, it passes.

**Common mistakes.** Checking only the status. Then a page that shows
the snippet without escaping would fail the first check only if it
crashed. All three checks are needed: right page, no raw script, the
escaped text present.

## Problem 3 — The uncovered handlers

**Worked solution.**
[`healthz_test.go`](../exercises/18/homework/solutions/healthz_test.go)
has `TestHealthz` (200 and exactly `"ok\n"`) and `TestNewSnippetForm`
(200, and the form posts to `/snippets` with fields `title` and
`body`). With them:

    ok  	example.com/snipbox	0.009s	coverage: 70.0% of statements

and per function:

    example.com/snipbox/handlers.go:29:	healthz		60.0%
    example.com/snipbox/handlers.go:38:	newSnippetForm	100.0%
    example.com/snipbox/store.go:60:	Ping		100.0%

What a bug looks like to a user:

- **healthz**: nothing, directly. A monitor or a deployment script that
  checks `/healthz` would report the app as down when it is up, or up
  when the database is gone. The missing 40% is the failure branch,
  which needs a database that fails to ping; testing it means closing
  the store before the request. Possible, and a judgement call.
- **newSnippetForm**: a form whose field names do not match what
  `createSnippet` reads. Every submission would answer 422 "Title must
  be 1 to 100 characters" although the user typed a title. The test
  checks the names because that is the contract between the two
  handlers.

**Common mistakes.** Testing that the form page contains the word
"New snippet". That checks the template's text, which can change for
good reasons, and not the field names, which cannot change without
breaking the app.

## Challenge — A regression test

**Worked solution.**
[`empty_list_test.go`](../exercises/18/homework/solutions/empty_list_test.go)
creates one snippet, then requests two searches that find nothing:

```go
func TestHomeEmptyResult(t *testing.T) {
	srv := newTestServer(t)
	create(t, srv, "Hello", "hello world")
	for _, path := range []string{"/?q=nothing-matches", "/?q=%25"} {
		if code, _ := get(t, srv, path); code != http.StatusOK {
			t.Errorf("%s: got %d, want 200", path, code)
		}
	}
}
```

On the broken copy:

    --- FAIL: TestHomeEmptyResult (0.00s)
        empty_list_test.go:15: Get "http://127.0.0.1:39441/?q=nothing-matches": EOF

`EOF` is the client's side of the panic: the server closed the
connection without answering. On the working copy, it passes. (The
second path, a search for `%`, also checks that a wildcard character
finds nothing when no title contains it.)

`TestHomeEmpty` already covers the empty database. This test covers the
case the hypothesis in [Chapter 17](17-running-and-debugging.html)
predicted: data in the database, an empty result. A regression test
should cover what actually went wrong, including the variant you did
not report but found while debugging. The `get` helper stops at the
first failed request, which is why only one path is reported; that is
enough to see the bug.
