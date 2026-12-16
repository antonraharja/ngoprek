# Handoff: raw view charset

## Goal

GET /snippets/{id}/raw returns the body as plain text, shown correctly
in the browser for non-ASCII text (test case: snippet 3, "Grüße").

## Done

- rawSnippet handler and route exist; go test ./... passes.

## Findings

- curl shows the bytes are correct UTF-8: the server sends the right
  body. The HTML view of the same snippet is fine.
- The response header is `Content-Type: text/plain` with no charset, so
  the browser guesses the encoding and guesses wrong.

## Tried, did not work (reverted, do not repeat)

- DSN parameter _encoding=UTF-8: not a valid parameter, OpenStore fails.
- Changes to view.html: the HTML view was never the problem.
- w.Write instead of fmt.Fprint: no effect, the bytes were already right.

## Next step

Set `Content-Type: text/plain; charset=utf-8` in rawSnippet. Add an
assertion for that exact header to the raw view handler test. Run
go test ./... and check snippet 3 in the browser.
