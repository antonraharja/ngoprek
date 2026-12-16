# Handoff: search on the home page

## Goal

GET /?q=... lists snippets whose title or body contains q,
case-insensitive. % and _ in q match themselves. Empty q shows the
normal list (newest 50). From spec.md, section "Search".

## Done

- store.go: ListSnippets(query string, limit int) with LIKE ... ESCAPE '\'.
- escapeLike() escapes \, % and _.
- handlers.go: home passes the trimmed q.
- templates/home.html: GET form with field q, value kept.
- Tests pass for plain match, no match, empty query.

## Tried, did not work

- LOWER(title) LIKE LOWER(?): not needed, LIKE is already
  case-insensitive for ASCII. Reverted.
- GLOB: case-sensitive. Reverted.

## Failing now

TestListSnippetsSearchEscapesWildcards: "100%" also matches "1000 done".
escapeLike is written and both conditions have ESCAPE '\', but the
pattern in ListSnippets is built from query directly; escapeLike is
never called.

## Next step

Build the pattern as "%" + escapeLike(query) + "%". Run go test ./...
Then review the diff and commit as "Add search to the home page".

## Known limitation (decided)

Case-insensitive only for ASCII letters. Accepted; noted in a comment.
