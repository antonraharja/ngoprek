# 24. Performance — Homework solutions

Files are in `exercises/24/` and `exercises/24/homework/solutions/`.

## Problem 1 — Read the plan

**How to think about it.** Read the plan top to bottom as steps, and for
each step ask how many rows it touches with each shape of data.

**Worked solution.**

    MULTI-INDEX OR
    INDEX 1
    SEARCH s USING INDEX snippets_public (public=?)
    INDEX 2
    SEARCH s USING INDEX snippets_owner (owner_id=?)
    SEARCH u USING INTEGER PRIMARY KEY (rowid=?)
    USE TEMP B-TREE FOR ORDER BY

- `MULTI-INDEX OR`: the `WHERE` has an `OR`; SQLite answers each side
  with its own index and combines the row ids.
- `INDEX 1` / `SEARCH ... snippets_public (public=?)`: all snippets with
  `public = 1`.
- `INDEX 2` / `SEARCH ... snippets_owner (owner_id=?)`: all snippets of
  the viewer. For a visitor the id is 0, so this finds nothing.
- `SEARCH u USING INTEGER PRIMARY KEY`: for each row, the owner's name.
- `USE TEMP B-TREE FOR ORDER BY`: the combined rows are not in `id`
  order, so all of them go into a temporary sorted structure before
  `LIMIT 21` can take the newest.

The expensive line is the last one, together with the first index
search that feeds it. With one in ten public, the first search returns
20000 rows, and all 20000 are looked up, joined and sorted. With one in
5000 public, it returns 40 rows, and sorting 40 rows costs nothing.

## Problem 2 — Run it yourself

**How to think about it.** Absolute numbers depend on the machine and
its load. Compare within one run, and look at ratios.

**Worked solution.** Two runs on the book's machine gave, for
`public1in10/indexes/visitor/page1`, 29 ms and 36 ms; for the same case
without indexes, 0.08 ms and 0.25 ms. The ratio changed, the pattern did
not: with indexes, the common shape is slower by two orders of
magnitude.

`public1in5000/noindexes/visitor/page1` is slow (7 to 12 ms in the two
runs) for the opposite reason. Without indexes the plan is `SCAN s` in
`id` order, stopping after 21 matches. Public snippets are ids that are
multiples of 5000, so the 21st match from the top is id 100000: the scan
reads about 100000 rows to fill one page.

## Problem 3 — Keyset by hand

**How to think about it.** The page that ended at id 1000 showed id
1000 last. The next page starts below it: `id < 1000`. The equivalent
`OFFSET` is the number of visible rows with `id >= 1000`.

**Worked solution.** In the `sqlite3` shell on a seeded file:

```sql
.timer on
SELECT count(*) FROM snippets WHERE public = 1 AND id >= 1000;
SELECT min(id), max(id), count(*) FROM (SELECT s.id FROM snippets s JOIN users u ON u.id = s.owner_id
  WHERE (s.public = 1 OR s.owner_id = 0) ORDER BY s.id DESC LIMIT 21 OFFSET 19901);
SELECT min(id), max(id), count(*) FROM (SELECT s.id FROM snippets s JOIN users u ON u.id = s.owner_id
  WHERE (s.public = 1 OR s.owner_id = 0) AND s.id < 1000 ORDER BY s.id DESC LIMIT 21);
```

Output:

    19901
    Run Time: real 0.009 user 0.008121 sys 0.000934
    790|990|21
    Run Time: real 0.010 user 0.009394 sys 0.000887
    790|990|21
    Run Time: real 0.000 user 0.000054 sys 0.000009

Same rows, 10 ms against less than 0.1 ms. A prompt for Snipbox:

```text
Plan only, no code yet. Replace the page parameter on the home page
with keyset pagination: the "Older" link becomes /?q=...&before=<id of
the last snippet shown>, and ListSnippets takes a before id instead of
an offset (0 means from the newest). "Newer" goes back to the first
page; we drop the page number. Invalid or negative before values show
the first page. List the changes per file and the tests: first page,
second page, last page, before pointing at a deleted snippet, and a
search across pages.
```

The plan should keep the `q` parameter on the "Older" link, so that
paging through search results works. That detail is easy to lose.

## Challenge — FTS5

**How to think about it.** FTS5 is a second table that must always
agree with `snippets`. Everything that writes to `snippets` must also
update it, and the meaning of "search" changes.

**Worked solution.** A prompt:

```text
/plan Add full-text search with SQLite FTS5 to Snipbox. Do not write
code yet. Cover: the schema change (an external-content FTS5 table on
title and body), how existing rows get indexed, how the index stays in
step on insert and delete, the new search query including the
visibility rule, how user input is quoted for MATCH so that a search
for "c++" or "a OR b" does not become FTS syntax, what users will see
differently compared with LIKE, and the tests.
```

What changes besides the query:

- **Schema**: `CREATE VIRTUAL TABLE snippets_fts USING fts5(title, body,
  content='snippets', content_rowid='id')`, then a `'rebuild'` to index
  the existing rows.
- **Keeping it in step**: triggers after insert and after delete.
  Snipbox has no edit, so no update trigger is needed yet; the plan must
  say that it will be needed if edit is ever added.
- **Input**: `MATCH` has its own query language. User input must be
  quoted as a phrase, or a search for `a OR b` becomes an `OR` query and
  a stray `"` becomes a syntax error.
- **Results**: FTS5 matches whole tokens. `exercises/24/homework/solutions/fts5-sketch.sql.txt`
  shows the difference on the seeded data:

```bash
sqlite3 fts.db < fts5-sketch.sql.txt
```

Output:

    1
    Run Time: real 0.000 user 0.000120 sys 0.000000
    2
    Run Time: real 0.009 user 0.007835 sys 0.001000

FTS5 finds one snippet for `99990`, `LIKE` finds two, because "Snippet
199990" contains `99990` as a substring but not as a word. Some users
rely on substring search (part of a hostname, part of an error code).
That is why this is a decision for the spec, with the user-visible
difference written down, before it is an optimization.
