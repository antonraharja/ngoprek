# Snipbox spec (v2)

## Purpose

Snipbox stores text snippets (code, commands, notes) and shows them on
the web, so they can be shared by link. Version 2 adds accounts. It is
still for one team on one server: it is not hardened for the open
internet (see "Not in v2").

## Users and scope

Visitors can read public snippets. To create a snippet, a visitor
registers or logs in. Every snippet has an owner. A snippet is public
or private; private snippets are visible only to their owner. Owners
can delete their own snippets. Nothing can be edited.

## Behaviour

### GET /

The snippets the viewer may see (public ones, and the viewer's own when
logged in), newest first, 20 per page: title (a link to the snippet),
owner, created time, and "private" for private snippets. With no
snippets: the text "No snippets.".

Pages: `page` parameter, 1 or more; anything else means 1. "Newer" and
"Older" links when there are such pages. The links keep `q`.

A search form (method GET, one field `q`). With a non-empty `q` (spaces
trimmed), only snippets whose title or body contains `q` are listed.
The match is case-insensitive for ASCII letters. `%` and `_` in `q`
match themselves. The field keeps the searched value.

### GET /snippets/new

Login required: visitors are redirected (303) to `/login`.

A form: title (text), body (textarea), a "Public" checkbox (not ticked
by default), a Save button.

### POST /snippets

Login required, as above. The owner is the logged-in user. Validates the
form:

- title, spaces trimmed: 1 to 100 characters;
- body: 1 to 20000 characters, and not only white space.

Invalid: answers 422 with the form again, one message per problem, and
the entered title and body kept. Nothing is stored.

Valid: stores the snippet and answers 303 to `/snippets/{id}`.

### GET /snippets/{id}

`id` must be a positive integer; anything else, an id that does not
exist, or a private snippet of someone else answers 404 with a
"Not found" page. The answer is the same in all three cases.

Shows the title, the owner, the created time (`2 Jan 2006 15:04`, UTC), a link to
the raw view, and the body in `<pre><code>`, HTML-escaped, with line
breaks and indentation kept. The owner also sees a Delete button.

### GET /snippets/{id}/raw

The body exactly as stored, `Content-Type: text/plain; charset=utf-8`.
404 as above, including for a private snippet of someone else.

### POST /snippets/{id}/delete

Login required. Deletes the snippet if the logged-in user owns it and
answers 303 to `/`. Otherwise 404.

### Accounts

- `GET /register`, `POST /register`: name and password. The name is 3 to
  32 characters of `a-z`, `0-9`, `_`, `-`; the password 10 to 72 bytes
  (bcrypt reads at most 72). Invalid input or a taken name answers 422
  with the form and messages; the name is kept, the password is not.
  Success logs the user in and answers 303 to `/`.
- `GET /login`, `POST /login`: a wrong name or password answers 401 with
  "Wrong name or password." (the same text for both). Success answers
  303 to `/`.
- `POST /logout`: deletes the session in the database and the cookie,
  then 303 to `/`.
- Passwords are stored as bcrypt hashes, `bcrypt.DefaultCost`.
- Sessions: a 32-byte random token from `crypto/rand` in the cookie
  `snipbox_session` (`HttpOnly`, `SameSite=Lax`, `Path=/`, and `Secure`
  with `-secure-cookies`). The database stores only the SHA-256 hash of
  the token. Sessions last 7 days.

### GET /healthz

Pings the database. `200` with body `ok` and a newline, as text/plain.
`500` if the ping fails.

### GET /static/...

The CSS file. Embedded in the binary.

### Errors

An unexpected error answers 500 with the text "Internal Server Error".
The details go to the log, never to the response.

## Data

Three SQLite tables:

| Table | Columns |
|---|---|
| users | id, name (unique), password_hash, created |
| snippets | id, owner_id (references users, delete cascades), title, body, public (0 or 1), created |
| sessions | token_hash (primary key), user_id (references users, delete cascades), expires |

Times are UTC, `YYYY-MM-DD HH:MM:SS`. Indexes: `snippets(owner_id, id)`
and `snippets(public, id)`. Foreign keys are on.

The schema is created with `CREATE TABLE IF NOT EXISTS` when the
program starts. No migrations tool. A v1 database file is not migrated:
v2 refuses to start on it ("no such column: owner_id") and needs a new
file.

## Technology

- Go 1.26, one package `main`.
- `net/http` with method and path patterns (`GET /snippets/{id}`).
- `html/template`; templates and CSS embedded with `embed`.
- `modernc.org/sqlite` (no cgo) and `golang.org/x/crypto/bcrypt`. No
  other modules.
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
| `-secure-cookies` | Send the session cookie only over HTTPS. Off unless given |

If either is empty, Snipbox prints the usage to stderr and exits with
status 2.

## Acceptance criteria

The v1 criteria still hold, with these changes: criterion 4 needs a
logged-in user, and criterion 5 reads "With 25 public snippets, `GET /`
lists 20, newest first, and an Older link". New criteria:

14. A visitor who opens `/snippets/new` or posts to `/snippets` is
    redirected (303) to `/login`.
15. Registering sets a cookie `snipbox_session` with `HttpOnly` and
    `SameSite=Lax`; the `sessions` table holds no token in plain text.
16. A private snippet answers 200 to its owner and 404 to a visitor and
    to another user, both on its page and on `/raw`.
17. Another user's delete answers 404 and deletes nothing; the owner's
    delete answers 303 and the snippet is gone.
18. A wrong password answers 401 and sets no cookie. Registering a taken
    name answers 422.
19. After logout, the old cookie no longer works.

## Not in v2

Known and deliberately left for Part 6, before Snipbox leaves the team
network:

- Protection against cross-site requests (CSRF).
- A limit on login attempts.
- Equal login time for unknown names and wrong passwords.
- Server timeouts and a request body size limit.
- Security headers.
- Logs of security events (logins, failures, denied requests).

## Later

- Edit: needs a decision on history.
- Expiry dates: need decisions about deletion and a background job.
- Syntax highlighting: needs a library or JavaScript.
- A JSON API: no client needs it yet.
- Keyset pagination and full-text search (Chapter 24): not needed at the
  current size.
