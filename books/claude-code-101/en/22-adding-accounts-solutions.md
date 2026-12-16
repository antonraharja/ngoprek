# 22. Adding accounts — Homework solutions

Solution files are in `exercises/22/homework/solutions/`.

## Problem 1 — Tests the plan missed

**How to think about it.** For each test, name the behavior, then the
change that would break it. A test that still passes when the behavior is
removed checks nothing.

**Worked solution.** `exercises/22/homework/solutions/accounts_more_test.go`
adds four tests. Copy it into `projects/04-snipbox-v2/finished/` (or your
own v2) and run:

```bash
go test -count=1 -race -run 'Login|Cookie|Logout|Delete' -v ./... | grep -E '^(---|ok)'
```

Output:

    --- PASS: TestLoginWrongPassword (1.31s)
    --- PASS: TestSessionCookieFlags (0.65s)
    --- PASS: TestLogoutEndsSession (0.65s)
    --- PASS: TestDeleteOverHTTP (1.31s)
    --- PASS: TestCreateNeedsLogin (0.01s)
    --- PASS: TestDeleteSnippetOnlyOwner (0.01s)
    ok  	example.com/snipbox	4.943s

(The `-run` pattern also matches two existing tests.) What each new test
guards:

- `TestLoginWrongPassword`: 401 and no cookie. Breaks if a failed login
  starts a session.
- `TestSessionCookieFlags`: `HttpOnly`, `SameSite=Lax` and `Path=/` on the
  session cookie. Breaks if a flag is dropped in a later edit.
- `TestLogoutEndsSession`: keeps the cookie, logs out, then sends the old
  cookie again and expects a redirect to `/login`. Breaks if logout only
  clears the browser's cookie and leaves the session in the database.
  This is the most important of the four: deleting the cookie alone is a
  common mistake, and a test that only checks the response of `/logout`
  does not see it.
- `TestDeleteOverHTTP`: another user gets 404, the owner gets 303, and
  the snippet is gone afterwards.

The tests take about a second each because bcrypt is slow on purpose.

**Common mistakes.** Checking only that `Set-Cookie` is not empty after
registering. A cookie without `HttpOnly` or with `SameSite=None` passes
that test. Check each attribute by name.

## Problem 2 — Why hash the token?

**How to think about it.** Ask what each table lets the attacker do
*right now*, without further work, and what it lets them do with a lot of
computing time.

**Worked solution.**

- `users`: names and bcrypt hashes. The attacker cannot log in with a
  hash. They can try to guess passwords offline: each guess costs a
  bcrypt computation, which is slow on purpose, and the salt means each
  user must be attacked separately. Short or common passwords will still
  fall, which is why there is a minimum length.
- `sessions`: SHA-256 hashes of tokens and their user ids. The cookie
  must contain the token, and SHA-256 cannot be reversed. A token is 32
  random bytes, so guessing one from its hash is not possible in
  practice. The attacker learns who had sessions and until when, nothing
  more.
- If the table stored the token itself, every row would be a working
  login for 7 days. A leaked backup would give access to every logged-in
  account without guessing anything.

A fast hash like SHA-256 is fine for tokens and wrong for passwords. A
token has 256 random bits; a password has far fewer, and a fast hash lets
an attacker try billions of guesses per second.

## Problem 3 — 404 or 403?

**How to think about it.** Find the function that answers each request:
`visibleSnippet`, `requireLogin` or `DeleteSnippet`.

**Worked solution.** With `ana` and `budi` registered, Ana's private
snippet 1 and Ana's public snippet 2:

| Request | Status | Why |
|---|---|---|
| Visitor opens snippet 1 | 404 | `visibleSnippet`: not public, no user |
| Budi opens snippet 1 | 404 | `visibleSnippet`: not public, not the owner |
| Budi deletes snippet 2 | 404 | `DeleteSnippet` affects no row because of `owner_id = ?` |
| Visitor posts to `/snippets` | 303 to `/login` | `requireLogin` |

The `curl` checks for the last two:

```bash
curl -s -o /dev/null -w "%{http_code}\n" -b ana.jar -d "title=Public one&body=x&public=on" localhost:4000/snippets
curl -s -o /dev/null -w "%{http_code}\n" -b budi.jar -X POST localhost:4000/snippets/2/delete
curl -s -o /dev/null -w "%{http_code} %{redirect_url}\n" -d "title=x&body=y" localhost:4000/snippets
```

Output:

    303
    404
    303 http://localhost:4000/login

Snipbox never answers 403 for these. A 403 would say "this exists, and
you may not have it", which for a private snippet is already more than
the visitor should learn.

## Challenge — Migrate v1 data

**How to think about it.** v2 needs `owner_id` and `public` on every
snippet, and an owner must be a row in `users`. SQLite can add a column
with `ALTER TABLE`, but not a `NOT NULL REFERENCES` column with a non-NULL
default while foreign keys are on. The usual SQLite way is: create the
new table, copy, drop the old one, rename.

**Worked solution.** `exercises/22/homework/solutions/migrate-v1-to-v2.sql.txt`:

- creates `users` with one account, `imported`, whose `password_hash` is
  a single zero byte. bcrypt rejects it as a hash, so no password logs in;
- copies every snippet into the new table with that owner and
  `public = 1` (in v1 everything was visible to everyone, so making them
  private would change what people could see);
- drops the old table and renames the new one, all in one transaction.

v2 creates the indexes and the `sessions` table itself on the next
start. On a copy of a v1 database with one snippet:

```bash
sqlite3 snipbox.db ".backup mig.db"
sqlite3 mig.db < migrate-v1-to-v2.sql.txt
sqlite3 mig.db "SELECT s.id, u.name, s.title, s.public FROM snippets s JOIN users u ON u.id = s.owner_id; PRAGMA foreign_key_check;"
```

Output:

    1|imported|Greeting|1

`PRAGMA foreign_key_check` prints nothing: every `owner_id` points to a
user. Started on `mig.db`, v2 lists the snippet as owned by `imported`,
and a login as `imported` answers 401.

**Common mistakes.** Running the migration on the only copy. Make the
backup first, and keep it until the migrated app has run for a while.
Also: letting Claude run a migration against the real database file
during a session. Give it a copy, and deny writes to the real file in the
project settings ([Chapter 14](14-permissions-and-settings.html)).
