# 16. The first feature — Homework solutions

The files for these problems are in `exercises/16/homework/`.

## Problem 1 — The raw view

**Problem.** Write the prompt for `GET /snippets/{id}/raw`.

**How to think about it.** Copy the facts from the spec, not from
memory: the content type, "the body exactly as stored", and the same
404 rules as the snippet page. Then say which code to reuse, and how
the result will be checked.

**Worked solution.**

```text
Add GET /snippets/{id}/raw as described in spec.md: the body exactly
as stored, Content-Type text/plain; charset=utf-8, and 404 for the
same cases as GET /snippets/{id}. Reuse the id parsing and lookup of
viewSnippet instead of copying it. Add a "raw" link on the snippet
page. Done when go vet ./... passes and curl shows a snippet whose body
contains <b> unchanged, with the text/plain content type.
```

Two details matter. "Reuse instead of copying" prevents a second copy
of the id parsing that can drift from the first (in Part 6, a copied
lookup that skipped a check becomes a security finding). And the check
uses a body with `<b>` in it, because a raw view that accidentally
escapes HTML would pass a check with plain text.

**Common mistakes.** Asking for `text/plain` without the charset.
Without it, a browser guesses the encoding, and non-ASCII text can
display wrongly.

## Problem 2 — Review a diff

**Problem.** Find at least four problems in
`exercises/16/homework/02-diff.txt`.

**How to think about it.** Go through the handler checklist from the
chapter (spec rules, returns after errors, what reaches the client)
and the store checklist (parameters, errors), then the template.

**Worked solution.**

1. **Stored XSS.** `template.HTML(strings.ReplaceAll(sn.Body, "\n",
   "<br>"))` tells `html/template` that the body is safe HTML. A body
   containing `<script>` is sent to the browser as a script. The goal
   (keep line breaks) does not need HTML at all: `<pre>` keeps them.
   `CLAUDE.md` forbids `template.HTML` for user input for this reason.
2. **SQL injection.** The id from the URL is pasted into the SQL text
   with `fmt.Sprintf`. A request for `/snippets/1 OR 1=1` (URL-encoded)
   changes the query. Use `?` parameters, and parse the id as a number
   first.
3. **Wrong status for bad ids, and all errors hidden as 404.** Every
   error from `scanSnippet` becomes 404, including a database failure,
   which should be a 500 in the log. And the handler bypasses the store
   (`a.store.db` directly), so the store's `ErrNotFound` handling is
   not used.
4. **Missing `return` after `http.Error`.** If `ParseForm` fails, the
   handler writes 400 and then continues.
5. **Bytes instead of characters.** `len(title)` counts bytes. A title
   of 60 Japanese characters can be more than 100 bytes
   and is wrongly rejected. Use `utf8.RuneCountInString`.
6. **Validation does not match the spec.** A body of only spaces is
   accepted; the 422 page gets `nil`, so there are no messages and the
   entered values are lost.
7. **Error details sent to the client.** `http.Error(w, err.Error(),
   500)` shows database error text to the visitor. The spec says the
   details go to the log only.
8. **302 instead of 303.** After a POST, 303 See Other says explicitly
   that the next request is a GET. Browsers treat 302 the same way in
   practice, but the spec says 303.

Items 1 and 2 are the ones that matter most, and neither is visible
when you try the feature in a browser with normal input. That is why
the diff is read, not only the result.

**Common mistakes.** Finding 1 and 2 and stopping, as if the rest were
style. Items 3, 4 and 7 are bugs too.

## Problem 3 — Acceptance criteria with curl

**Problem.** Check criteria 7, 8 and 9 with curl.

**Worked solution.** With the server running on `localhost:4000`.

Criterion 7, an empty title answers 422, shows a message and keeps the
body:

```bash
curl -s -w "\n%{http_code}\n" -d 'title=&body=keep+me' localhost:4000/snippets \
  | sed -n '/<main>/,/<\/main>/p;$p'
```

    <main>

    <h1>New snippet</h1>
    <ul class="problems"><li>Title must be 1 to 100 characters.</li></ul>
    <form method="post" action="/snippets">
      <label for="title">Title</label>
      <input id="title" name="title" maxlength="100" required value="">
      <label for="body">Body</label>
      <textarea id="body" name="body" rows="16" required>keep me</textarea>
      <button type="submit">Save</button>
    </form>

    </main>
    422

Criterion 8, 20000 characters accepted and 20001 rejected. Write the
bodies to files and let curl encode them:

```bash
python3 -c "print('a'*20000,end='')" > b20000.txt
python3 -c "print('a'*20001,end='')" > b20001.txt
curl -s -o /dev/null -w "%{http_code}\n" --data-urlencode title=long \
  --data-urlencode body@b20000.txt localhost:4000/snippets
curl -s -o /dev/null -w "%{http_code}\n" --data-urlencode title=long \
  --data-urlencode body@b20001.txt localhost:4000/snippets
```

    303
    422

Criterion 9, a script in the body is shown as text:

```bash
curl -s -o /dev/null -w "%{redirect_url}\n" --data-urlencode title=xss \
  --data-urlencode 'body=<script>alert(1)</script>' localhost:4000/snippets
curl -s localhost:4000/snippets/2 | grep -n script
```

    http://localhost:4000/snippets/2
    20:<pre><code>&lt;script&gt;alert(1)&lt;/script&gt;</code></pre>

(The id depends on how many snippets you created before.)

**Common mistakes.** Testing limits only from the wrong side. A check
that 20001 is rejected passes for a limit of 100 too. Test both sides
of every boundary: the largest valid value and the smallest invalid
one.

These commands are worth keeping. [Chapter 18](18-tests.html) turns
checks like these into Go tests that run on every change.

## Challenge — Why a buffer

**Worked solution.** With `render` executing directly into `w` and
`{{.Snippet.Titel}}` in `view.html`, a request for a snippet gives:

    HTTP/1.1 200 OK
    Content-Type: text/html; charset=utf-8
    Date: Wed, 16 Dec 2026 05:08:29 GMT
    Content-Length: 380

    <!DOCTYPE html>
    <html lang="en">
    ...
    <main>

    <h1>Internal Server Error

and the log:

    GET /snippets/1: template: view.html:3:14: executing "main" at <.Snippet.Titel>: can't evaluate field Titel in type interface {}
    http: superfluous response.WriteHeader call from main.(*app).serverError (app.go:89)

Line by line:

- `200 OK`: `render` called `w.WriteHeader(200)` before executing the
  template. Once the status is sent, it cannot be changed.
- The HTML up to `<h1>`: the template wrote everything before the
  broken field, and `net/http` sent it.
- `Internal Server Error` in the middle of the page: `serverError`
  called `http.Error`, which writes its text to the same response.
- `superfluous response.WriteHeader call`: `http.Error` tried to set
  status 500, and `net/http` reports that a status was already sent,
  naming the caller.
- `can't evaluate field Titel in type interface {}`: the data is a
  `map[string]any`, so `.Snippet` is an `any` holding a `Snippet`;
  the message names the static type. The position `view.html:3:14` is
  line 3, column 14 of the template.

A monitoring tool counting 5xx responses would not see this error: the
status is 200. With the buffer, the template fails before anything is
written, and the client gets a clean 500.

To undo both changes:

```bash
git restore app.go templates/view.html
```
