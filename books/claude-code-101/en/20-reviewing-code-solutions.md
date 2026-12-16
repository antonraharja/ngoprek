# 20. Reviewing Claude's code — Homework solutions

The full list of findings is in
`exercises/20/homework/solutions/findings.txt`. The outputs below come
from a run on a server set to UTC+7; the times in your output depend on
your time zone and the moment you run it.

## Problem 1 — The rest of the expiry patch

**How to think about it.** Go through the reading order once more, slowly.
For every line that reads input, ask what happens with an empty value, a
negative value, a huge value and text. For every query, ask which rows it
returns and which it no longer returns. For every new name, check that
something uses it.

**Findings.** The three from the chapter, then the rest:

| # | Where | Category | Finding |
|---|---|---|---|
| 1 | `static/style.css` | Scope creep | Link color and page width changed; not part of the task |
| 2 | `handlers_test.go`, after line 91 | Changed test | The "long title" case of `TestCreateValidation` was removed for no reason |
| 3 | `store.go:55-57` | Invented behavior, swallowed error | The comment claims SQLite removes expired rows; it does not. The `ALTER TABLE` error is ignored on every start |
| 4 | `handlers.go:13` | Scope creep | `listSize = 50` renamed to `pageLimit` and raised to 100 |
| 5 | `handlers.go:51` | Swallowed error | `days, _ := strconv.Atoi(...)`: `seven` becomes 0 |
| 6 | `handlers.go:52-54` | Made-up default | An empty or unparsable field becomes 7 days. Nobody decided that |
| 7 | `handlers.go:51` | Missing validation | Negative days create an expired snippet; a large number overflows `time.Duration` and gives a date in 1989 |
| 8 | `store.go:69-71` | Bug (time zone) | `expires` is formatted in local time, `created` and the comparison in UTC. On a server at UTC+7 a snippet lives 7 hours longer than asked; at UTC-5, 5 hours shorter |
| 9 | `store.go:91`, `store.go:94` | Bug (SQL precedence) | `WHERE expires > ? AND title LIKE ? OR body LIKE ?` is read as `(expires > ? AND title LIKE ?) OR body LIKE ?`: expired snippets come back in search results when their body matches |
| 10 | `store.go:79` | Missing requirement | `Snippet` does not check `expires`: an expired snippet is still served at `/snippets/{id}` and `/raw` |
| 11 | `store.go:91` | Data compatibility | Every snippet created before the patch has `expires` NULL. `NULL > ?` is not true, so all old snippets disappear from the list |
| 12 | `store.go:33`, `store.go:134` | Dead code | The `Expires` field is never filled (the queries do not select it), and `isExpired` is never called |

Line numbers refer to the files after the patch is applied.

**Common mistakes.** Stopping after the compiler and the tests agree.
Every finding above passes `go vet` and `go test`. Also: counting finding
7 as two separate bugs. Negative values and overflow are the same missing
check: the value must be in a range that someone decided on.

## Problem 2 — Prove it

**How to think about it.** Each proof is a sequence of commands whose
output is wrong in a way anybody can see. The data compatibility finding
needs a database that v1 wrote, so start v1 first.

**Worked solution.** Build both versions, then run v1 and create one
snippet:

```bash
curl -s -o /dev/null -w "%{http_code}\n" -d "title=Old note&body=written with v1" localhost:4000/snippets
```

Output:

    303

Stop v1 and start the patched build on the same database file. The old
snippet is gone from the list, but its page still works:

```bash
curl -s localhost:4000/ | grep -E 'No snippets|href="/snippets/[0-9]'
curl -s -o /dev/null -w "%{http_code}\n" localhost:4000/snippets/1
```

Output:

    <p>No snippets.</p>
    200

Three snippets with unusual expiry values:

```bash
for d in -1 seven 200000; do
  curl -s -o /dev/null -w "%{redirect_url}\n" \
    -d "title=Days $d&body=deploy notes&expires=$d" localhost:4000/snippets
done
curl -s localhost:4000/ | grep -oE 'href="/snippets/[0-9]+">[^<]*'
```

Output:

    http://localhost:4000/snippets/2
    http://localhost:4000/snippets/3
    http://localhost:4000/snippets/4
    href="/snippets/3">Days seven

Only `seven` is listed: it was turned into the made-up 7 days. `-1` is
already expired, and `200000` overflowed. The search shows all three
again, because of the `OR`:

```bash
curl -s "localhost:4000/?q=deploy" | grep -oE 'href="/snippets/[0-9]+">[^<]*'
curl -s localhost:4000/snippets/2/raw
```

Output:

    href="/snippets/4">Days 200000
    href="/snippets/3">Days seven
    href="/snippets/2">Days -1
    deploy notes

The stored values show the time zone problem and the overflow:

```bash
sqlite3 snipbox.db "SELECT id, title, created, expires FROM snippets"
```

Output:

    1|Old note|2026-12-16 05:09:30|
    2|Days -1|2026-12-16 05:09:38|2026-12-15 12:09:38
    3|Days seven|2026-12-16 05:09:38|2026-12-23 12:09:38
    4|Days 200000|2026-12-16 05:09:38|1989-12-26 12:35:04

`created` is 05:09 UTC; `expires` for "7 days" is 12:09, seven hours
later than 05:09 on the 23rd. Snippet 1 has no `expires` at all.

## Problem 3 — The review prompt

**How to think about it.** A reviewer in a fresh session knows only what
the prompt says. Without the original task it cannot find scope creep;
without "do not change files" it may start fixing; without "how to
reproduce" its findings are hard to check.

**Worked solution.** Compare your prompt against these points:

- The original task, quoted.
- Where the change is (`git diff`, plus new files from `git status`).
- What to look for, in a short list (scope, tests, errors, validation,
  claims, old data).
- No edits.
- A location and a reproduction for each finding.

For this patch, a prompt without the old-data question would most likely
miss finding 11: the reviewer reads the new code, and nothing in the new
code mentions the rows that already exist.

## Challenge — Accept, reject, ask

**How to think about it.** Most findings here are accepted. The ones
that need a decision are about what the feature should do, not about the
code: is 7 days a good default? Should an expired snippet return 404 or
a page saying it expired? Those go back to the spec
([Chapter 11](11-plan-mode-and-specs.html)), not into a fix.

**Worked solution.** One possible set of answers:

- Accept: 2, 3, 5, 7, 8, 9, 10, 11, 12.
- Reject or split out: 1 and 4 (separate commits if wanted, not part of
  this change).
- Ask: 6. The form needs a decision: a required field, a fixed list of
  choices (1, 7, 30 days, never), or no expiry when empty. Whatever is
  chosen goes into the spec.

Two tests that fail before the fix:

```go
func TestSearchHidesExpired(t *testing.T) {
	s := newTestStore(t)
	s.CreateSnippet("old", "deploy notes", -1)
	got, err := s.ListSnippets("deploy", 10)
	if err != nil {
		t.Fatal(err)
	}
	if len(got) != 0 {
		t.Fatalf("got %d snippets, want 0", len(got))
	}
}

func TestExpiredSnippetNotServed(t *testing.T) {
	s := newTestStore(t)
	id, _ := s.CreateSnippet("old", "x", -1)
	if _, err := s.Snippet(id); !errors.Is(err, ErrNotFound) {
		t.Fatalf("got %v, want ErrNotFound", err)
	}
}
```

Both use the patched `CreateSnippet(title, body, days)`. With the patch
as it is, the first finds one snippet and the second finds the expired
snippet.
