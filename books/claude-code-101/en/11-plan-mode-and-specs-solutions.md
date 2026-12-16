# 11. Plan mode and specs — Homework solutions

The solution files are in `exercises/11/homework/solutions/`.

## Problem 1 — Review a plan

**How to think about it.** Check the plan against the four questions
from the chapter: does it do what was asked, did it notice something,
does it touch more than expected, and does it verify?

**Worked solution.** Three problems
(`exercises/11/homework/solutions/01-plan-problems.txt`):

1. **The file name is the title as entered.** A title can contain a
   double quote, a newline or a slash. Put into the
   `Content-Disposition` header unchanged, it can break the header or
   inject another one. A fixed name such as `snippet-42.txt` avoids the
   question.
2. **Step 3 is a different task.** A refactor and a new dependency
   (`gorilla/mux`) are mixed into a small feature. The standard library
   router has had path parameters (`r.PathValue("id")`) since Go 1.22,
   and the Snipbox spec allows the standard library only.
3. **No tests and no verification.** "Done" is not a step. The plan
   should end with a handler test and `go test ./...`.

The answer to a plan like this is "keep planning" with the three
points, not an approval followed by corrections in the code.

**Common mistakes.**

- Approving because each step looks plausible on its own. Read for what
  is *added* (step 3) as well as for what is wrong.

## Problem 2 — Criteria

**How to think about it.** For each criterion, describe the exact
request and the exact result. If you cannot say which request, the
criterion is not testable yet.

**Worked solution.** See `exercises/11/homework/solutions/02-criteria.txt`.
For example:

- "Long snippets are handled" became: *a body of 20000 characters is
  accepted, 20001 answers 422 with the form shown again.* This forces a
  decision about the limit and about what "handled" means.
- "The app is safe against HTML in snippets" became: *the page source
  contains `&lt;script&gt;`.* One browser action (view source) checks it.

**Common mistakes.**

- Testing the boundary on one side only. Check the largest allowed value
  and the smallest rejected one.
- Writing criteria about the implementation ("uses html/template")
  instead of behaviour. The behaviour is what you check.

## Problem 3 — Out of scope

**Worked solution.** See `exercises/11/homework/solutions/03-later.txt`.
The common thread is that most of the features depend on accounts.
Writing *Later* makes the order of versions visible: accounts first
(v2), then everything that needs to know who the user is.

**Common mistakes.**

- A *Later* list without reasons. The reason tells a future reader (and
  Claude) whether the feature is postponed or rejected.

## Challenge — The gap finder

On `exercises/11/homework/04-short-spec.md`, a fresh session finds gaps
like these:

- How many links does *Home* show? In what order?
- Are tags free text or from a fixed list? Separated by commas or
  spaces? Case-sensitive?
- Is the URL validated? Which schemes are allowed (`http`, `https`,
  `javascript:`)?
- Is a duplicate URL allowed?
- How are tags stored: in one column, or in a separate table?
- Who is "one team": is there a login, or is it open to anyone who can
  reach the server?
- "Done" is not checkable.

Each of these would have become a guess during implementation.
`javascript:` URLs are a security problem: a link with that scheme runs
script when clicked. A spec that does not say which schemes are allowed
leaves that decision to the implementer.
