# Snipbox spec (v1)

## Purpose

Snipbox stores text snippets (code, commands, notes) and shows them on
the web, so they can be shared by link. Version 1 is for one trusted
team on one server.

## Users and scope

Anyone who can reach the server can read and create snippets. There are
no accounts in v1, so there is nothing private, and nothing can be
edited or deleted through the app. See "Later".

## Behaviour

### GET /

The newest 50 snippets, newest first: title (a link to the snippet) and
created time. With no snippets: the text "No snippets.".

A search form (method GET, one field `q`). With a non-empty `q` (spaces
trimmed), only snippets whose title or body contains `q` are listed.
The match is case-insensitive for ASCII letters. `%` and `_` in `q`
match themselves. The field keeps the searched value.

### GET /snippets/new

A form: title (text), body (textarea), a Save button.

### POST /snippets

Validates the form:

- title, spaces trimmed: 1 to 100 characters;
- body: 1 to 20000 characters, and not only white space.

Invalid: answers 422 with the form again, one message per problem, and
the entered title and body kept. Nothing is stored.

Valid: stores the snippet and answers 303 to `/snippets/{id}`.

### GET /snippets/{id}

`id` must be a positive integer; anything else, or an id that does not
exist, answers 404 with a "Not found" page.

Shows the title, the created time (`2 Jan 2006 15:04`, UTC), a link to
the raw view, and the body in `<pre><code>`, HTML-escaped, with line
breaks and indentation kept.

### GET /snippets/{id}/raw

The body exactly as stored, `Content-Type: text/plain; charset=utf-8`.
404 as above.

### GET /healthz

Pings the database. `200` with body `ok` and a newline, as text/plain.
`500` if the ping fails.

### GET /static/...

The CSS file. Embedded in the binary.

### Errors

An unexpected error answers 500 with the text "Internal Server Error".
The details go to the log, never to the response.

## Data

One SQLite table:

| Column | Type | Notes |
|---|---|---|
| id | INTEGER PRIMARY KEY | |
| title | TEXT NOT NULL | 1-100 characters |
| body | TEXT NOT NULL | 1-20000 characters |
| created | TEXT NOT NULL | UTC, `YYYY-MM-DD HH:MM:SS` |

The schema is created with `CREATE TABLE IF NOT EXISTS` when the
program starts. No migrations tool.

## Technology

- Go 1.26, one package `main`.
- `net/http` with method and path patterns (`GET /snippets/{id}`).
- `html/template`; templates and CSS embedded with `embed`.
- `modernc.org/sqlite` (no cgo). No other modules.
- No JavaScript. No files from a CDN.
- Logging with the standard `log` package: the listen address at start, and the method, path and error of each request that fails with 500
- Tests: store tests on `OpenStore(":memory:")`; handler tests with
  `net/http/httptest` through the full router.

## Configuration

Command-line flags only. No defaults.

| Flag | Meaning |
|---|---|
| `-addr` | Listen address, for example `localhost:4000`. Required |
| `-db` | Path of the SQLite file, created if missing. Required |

If either is empty, Snipbox prints the usage to stderr and exits with
status 2.

## Acceptance criteria

1. `go vet ./...` and `go test ./...` pass.
2. `go run .` with no flags exits with status 2 and prints the usage.
3. `go run . -addr localhost:4000 -db snipbox.db` creates `snipbox.db`
   and serves `GET /` with status 200 and "No snippets.".
4. Creating a snippet through the form redirects (303) to its page,
   which shows the title and body.
5. With 60 snippets, `GET /` lists 50, newest first.
6. `GET /?q=100%25` lists a snippet titled `100% done` and not one
   titled `1000 done`.
7. `POST /snippets` with an empty title answers 422, shows a message
   and keeps the entered body. Nothing is stored.
8. A body of 20000 characters is accepted; 20001 answers 422.
9. A snippet with body `<script>alert(1)</script>` is shown as text:
   the page source contains `&lt;script&gt;`.
10. `GET /snippets/abc`, `GET /snippets/0` and `GET /snippets/999999`
    answer 404.
11. `GET /snippets/{id}/raw` answers with
    `Content-Type: text/plain; charset=utf-8` and the body unchanged.
12. `GET /healthz` answers 200 `ok`.
13. The pages load no file from another host.

## Later

- Accounts and login: everything below that depends on who the user is
  waits for them (v2).
- Private snippets: need accounts.
- Edit and delete: without accounts, anyone could change anything.
- Pagination: 50 newest is enough at first (v2).
- Expiry dates: need decisions about deletion and a background job.
- Syntax highlighting: needs a library or JavaScript.
- A JSON API: no client needs it yet.
- Rate limiting and security headers: before the app leaves the team
  network (Part 6).
