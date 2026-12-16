# 22. Adding accounts

Snipbox v1 has no users. Anyone who can reach it can read and write
everything. Version 2 adds accounts: people register and log in, every
snippet has an owner, a snippet can be private, and owners can delete
their own snippets.

This is the largest change in the book. It touches the schema, every
handler, the templates and the tests, and it is security code: a mistake
here does not show up as a broken page but as someone reading what they
should not. That makes it a good example of how to run a large feature
with Claude: interview, spec, plan, then small commits, each with its
tests.

The finished result is `projects/04-snipbox-v2/finished/`. This chapter
walks through how it is built, and the code it ends with.

## Interview before the plan

A prompt like "add user accounts" leaves dozens of decisions open, and
Claude fills each gap with a reasonable guess. Some of those guesses are
security decisions. Ask for the questions first:

```text
We are adding accounts to Snipbox (see spec.md and CLAUDE.md). Before
any plan, interview me. Ask one question at a time about every decision
this feature needs: data, rules, security, what happens to existing
data, and what is out of scope. Do not suggest answers unless I ask.
When you have no more questions, write the decisions into spec.md
under "v2: accounts" and stop.
```

The questions that matter, with the answers Snipbox v2 uses:

| Question | Decision in v2 |
|---|---|
| What is a valid user name? | 3 to 32 characters: `a-z`, `0-9`, `_`, `-` |
| Password rules? | 10 to 72 bytes. bcrypt reads at most 72 bytes, so a longer password would be silently cut |
| How are passwords stored? | bcrypt, `bcrypt.DefaultCost`, from `golang.org/x/crypto/bcrypt` |
| Where do sessions live? | A `sessions` table. The cookie holds a random token; the table holds only its SHA-256 hash |
| How long does a session last? | 7 days |
| Cookie flags? | `HttpOnly`, `SameSite=Lax`, `Path=/`; `Secure` when the new `-secure-cookies` flag is set |
| Are new snippets public or private? | Private unless the box "Public" is ticked |
| What does a visitor see for someone else's private snippet? | 404, the same as for a snippet that does not exist |
| Who can delete? | Only the owner |
| Existing v1 data? | Not migrated: v2 needs a new database file |
| Out of scope now | Cross-origin request protection, login rate limits, server timeouts, security headers, logging of security events. These are Part 6 |

Every row is a decision someone made, written down. Without the
interview, some of these would still be in the code, as guesses nobody
looked at. The 72-byte limit is a typical example: it is a property of
bcrypt that a quick implementation does not check.

The last two rows need a word. Opening a v1 database with v2 fails at
start:

    2026/12/16 12:14:35 apply schema: SQL logic error: no such column: owner_id (1)

The v1 `snippets` table exists, so `CREATE TABLE IF NOT EXISTS` skips it,
and the index on the missing `owner_id` column fails. That is an
acceptable result for this book, because the failure is loud and the
decision is in the spec. An app with real users would need a migration;
the homework writes one.

The out-of-scope row is the reason Part 6 exists. v2 is not ready for the
internet, and the spec says so. A feature that is deliberately left out
and written down is different from one that was forgotten.

## The plan

With the spec updated, ask for a plan in plan mode
([Chapter 11](11-plan-mode-and-specs.html)), and ask for it to be cut
into commits:

```text
/plan Implement "v2: accounts" from spec.md. Split the work into
commits that each build, pass go vet and go test, and add their own
tests. For each commit list the files, the functions and the tests.
```

A shortened example of the answer:

```text
Commit 1: schema and store
  store.go: tables users, sessions; snippets gets owner_id, public;
  indexes; CreateUser, UserByName, CreateSession, SessionUser,
  DeleteSession; ListSnippets(viewerID, query, limit, offset);
  ErrDuplicate.
  store_test.go: duplicate user, visibility per viewer.
Commit 2: register, login, logout
  auth.go: hashToken, startSession, loadSession, currentUser,
  register, login, logout; templates register.html, login.html.
  handlers_test.go: register sets a cookie, wrong password gives 401.
Commit 3: ownership and private snippets
  requireLogin on GET /snippets/new and POST /snippets; owner set
  from the session; checkbox Public; visibleSnippet returns 404 for
  someone else's private snippet, on the page and on /raw.
  handlers_test.go: create needs login, private hidden from others.
Commit 4: delete
  POST /snippets/{id}/delete, owner only; DeleteSnippet with
  owner_id in the WHERE clause.
  store_test.go: only the owner can delete.
Commit 5: navigation and pages
  base.html shows log in / register or the user name and log out.
```

Read the plan against the spec. Each decision from the table should be
somewhere in it. Check one detail in particular: commit 3 names `/raw`
explicitly. `/raw` is the endpoint that is easiest to forget, because it
does not render a template; a plan that only mentions "the snippet page"
leaves private snippets readable as plain text.

Approve the plan, then let Claude work one commit at a time. After each
commit, do the review from [Chapter 20](20-reviewing-code.html) before
the next one starts:

```text
Do commit 1 of the plan only. Stop after go vet and go test pass,
and show git diff --stat.
```

## The code that comes out

The rest of this chapter is the code of v2: what each part does, and why
it is written that way. Use it as the yardstick for what Claude writes
for you.

### Passwords

```go
hash, err := bcrypt.GenerateFromPassword([]byte(password), bcrypt.DefaultCost)
```

and at login:

```go
if errors.Is(err, ErrNotFound) || bcrypt.CompareHashAndPassword(u.PasswordHash, []byte(password)) != nil {
	a.render(w, r, http.StatusUnauthorized, "login.html",
		map[string]any{"Problems": []string{"Wrong name or password."}, "Name": name})
	return
}
```

bcrypt adds a random salt and is slow on purpose, so a stolen table of
hashes is expensive to attack. The error message is the same for an
unknown name and a wrong password, so the login form does not tell a
visitor which names exist. (It still answers faster for an unknown name,
because no hash is compared. Part 6 closes that gap.)

### Sessions

```go
func (a *app) startSession(w http.ResponseWriter, userID int64) error {
	b := make([]byte, 32)
	if _, err := rand.Read(b); err != nil {
		return err
	}
	token := base64.RawURLEncoding.EncodeToString(b)
	expires := time.Now().Add(sessionLifetime)
	if err := a.store.CreateSession(hashToken(token), userID, expires); err != nil {
		return err
	}
	http.SetCookie(w, &http.Cookie{
		Name:     sessionCookie,
		Value:    token,
		Path:     "/",
		Expires:  expires,
		HttpOnly: true,
		Secure:   a.secureCookies,
		SameSite: http.SameSiteLaxMode,
	})
	return nil
}
```

- The token is 32 bytes from `crypto/rand`, not `math/rand`. A
  predictable token is a session anyone can guess.
- Only `hashToken(token)`, a SHA-256 hash, is stored. Someone with a copy
  of the database gets hashes, which do not work as cookies.
- `HttpOnly` keeps the cookie away from JavaScript; `SameSite=Lax` stops
  the browser from sending it with most requests started by other
  sites.

`loadSession` runs before every handler. It looks up the cookie's hash
and, if the session exists and has not expired, puts the user into the
request context. `currentUser(r)` reads it back, and `requireLogin`
redirects to `/login` when there is no user.

### Who may see what

```go
u := currentUser(r)
if !sn.Public && (u == nil || u.ID != sn.OwnerID) {
	a.notFound(w, r)
	return Snippet{}, false
}
```

This check is in `visibleSnippet`, which both the page and `/raw` use.
It answers 404, not 403: a 403 would confirm that a snippet with that
number exists. The list query applies the same rule in SQL:

```sql
WHERE (s.public = 1 OR s.owner_id = ?)
```

The viewer id is 0 for visitors, and no user has id 0.

Delete puts the owner into the `WHERE` clause, so the database enforces
the rule even if a handler forgets to:

```go
res, err := s.db.Exec(`DELETE FROM snippets WHERE id = ? AND owner_id = ?`, id, ownerID)
```

Zero rows affected becomes `ErrNotFound`, and the handler answers 404.

## Check it

Tests first:

```bash
cd projects/04-snipbox-v2/finished
go test -count=1 -v ./... | grep -E '^(--- |ok)'
```

Output:

    --- PASS: TestHomeEmpty (0.00s)
    --- PASS: TestCreateNeedsLogin (0.00s)
    --- PASS: TestBodyIsEscaped (0.07s)
    --- PASS: TestPrivateSnippetHiddenFromOthers (0.14s)
    --- PASS: TestCreateUserDuplicate (0.00s)
    --- PASS: TestListSnippetsVisibility (0.00s)
    --- PASS: TestListSnippetsSearchEscapesWildcards (0.00s)
    --- PASS: TestDeleteSnippetOnlyOwner (0.00s)
    ok  	example.com/snipbox	0.224s

Then by hand, with `curl` and one cookie file per user. Start v2 with a
new database file:

```bash
go run . -addr localhost:4000 -db snipbox-v2.db
```

In a second terminal, register `ana` and look at the cookie:

```bash
curl -s -i -c ana.jar -d "name=ana&password=correct horse battery" localhost:4000/register | grep -iE '^(HTTP|location|set-cookie)'
```

Output:

    HTTP/1.1 303 See Other
    Location: /
    Set-Cookie: snipbox_session=11vT0tv4BBYIx2GcgvXKwf6M4QmDc7LY47lUJkHqgKQ; Path=/; Expires=Wed, 23 Dec 2026 05:15:53 GMT; HttpOnly; SameSite=Lax

`Secure` is missing because the server runs without `-secure-cookies`,
which is right for `http://localhost`. On a real server behind HTTPS the
flag must be set ([Chapter 30](30-building-and-deploying.html)).

Ana creates a private snippet; then Ana, a visitor and a second user
`budi` try to read it, and Budi tries to delete it:

```bash
curl -s -o /dev/null -w "%{http_code} %{redirect_url}\n" -b ana.jar -d "title=Server notes&body=only for ana" localhost:4000/snippets
curl -s -o /dev/null -w "%{http_code}\n" -b ana.jar localhost:4000/snippets/1
curl -s -o /dev/null -w "%{http_code}\n" localhost:4000/snippets/1
curl -s -o /dev/null -c budi.jar -d "name=budi&password=another fake password" localhost:4000/register
curl -s -o /dev/null -w "%{http_code}\n" -b budi.jar localhost:4000/snippets/1/raw
curl -s -o /dev/null -w "%{http_code}\n" -b budi.jar -X POST localhost:4000/snippets/1/delete
```

Output:

    303 http://localhost:4000/snippets/1
    200
    404
    404
    404

What the database holds:

```bash
sqlite3 snipbox-v2.db "SELECT id, name, substr(password_hash,1,7)||'...' FROM users"
sqlite3 snipbox-v2.db "SELECT hex(substr(token_hash,1,8))||'...', user_id, expires FROM sessions"
```

Output:

    1|ana|$2a$10$...
    2|budi|$2a$10$...
    EB3655B9A6FFDE18...|1|2026-12-23 05:15:53
    AE16CD0E34DFBF0E...|2|2026-12-23 05:15:53

`$2a$10$` is the start of a bcrypt hash with cost 10. The session table
holds hashes, not the token from the cookie.

::: try-this
Log in as `ana` with a wrong password and check the status code. Then
register `ana` a second time. Which status codes do you get, and where in
`auth.go` does each come from?
:::

## What v2 does not do yet

v2 is correct for honest users. It is not yet hardened against hostile
ones. These are known and deliberately left for Part 6:

- No protection against cross-site requests: another site can make a
  logged-in user's browser send a `POST` to Snipbox
  ([Chapter 26](26-security-review.html)).
- No limit on login attempts.
- Login is faster for unknown names than for wrong passwords.
- No timeouts on the HTTP server and no limit on request body size
  ([Chapter 25](25-stability-scan.html)).
- No security headers.
- No log of logins, failures and denied requests
  ([Chapter 29](29-logging-security-events.html)).

Write such a list for every feature that is security-relevant and not
finished. A scan in Part 6 will find these; the point of the list is
that you knew before the scan did.

## Homework

Files for the homework are in `exercises/22/`.

::: homework
### Problem 1 — Tests the plan missed

The v2 tests do not check a failed login, the cookie flags, logout, or
delete through HTTP. Write the tests (or the prompt for them), as a new
file next to the existing tests, using the `testClient` helpers in
`handlers_test.go`. Each test must fail if the behavior it checks is
removed.

### Problem 2 — Why hash the token?

A copy of `snipbox-v2.db` leaks. Explain what an attacker can and cannot
do with the `users` table and with the `sessions` table. Then explain
what would change if the session table stored the token itself.

### Problem 3 — 404 or 403?

For each of these, say whether Snipbox v2 answers 404, 403, 303 or
something else, and why: a visitor opens a private snippet; Budi opens
Ana's private snippet; Budi deletes Ana's public snippet; a visitor posts
to `/snippets`. Check your answers with `curl`.

### Challenge — Migrate v1 data

Write a migration that converts a v1 database to the v2 schema, keeping
every snippet. Decide who owns the old snippets and whether they are
public, and make sure nobody can log in as that owner. Test it on a copy
of a v1 database and start v2 on the result.
:::

Stuck or finished? Open the
[homework solutions page](22-adding-accounts-solutions.html).
