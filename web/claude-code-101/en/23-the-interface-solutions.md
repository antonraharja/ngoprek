# 23. The interface — Homework solutions

Solution files are in `exercises/23/homework/solutions/`: changed
templates, the stylesheet, a screenshot, and `readme.txt` listing the
changes.

## Problem 1 — Audit the templates

**How to think about it.** Go through each template once for each kind
of user: someone on a 320 px phone, someone using only a keyboard,
someone with a screen reader, someone who reads every word of the text.

**Worked solution.** Line numbers refer to `projects/04-snipbox-v2/finished/templates/`.

| Where | Problem | Who is affected | Fix |
|---|---|---|---|
| `register.html:8` | Label says "10 to 72 characters", the server counts bytes | Anyone with accented letters in the password | Say bytes, or count characters on the server with a separate 72-byte cap |
| `base.html:29` | The error list is not announced and not tied to the form | Screen reader users | `role="alert"` on the error block, `aria-describedby` on the form |
| `base.html:12`, `home.html:20` | Two `<nav>` elements without names | Screen reader users | `aria-label="Account"` and `aria-label="Pages"` |
| `home.html:13`, `view.html:4` | Times are UTC and do not say so | Everyone outside UTC | `<time datetime="...">` with "UTC" in the text |
| `static/style.css`, header | The header does not wrap; at 320 px with a long name, Log out is off screen | Phone users | `flex-wrap: wrap` on the header and its nav |
| `view.html` | Delete acts at once, with no confirmation and no undo | Everyone | A confirmation step (see the Challenge) |
| `new.html:7` | `maxlength="100"` counts UTF-16 code units; the server counts characters. An emoji uses two units, so the browser stops at 50 emoji where the server would accept 100 | Users of emoji and some scripts | Drop `maxlength` and rely on the server message, or accept the difference and keep it as a hint |
| `new.html:10` | "Public" with no explanation of what private means | New users | A short hint: "Private snippets are visible only to you" |

**Common mistakes.** Listing only visual problems. The first two rows
cannot be seen in a screenshot at all.

## Problem 2 — Fix the header

**How to think about it.** The header is a flex row with
`justify-content: space-between`. It needs permission to wrap, and so
does the nav inside it, which holds three items when someone is logged
in.

**Worked solution.** A prompt:

```text
@exercises/23/header-320.png This is the snippet page at 320 px wide,
logged in as a user with a 21-character name. The Log out button is
off screen. Fix static/style.css so the header fits at 320 px without
horizontal scrolling. Do not change the templates. Then tell me how to
check the result at 320, 768 and 1280 px.
```

The change in `exercises/23/homework/solutions/static/style.css`:

```diff
-header { display: flex; justify-content: space-between; align-items: center; gap: 1rem; padding: .75rem 1.5rem; background: #fff; border-bottom: 1px solid #ddd; }
-header nav { display: flex; align-items: center; gap: 1rem; }
+header { display: flex; flex-wrap: wrap; justify-content: space-between; align-items: center; gap: 1rem; padding: .75rem 1.5rem; background: #fff; border-bottom: 1px solid #ddd; }
+header nav { display: flex; flex-wrap: wrap; row-gap: .25rem; align-items: center; gap: 1rem; }
```

Screenshots with the fix, logged in and logged out:

```bash
CHROME=google-chrome ./screenshots.sh http://localhost:4000 budi.jar /snippets/1 fixshots/in
CHROME=google-chrome ./screenshots.sh http://localhost:4000 empty.jar / fixshots/out
```

Output:

    wrote fixshots/in/page-320.png
    wrote fixshots/in/page-768.png
    wrote fixshots/in/page-1280.png
    wrote fixshots/out/page-320.png
    wrote fixshots/out/page-768.png
    wrote fixshots/out/page-1280.png

(`empty.jar` is an empty file: no cookie, so the page is the logged-out
version.) At 320 px logged in, the nav moves below "Snipbox" and its
items stack: `exercises/23/homework/solutions/header-320-fixed.png`.
Everything is on screen, and Log out can be reached. At 768 and 1280 px
the header is one row, as before. Logged out, the header fits on one row
at all three widths.

**Common mistakes.** Hiding the user name at small widths. It fixes the
screenshot and removes the only sign of which account is logged in.

## Problem 3 — Errors that are announced

**How to think about it.** One shared block, three forms. The block
gets an `id` and `role="alert"`; each form points at it, but only when
there are problems, because `aria-describedby` must name an element that
exists.

**Worked solution.** In `base.html`:

```html
{{define "problems"}}{{with .Problems}}<div class="problems" id="problems" role="alert">
<p>Please correct the following:</p>
<ul>{{range .}}<li>{{.}}</li>{{end}}</ul>
</div>{{end}}{{end}}
```

and on each of the three forms:

```html
<form method="post"{{if .Problems}} aria-describedby="problems"{{end}} action="/register">
```

The register page after a failed attempt:

```bash
curl -s -d "name=ab&password=short" localhost:4000/register | sed -n '/<main>/,/<\/main>/p'
```

Output:

```html
<main>

<h1>Register</h1>
<div class="problems" id="problems" role="alert">
<p>Please correct the following:</p>
<ul><li>Name must be 3 to 32 characters: a-z, 0-9, _ or -.</li><li>Password must be 10 to 72 bytes long.</li></ul>
</div>
<form method="post" aria-describedby="problems" action="/register">
  <label for="name">Name</label>
  <input id="name" name="name" autocomplete="username" required value="ab">
  <label for="password">Password (10 to 72 bytes; a letter such as é counts as 2)</label>
  <input id="password" name="password" type="password" autocomplete="new-password" required>
  <button type="submit">Register</button>
</form>

</main>
```

`go test ./...` still passes with the new templates: the tests look for
text and status codes, not for the old markup.

## Challenge — Delete without a second chance

**How to think about it.** The confirmation must happen before the
`POST` that deletes. Where does the question live: in the browser, or on
a page the server sends?

**Worked solution.**

- **With JavaScript**: an `onsubmit="return confirm('Delete?')"` on the
  form. It breaks two rules of this chapter: no JavaScript unless asked,
  and inline handlers that a strict Content Security Policy blocks
  (Part 6 adds one). It also does nothing in a browser with JavaScript
  off.
- **Without JavaScript**: the Delete button on the snippet page becomes a
  link to `GET /snippets/{id}/delete`, which shows a page "Delete
  *title*?" with a `POST` form and a Cancel link back. The handler for
  the `GET` uses the same `visibleSnippet` check and also checks
  ownership; it changes nothing. The `POST` stays as it is. This needs
  one route, one handler, one template and two tests (another user gets
  404 on the confirm page; the confirm page does not delete).

The second fits the rules. A third option is to keep deleting at once
and offer undo, by marking rows as deleted for a while instead of
removing them. That changes the schema and every query, which is a
feature of its own, not an interface fix.
