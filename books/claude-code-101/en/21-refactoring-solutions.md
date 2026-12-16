# 21. Refactoring — Homework solutions

Solution files are in `exercises/21/homework/solutions/`.

## Problem 1 — Fill the net

**How to think about it.** Functions at 0.0% are not run by any test.
Partly covered functions are a second question: which branch is missing,
and does the refactor touch it?

**Worked solution.** Three functions show 0.0%: `healthz`,
`newSnippetForm` and `Ping` (which `healthz` calls). Tests to ask for:

- `GET /healthz` returns 200, content type `text/plain; charset=utf-8`,
  and the body `ok` followed by a newline.
- `GET /snippets/new` returns 200 and a page with a form that posts to
  `/snippets` and has fields named `title` and `body`.

A prompt:

```text
Add tests to handlers_test.go for the current behavior of:
- GET /healthz: status 200, Content-Type text/plain; charset=utf-8,
  body "ok\n"
- GET /snippets/new: status 200, the page has a form with
  action="/snippets" and inputs named title and body

Use the existing helpers newTestServer and get. Do not change any
non-test file. If the current behavior differs from what I listed,
keep the test matching the current behavior and tell me.
```

**Common mistakes.** Asking for "more tests" with no list. The answer is
usually many tests for code that is already covered, because that is the
code that is easy to test.

## Problem 2 — Two refactors, two commits

**How to think about it.** The order does not matter, the separation
does. Each step gets the same three checks.

**Worked solution.** The book's reference steps, in a repository made
from `exercises/21/before/`:

```bash
git diff --stat                    # after the first refactor
```

Output:

     store.go | 42 +++++++++++++++++++++---------------------
     1 file changed, 21 insertions(+), 21 deletions(-)

```bash
git diff --stat                    # after the second refactor
```

Output:

     handlers.go | 29 ++++++++++++++---------------
     1 file changed, 14 insertions(+), 15 deletions(-)

`git diff --stat -- '*_test.go'` printed nothing both times, and
`go test -count=1 ./...` passed after each step. The log:

```bash
git log --oneline
```

Output:

    5cb5dc2 Extract snippetFromURL from viewSnippet and rawSnippet
    daef4ce Extract scanSnippet from Snippet and ListSnippets
    53192e1 Snipbox before refactoring

The reference result is identical to `projects/03-snipbox-v1/finished/`.
Your result, written by Claude, will differ in names, comments or the
order of functions. Sort each difference from `diff -r` into one of two
groups:

- **Form**: a different name for the helper, a different comment, the
  function placed elsewhere in the file. Fine.
- **Behavior**: a different status code (for example 400 instead of 404
  for `/snippets/abc`), a different error message, an error that is no
  longer wrapped. Not fine in a refactor. The `TestViewNotFound` test
  checks the 404 for `/snippets/abc` and `/snippets/0`, so a change there
  would fail the run; a change in an error message would not.

`exercises/21/snapshot-pages.sh` finds behavior differences that the
tests do not check.

## Problem 3 — Extract the validation

**How to think about it.** This refactor adds a new function and a new
test file. The existing tests must stay as they are: they check the
handler from the outside, and the handler must behave the same.

**Worked solution.** A prompt:

```text
Refactor createSnippet in handlers.go: move the title and body checks
into a function validateSnippet(title, body string) []string that returns
one message per problem, or nil. The title passed in is already trimmed,
as now. createSnippet calls it and behaves exactly as before.

Add validate_test.go with a table test for validateSnippet: valid input,
empty title, blank body, both wrong, title at and over the limit using
a multi-byte character, body over the limit.

Do not change handlers_test.go or store_test.go. Run go vet and go test.
```

The result is in `exercises/21/homework/solutions/handlers.go` and
`exercises/21/homework/solutions/validate_test.go`. `createSnippet`
becomes shorter:

```go
	title := strings.TrimSpace(r.PostForm.Get("title"))
	body := r.PostForm.Get("body")

	if problems := validateSnippet(title, body); len(problems) > 0 {
		a.render(w, r, http.StatusUnprocessableEntity, "new.html", map[string]any{
			"Problems": problems, "Title": title, "Body": body,
		})
		return
	}
```

Copied into v1, both files pass:

```bash
go test -count=1 ./...
```

Output:

    ok  	example.com/snipbox	0.008s

The test uses `é`, which is two bytes in UTF-8, so a title of 100 `é`
characters is 200 bytes. The test fails if the limit is ever counted in
bytes instead of characters.

**Common mistakes.** Letting the new function trim the title as well.
That looks harmless, but the handler already trims it and passes the
trimmed title back to the form; trimming in two places is how the two
drift apart later.

## Challenge — A refactor that is not one

**How to think about it.** What does an HTTP response look like when an
error happens halfway through writing it?

**Worked solution.** `render` in Snipbox executes the template into a
`bytes.Buffer`. Only when that succeeds does it write the status and the
body. If the template fails (a missing field, a function that returns an
error), nothing has been sent yet, so `serverError` can still send a
clean 500.

Written straight into the `ResponseWriter`, the template sends the
status 200 and the first part of the page before the error happens. The
status cannot be changed after that. `http.Error` then writes
"Internal Server Error" after the half page, and Go logs a
"superfluous response.WriteHeader call". The browser shows a broken page
with status 200, and a monitoring check that looks at status codes sees
nothing wrong.

The tests still pass because none of them makes a template fail. The
lesson: "simpler" is a claim about the code, not about behavior. The
buffer was there for a reason, and the comment above `render` says so;
a review that reads the comment catches the change.
