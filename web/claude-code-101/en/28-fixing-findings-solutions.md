# 28. Fixing findings — Homework solutions

The files are in `exercises/28/homework/solutions/`.

## Problem 1 — A test for the view counter

**How to think about it.** The existing test sends concurrent requests
but checks nothing about the result. A test that checks the exact count
turns "lost increments" into a failure that does not need the race
detector, if increments get lost often enough.

**Worked solution.** `exercises/28/homework/solutions/views_test.go`:

```go
func TestViewCountIsExact(t *testing.T) {
	_, srv := newTestServer(t)
	ana := newClient(t, srv)
	ana.register("ana")
	loc := ana.create("popular", "read me", true)

	var wg sync.WaitGroup
	for range 20 {
		wg.Go(func() {
			res, err := http.Get(srv.URL + loc)
			if err != nil {
				t.Error(err)
				return
			}
			res.Body.Close()
		})
	}
	wg.Wait()

	_, body := ana.get(loc) // the 21st view
	if !strings.Contains(body, " 21 views ") {
		t.Fatalf("want 21 views, page says: %q", body[strings.Index(body, `<p class="meta">`):strings.Index(body, "<pre>")])
	}
}
```

On the starter, without `-race`, three runs in a row:

    ok  	example.com/snipbox	0.063s
    ok  	example.com/snipbox	0.063s
    ok  	example.com/snipbox	0.063s

The count was right every time. With `-race` the same test fails with
`WARNING: DATA RACE`. After the mutex fix it passes with `-race`:

    --- PASS: TestViewCountIsExact (1.12s)

So the answer to the question is no: an exact count is a useful test of
the feature, and a poor test of the race. Twenty increments rarely
collide. Keep both: this test for the behaviour, `-race` in CI for the
concurrency.

## Problem 2 — Accept in writing

**How to think about it.** An accepted risk needs the same facts as a
finding (what, where, how bad), plus the reason it is acceptable now and
a condition that ends the acceptance.

**Worked solution.**

    ### 9. Webhook goroutine per snippet — ACCEPTED 2026-12-16

    After the fix, each saved snippet starts one goroutine that posts to
    the webhook and gives up after 5 seconds (notifyClient.Timeout).
    Remaining risk: a slow webhook and a burst of saves keep up to
    (saves per 5 seconds) goroutines and connections open.

    Why accepted: Snipbox has a handful of users; saving requires a login;
    a burst of 1000 saves holds 1000 goroutines for 5 seconds, which the
    server handles.

    Revisit when: Snipbox is opened to public registration, the webhook
    log shows timeouts, or saves per minute exceed 100. The fix then is
    one worker goroutine with a bounded channel, dropping (and logging)
    notifications when the channel is full.

    Owner: ana

A date, a named owner and a concrete trigger make the difference between
an accepted risk and a forgotten one.

## Problem 3 — The shorter highlight

**How to think about it.** Escaping turns `&` into `&amp;` and `<` into
`&lt;`. A query that matches part of such an escape sequence gets
`<mark>` tags inserted into the middle of it.

**Worked solution.** `exercises/28/homework/solutions/highlight_short_test.go`
puts the two versions side by side:

```go
func highlightShort(title, q string) template.HTML {
	t := template.HTMLEscapeString(title)
	eq := template.HTMLEscapeString(q)
	return template.HTML(strings.ReplaceAll(t, eq, "<mark>"+eq+"</mark>"))
}
```

```bash
go test -run TestHighlightShort -v ./...
```

    highlight_short_test.go:25: title="Tom & Jerry" q="amp"
          short: Tom &<mark>amp</mark>; Jerry
          fixed: Tom &amp; Jerry
    highlight_short_test.go:25: title="a < b" q="lt"
          short: a &<mark>lt</mark>; b
          fixed: a &lt; b
    highlight_short_test.go:25: title="<script>alert(1)</script>" q="script"
          short: &lt;<mark>script</mark>&gt;alert(1)&lt;/<mark>script</mark>&gt;
          fixed: &lt;<mark>script</mark>&gt;alert(1)&lt;/<mark>script</mark>&gt;

A search for `amp` makes the title "Tom & Jerry" show as `Tom &amp; Jerry`
with `amp` highlighted: the entity is broken, the browser shows its
characters. The correct version does not match at all, because the title
does not contain "amp".

Is it an XSS? No. The only markup the short version adds is `<mark>` and
`</mark>`. The title and the query are escaped before the replacement, so
neither can contain a `<` of its own, and splitting an entity cannot
create one: `&<mark>lt</mark>;` displays as the text `&lt;`, not as `<`.
It is a display bug. That makes it low severity, and still a reason to
prefer the version that never edits escaped text.

## Challenge — The structural fix for finding 3

**How to think about it.** The bug was possible because `Store.Snippet`
returns any snippet and every handler has to remember the check. Make
the check part of the only way to load a snippet.

**Worked solution.** Two changes:

1. Replace `Store.Snippet(id)` with
   `Store.VisibleSnippet(id, viewerID int64)`, whose query carries the
   rule:

   ```sql
   SELECT ... FROM snippets s JOIN users u ON u.id = s.owner_id
   WHERE s.id = ? AND (s.public = 1 OR s.owner_id = ?)
   ```

   A private snippet of someone else is `ErrNotFound`, exactly like a
   missing one. No handler can get a snippet without passing a viewer.
   (Delete already works this way: `DELETE ... WHERE id = ? AND
   owner_id = ?`.)
2. A test that knows every route with an `{id}`:

   ```go
   var snippetRoutes = []string{"/snippets/%d", "/snippets/%d/raw"}
   ```

   It creates a private snippet for `ana` and requests each route as
   `budi` and as a visitor, expecting 404. A second test fails when a
   route with `{id}` is registered that is not in the list; for that,
   keep the route table in one slice that `routes()` loops over, and
   compare it with `snippetRoutes`.

The second test is the one that would have caught the weekend: the new
`rawSnippet` handler was registered on an existing route, but a new
`/snippets/{id}/download` would have been caught by the list comparison.
