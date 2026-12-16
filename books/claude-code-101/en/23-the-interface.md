# 23. The interface

Snipbox is a server-rendered web app: Go templates produce HTML, one
local stylesheet styles it, and there is no JavaScript. That keeps the
interface small enough to review line by line, which is the point of
this chapter. Claude writes templates and CSS quickly. Whether the
result works for a person on a phone, with a keyboard or with a screen
reader is something you check.

The chapter uses the templates of Snipbox v2 in
`projects/04-snipbox-v2/finished/templates/` and finds problems in them
with three tools: reading the markup, looking at the pages at several
widths, and giving Claude a screenshot.

## How the templates fit together

`base.html` defines the page frame: `<head>`, the header with the
navigation, and `<main>`. Each page template (`home.html`, `new.html`,
`view.html`, `login.html`, `register.html`, `notfound.html`) defines two
blocks, `title` and `main`, that the frame calls:

```html
{{define "title"}}New snippet{{end}}
{{define "main"}}
<h1>New snippet</h1>
{{template "problems" .}}
<form method="post" action="/snippets">
  ...
</form>
{{end}}
```

`parsePages` in `app.go` parses `base.html` together with each page, and
`render` executes the `base` template with a map of data. The templates
are embedded into the binary with `//go:embed`, and so is
`static/style.css`. The finished app is one file with no external
requests.

`html/template` escapes every value for the place it appears in: HTML
text, an attribute, a URL. A snippet body with `<script>` in it shows up
as text. `TestBodyIsEscaped` checks this. Two things undo the
protection: converting a string to `template.HTML`, and building HTML
with string functions in Go. When Claude suggests either "so the line
breaks show" or "to highlight the search term", the answer is no. Part 6
shows what happens when someone says yes
([Chapter 26](26-security-review.html)).

## Rules for interface prompts

Put the rules that apply to every page into `CLAUDE.md`, so each prompt
does not have to repeat them:

```text
## Interface
- Server-rendered html/template pages only. No JavaScript unless asked.
- One local stylesheet, static/style.css. No CDN, no external fonts,
  no icon libraries, no CSS framework.
- Every input has a <label for>. Every form shows its errors above the
  form and keeps what the user typed, except passwords.
- Actions that change data are POST forms with a <button>, never links.
- Never use template.HTML or build HTML in Go.
```

The rule about POST is why "Log out" in Snipbox is a small form with a
button rather than a link. A link is a GET, and browsers, link previews
and prefetchers fetch GET URLs without asking anybody.

A prompt for a page change then describes the page, not the technology:

```text
On the snippet page, show the owner's name and the date on one line
under the title, then a link "raw" to the plain-text version. Only the
owner sees a Delete button below the body.
Check the page at 320 px width.
```

## Forms

Forms are where most interface problems live. Look at the register page
of v2 after a failed attempt:

```bash
curl -s -d "name=ab&password=short" localhost:4000/register | sed -n '/<main>/,/<\/main>/p'
```

Output:

```html
<main>

<h1>Register</h1>
<ul class="problems"><li>Name must be 3 to 32 characters: a-z, 0-9, _ or -.</li><li>Password must be 10 to 72 bytes long.</li></ul>
<form method="post" action="/register">
  <label for="name">Name</label>
  <input id="name" name="name" autocomplete="username" required value="ab">
  <label for="password">Password (10 to 72 characters)</label>
  <input id="password" name="password" type="password" autocomplete="new-password" required>
  <button type="submit">Register</button>
</form>

</main>
```

Good: each input has a label tied to it with `for` and `id`, the name
that was typed is kept, the password is not, `autocomplete` tells
password managers what each field is, and the status code is 422.

Not so good:

- The label says "10 to 72 characters", the error says "bytes", and the
  server counts bytes. A password of ten `é` characters is twenty bytes,
  so the two agree for that one; a password of five `é` is ten bytes and
  is accepted (the server answers 303 and creates the account), although
  the label says it is too short. Labels must say
  what the server checks.
- The error list is not connected to the form. A screen reader user who
  submits the form lands on the same page and hears nothing about the
  errors unless they go looking. `role="alert"` on the error block makes
  screen readers announce it, and `aria-describedby` on the form ties
  the two together.

## Markup that says what it is

Screen readers and keyboard users move through a page by its structure:
headings, landmarks (`header`, `nav`, `main`), lists, buttons. Snipbox
v2 gets most of this right because the templates use the plain HTML
elements. Two details are missing:

- The page has two `<nav>` elements: the account links in the header
  and the "Newer / Older" links on the home page. A screen reader lists
  both as "navigation" with no way to tell them apart. Each needs an
  `aria-label`.
- Times are shown as `16 Dec 2026 05:06`. They are UTC, and the page
  does not say so. A `<time datetime="...">` element with "UTC" in the
  text fixes both the machine-readable and the human part.

Ask Claude for an audit before asking for fixes:

```text
Do not change any files. Review the templates in templates/ and
static/style.css for accessibility and usability problems: labels,
error messages, landmarks, headings, keyboard use, color contrast,
text that does not match what the server checks, and anything that
breaks at 320 px. For each problem give the file and line, who is
affected, and the smallest fix.
```

Then pick what to fix, as with any review ([Chapter 20](20-reviewing-code.html)).

## Several widths

Pages break at widths nobody tried. Open the browser's developer tools,
switch to the responsive or device view, and try 320, 768 and 1280
pixels wide. Do it logged out and logged in: the header has different
content in each.

The same check can be scripted with headless Chrome or Chromium.
`exercises/23/screenshots.sh` fetches one page with a cookie file from
[Chapter 22](22-adding-accounts.html), and saves screenshots at three
widths:

```bash
CHROME=google-chrome ./screenshots.sh http://localhost:4000 budi.jar /snippets/1 shots
```

Output:

    wrote shots/page-320.png
    wrote shots/page-768.png
    wrote shots/page-1280.png

`CHROME` names the browser binary on your system: `google-chrome`,
`chromium`, or the full path to Chrome on macOS and Windows.

At 1280 and 768 pixels the v2 pages are fine. At 320 pixels, logged in
as a user with a long name, the header does not fit:
`exercises/23/header-320.png` shows it. "Snipbox" and "New snippet" are
visible, the user name runs off the right edge, and the "Log out" button
is not on the screen at all. The page scrolls sideways, and a user on a
small phone has no visible way to log out.

Nobody wrote a bug here. The header is a flex row, and a flex row does
not wrap unless told to. With a short name, or logged out, it fits; the
problem appears only with one combination of width, state and data.

## Giving Claude a screenshot

Claude reads images. Paste a screenshot into the prompt (Ctrl+V; Cmd+V
in iTerm2; Alt+V on Windows and WSL), drag the file in, or give its path:

```text
@exercises/23/header-320.png This is the snippet page at 320 px wide,
logged in as a user with a 21-character name. The Log out button is
off screen. Fix static/style.css so the header fits at 320 px without
horizontal scrolling. Do not change the templates. Then tell me how to
check the result at 320, 768 and 1280 px.
```

A screenshot answers questions that are slow to describe in words: what
overflows, what overlaps, what is too small. It does not show what the
screen reader hears or what happens on focus; for those, the markup is
the source.

After the fix, take the screenshots again. Then check that nothing else
changed: run the tests, and look at one page at each width.

::: try-this
Register a user whose name is 32 characters long, the maximum. Take the
screenshots of the home page and of a snippet page. At which widths does
the header break? Then try a long snippet title with no spaces, such as
a URL.
:::

## The stylesheet stays small

`static/style.css` in v2 is 25 lines. Claude tends to grow stylesheets:
each fix adds a rule, few remove one. Every few changes, ask for a
cleanup in its own commit:

```text
Do not change the templates. In static/style.css, remove rules that no
template uses, merge duplicates, and keep everything else as it is.
List what you removed and why.
```

Then take the screenshots again. A rule that looked unused may belong to
a page state you did not try, like an error message or the pager.

## Homework

Files for the homework are in `exercises/23/`.

::: homework
### Problem 1 — Audit the templates

Read the templates of Snipbox v2 and list at least five interface
problems: accessibility, wrong or misleading text, missing information,
or behavior a user would not expect. For each, give the file, who is
affected, and the fix.

### Problem 2 — Fix the header

Using `exercises/23/header-320.png`, write the prompt that fixes the
header, then make the change (with Claude or by hand) in a copy of v2.
Take screenshots at 320, 768 and 1280 pixels, logged in with a long
name, and logged out.

### Problem 3 — Errors that are announced

Change the shared `problems` block in `base.html` so that screen readers
announce it, and connect it to the form on the register, login and new
snippet pages. Show the HTML of the register page after a failed attempt.

### Challenge — Delete without a second chance

The Delete button removes a snippet at once. Describe two ways to ask
for confirmation first: one that needs JavaScript and one that does not.
Which one fits the rules in this chapter, and what would each need
in the handlers and templates?
:::

Stuck or finished? Open the
[homework solutions page](23-the-interface-solutions.html).
