# 18. Tests

Until now, every check was a `curl` command you typed and an output you
read. That works once. It does not work on the fortieth change, when
nobody remembers to try the empty database again. Tests are those
checks written down as code, run in a second by `go test`.

With an agent, tests matter more than in hand-written code, for two
reasons. Claude changes code faster than you can re-check it by hand,
so the checks have to be automatic. And Claude runs `go test` itself
(`CLAUDE.md` says a task is finished when tests pass), so the tests
are how it knows whether its change broke something. A project
without tests gives Claude nothing to check against except your
attention.

This chapter adds tests to Snipbox, builds one feature test first, and
then checks that the tests actually detect mistakes.

## Asking for tests of existing code

The code from [Chapter 16](16-first-feature.html) has no tests yet.
The prompt:

```text
Add tests for the code that exists, without changing it:
- store_test.go: CreateSnippet then Snippet returns the same title and
  body; Snippet of a missing id returns ErrNotFound; ListSnippets
  returns the newest first and respects the limit. Each test opens its
  own store with OpenStore(":memory:").
- handlers_test.go: through the full router with httptest.NewServer:
  the empty home page, create then view, the body escaped on the page,
  validation (table test: empty title, blank body, title too long,
  each 422), and 404 for /snippets/99, /snippets/abc and /snippets/0.
If a test fails, stop and show me the failure. Do not change the code
under test.
```

The last two sentences matter most. When a new test fails, there are
two possibilities: the test is wrong, or the code is wrong. If Claude
is free to change both, it will make them agree, and you will not know
which one moved. `CLAUDE.md` has the matching rule ("Do not change a
test to make it pass").

## Store tests with an in-memory database

```go
func newTestStore(t *testing.T) *Store {
	t.Helper()
	s, err := OpenStore(":memory:")
	if err != nil {
		t.Fatal(err)
	}
	t.Cleanup(func() { s.Close() })
	return s
}

func TestListSnippetsNewestFirst(t *testing.T) {
	s := newTestStore(t)
	s.CreateSnippet("first", "x")
	s.CreateSnippet("second", "x")
	s.CreateSnippet("third", "x")

	got, err := s.ListSnippets(2)
	if err != nil {
		t.Fatal(err)
	}
	if len(got) != 2 || got[0].Title != "third" || got[1].Title != "second" {
		t.Fatalf("got %+v, want third and second", got)
	}
}
```

(After the search step in [Chapter 19](19-small-steps.html), the call
becomes `ListSnippets("", 2)`, as in the reference copy.)

`:memory:` gives every test its own empty database that disappears
when it is closed. No files, no cleanup, no test that depends on what
another test left behind. This is where `SetMaxOpenConns(1)` from
[Chapter 15](15-scaffolding.html) pays off: an in-memory database
belongs to one connection, and a second connection would see an empty
one.

`t.Helper()` makes failures point at the line in the test that called
the helper, not inside the helper. `t.Cleanup` runs when the test
ends, whether it passed or not.

One test checks two things at once here: the order and the limit.
Three snippets, a limit of two, and the expected two are named. A test
that created two snippets with a limit of 50 would pass even if the
limit were ignored.

## Handler tests through the router

```go
func newTestServer(t *testing.T) *httptest.Server {
	t.Helper()
	a, err := newApp(newTestStore(t))
	if err != nil {
		t.Fatal(err)
	}
	srv := httptest.NewServer(a.routes())
	t.Cleanup(srv.Close)
	return srv
}
```

`httptest.NewServer` starts a real HTTP server on a free local port,
with the app's real router. The tests then send real requests. This
tests what a user sees: the routes, the status codes, the HTML. A
handler test that called `a.home(w, r)` directly would skip the router,
and a wrong route pattern would go unnoticed.

The validation test is a **table test**: one loop over cases, each run
as a subtest with `t.Run`, so a failure names the case:

```go
func TestCreateValidation(t *testing.T) {
	srv := newTestServer(t)
	tests := []struct {
		name, title, body string
	}{
		{"empty title", "", "body"},
		{"empty body", "title", "   "},
		{"long title", strings.Repeat("a", maxTitle+1), "body"},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			res := create(t, srv, tt.title, tt.body)
			if res.StatusCode != http.StatusUnprocessableEntity {
				t.Errorf("got %d, want 422", res.StatusCode)
			}
		})
	}
}
```

The `create` helper posts the form with a client that does not follow
redirects, so the test can see the 303 and its `Location` header. The
full files are in `projects/03-snipbox-v1/finished/`
([store_test.go](../projects/03-snipbox-v1/finished/store_test.go),
[handlers_test.go](../projects/03-snipbox-v1/finished/handlers_test.go)).

Run them:

```bash
go test ./...
go test -v ./...
```

    ok  	example.com/snipbox	0.008s

and with `-v`, one line per test and subtest:

    === RUN   TestCreateValidation
    === RUN   TestCreateValidation/empty_title
    === RUN   TestCreateValidation/empty_body
    === RUN   TestCreateValidation/long_title
    --- PASS: TestCreateValidation (0.00s)
        --- PASS: TestCreateValidation/empty_title (0.00s)
        --- PASS: TestCreateValidation/empty_body (0.00s)
        --- PASS: TestCreateValidation/long_title (0.00s)

Read the test code Claude wrote with the same care as the app code.
A test is a claim about behaviour; check that it claims the right
thing.

## Do the tests test anything?

A passing test proves less than it seems. It proves that the code does
not violate what the test checks. If the test checks little, it proves
little. The direct way to find out: break the code on purpose, and see
whether a test fails.

Reverse the order of the list in `store.go` (`ORDER BY id ASC`):

    --- FAIL: TestListSnippetsNewestFirst (0.00s)
        store_test.go:51: got [{ID:1 Title:first Body:x Created:2026-12-16 05:03:34 +0000 UTC} {ID:2 Title:second Body:x Created:2026-12-16 05:03:34 +0000 UTC}], want third and second
    FAIL
    FAIL	example.com/snipbox	0.008s

Remove the length check on the title in `createSnippet`:

    --- FAIL: TestCreateValidation (0.00s)
        --- FAIL: TestCreateValidation/long_title (0.00s)
            handlers_test.go:94: got 303, want 422

Both caught. Now remove the length check on the *body*:

```bash
go test -count=1 ./...
```

    ok  	example.com/snipbox	0.007s

Nothing fails. There is no test for the 20000-character limit, so the
limit can disappear without anyone noticing. (`-count=1` stops Go from
reusing a cached result.) Undo each change with `git restore`.

This is a manual form of mutation testing, and it takes a minute per
change. Do it for the rules that matter: limits, access checks,
escaping. You can ask Claude to do it too:

```text
In store.go, change ORDER BY id DESC to ORDER BY id ASC, run
go test ./..., show me which test fails, then restore the line with
git restore store.go.
```

::: warn
A test that Claude wrote together with the code it tests shares
Claude's understanding of the task. If the understanding is wrong, both
are wrong in the same way, and the test passes. Tests written from the
spec, or test first (next section), are less likely to share the
mistake.
:::

## Test first: the raw view

The spec's raw view is still missing. Build it the other way round:
the test first, then a run that shows it fail, then the code.

```text
Add GET /snippets/{id}/raw (spec.md) test first:
1. Write TestRawSnippet in handlers_test.go: create a snippet whose
   body is <b>hello</b>, GET its /raw URL, expect 200, Content-Type
   text/plain; charset=utf-8, and the body unchanged.
2. Run it and show me that it fails, and why.
3. Then implement the handler and the route, and run go test ./...
Do not change the test after step 2 without asking me.
```

Step 2 is the point. A test that has never failed has not been shown
to detect anything. Here it fails for the expected reason:

    --- FAIL: TestRawSnippet (0.00s)
        handlers_test.go:120: got status 404, want 200
    FAIL
    FAIL	example.com/snipbox	0.003s

404, because the route does not exist yet. If it had failed for another
reason (a compile error, a wrong helper), the test itself would need
fixing first. After step 3:

    === RUN   TestRawSnippet
    --- PASS: TestRawSnippet (0.00s)
    PASS
    ok  	example.com/snipbox	0.004s

The test's body is `<b>hello</b>`, not plain text, so a raw view that
escaped HTML would fail it. The test file is
[`exercises/18/raw_test.go`](../exercises/18/raw_test.go). The reference
copy of v1 checks the raw view inside `TestCreateAndView` instead; both
are fine.

The last line of the prompt protects the process. When an
implementation does not pass its test, the easy way out is to change
the test. Sometimes the test really is wrong; then you decide, not
Claude.

## The race detector

```bash
go test -race ./...
```

    ok  	example.com/snipbox	1.046s

`-race` builds the program with checks for data races: two goroutines
using the same memory at the same time, at least one of them writing.
An HTTP server runs every request in its own goroutine, so a shared map
or counter without a lock is a race. Snipbox v1 has no shared mutable
state besides the database, and the race detector finds nothing.
[Chapter 25](25-stability-scan.html) has a version where it does.

The race detector needs cgo, and therefore a C compiler. On Linux and
macOS with the usual developer tools, it works. On Windows without a C
compiler, `go test -race` fails with an error about cgo; that is why
`CLAUDE.md` says to add `-race` where available.

## Coverage

```bash
go test -cover ./...
```

    ok  	example.com/snipbox	0.008s	coverage: 66.7% of statements

Per function:

```bash
go test -coverprofile=cover.out ./...
go tool cover -func=cover.out
```

    example.com/snipbox/app.go:92:		serverError	0.0%
    example.com/snipbox/handlers.go:29:	healthz		0.0%
    example.com/snipbox/handlers.go:38:	newSnippetForm	0.0%
    example.com/snipbox/handlers.go:42:	createSnippet	77.8%
    example.com/snipbox/handlers.go:99:	rawSnippet	80.0%
    example.com/snipbox/main.go:12:		main		0.0%
    example.com/snipbox/store.go:60:	Ping		0.0%
    ...
    total:					(statements)	66.7%

(`go tool cover -html=cover.out` shows the same in a browser, with
uncovered lines in red.) Coverage shows what the tests never *ran*.
It does not show what they checked: the body limit line in
`createSnippet` runs in every validation test, so it counts as covered,
and removing it broke no test. Use coverage to find untested
functions (`healthz`, the new-snippet form), not as a score to raise.
`main` at 0% is normal; it is checked by running the program.

## Tests in the prompt loop

From now on, a feature prompt includes its tests:

- **For new behaviour**: test first, show the failure, then implement.
- **For a bug**: a test that reproduces it, then the fix. The test
  stays and keeps the bug from returning.
- **For a refactoring**: no test changes at all; the existing tests
  must pass before and after ([Chapter 21](21-refactoring.html)).

And `go test ./...` runs before every commit.

## Homework

Work in your Snipbox repository. Solutions are Go files in
`exercises/18/homework/solutions/` that you can copy next to the
existing tests.

::: homework
### Problem 1 — The body limit

Write a test for acceptance criterion 8 of the spec (a body of 20000
characters is accepted, 20001 is rejected). Show that it fails when
the body length check is removed. Add a case that would fail if the
length were counted in bytes.

### Problem 2 — A test that passes for the wrong reason

`TestBodyIsEscaped` only checks that `<script>alert(1)` is not on the
page. In the Chapter 17 challenge, it passed on the broken copy, where
the page was a 500. Rewrite it so that it fails on the broken copy and
passes on the working one.

### Problem 3 — The uncovered handlers

`healthz` and `newSnippetForm` are at 0% coverage. Write tests for
both. For each, say in one sentence what a bug there would look like
to a user.

### Challenge — A regression test

Write a test that would have caught the Chapter 17 panic (the home page
with an empty result). Run it against the broken copy (with only the
embed fixed) and against your working copy.
:::

Stuck or finished? Open the
[homework solutions page](18-tests-solutions.html).
