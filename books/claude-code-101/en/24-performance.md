# 24. Performance

"Make it faster" is one of the worst prompts you can give an agent. It
has no target and no way to check the result, so Claude will change
something that looks slow: add an index, add a cache, rewrite a loop.
Some of those changes help, some do nothing, and some make things worse.
Without a measurement, nobody can tell which.

This chapter measures Snipbox v2 before changing it. The measurement
finds a real problem: one of the indexes added in
[Chapter 22](22-adding-accounts.html) makes the home page about a hundred
times slower on realistic data. The tools are SQLite's
`EXPLAIN QUERY PLAN`, Go benchmarks on a seeded database, and Claude to
explain what the numbers mean.

## Measure first

The order is always the same:

1. Decide what to measure: one query, one handler, one page.
2. Make data that looks like production, in size and in shape.
3. Measure the current code.
4. Change one thing.
5. Measure again, the same way.

Claude helps at every step, but the prompt asks for the measurement,
not the fix:

```text
Do not change store.go yet. I want to know how ListSnippets performs
with 1000 users and 200000 snippets. Write a benchmark in a new file
store_bench_test.go that seeds a database file in a temp directory
and measures ListSnippets for a visitor on page 1 and page 10, for a
logged-in user on page 1, and for a search. Use SQL to seed, not a Go
loop of inserts.
```

The result is `exercises/24/store_bench_test.go`. It is extended in the
next sections; the file in `exercises/24/` is the final form.

## Data with a shape

Size is not the only property of data that matters. How many snippets
are public changes which rows each query must read. The benchmark seeds
two databases with the same 200000 snippets and 1000 users:

- `public1in10`: one snippet in ten is public.
- `public1in5000`: one in five thousand is public: forty in total.

Neither is "right". A new Snipbox install has few snippets; a team that
uses it for private notes has the second shape. The point is that a
query plan can be good for one shape and bad for the other.

For the command line, `exercises/24/seed.sql.txt` builds the first
shape in a new file:

```bash
sqlite3 perf.db < seed.sql.txt
```

Use a separate file. Never seed or benchmark against a database that
holds real data, and say so in the prompt when Claude runs these
commands.

## Reading a plan

`EXPLAIN QUERY PLAN` in front of a `SELECT` shows how SQLite intends to
run it, without running it. `exercises/24/queries.sql.txt` runs the home
page query and a few others with plans and timings:

```bash
sqlite3 perf.db < queries.sql.txt
```

Output (first query, on the seeded database without the v2 indexes):

    --- page 1, visitor
    QUERY PLAN
    |--SCAN s
    `--SEARCH u USING INTEGER PRIMARY KEY (rowid=?)
    Run Time: real 0.001 user 0.000000 sys 0.000118
    21
    Run Time: real 0.000 user 0.000000 sys 0.000046

The words to know:

- `SCAN s`: read the table `s` (snippets) row by row. Here it reads in
  `id` order, newest first, and stops as soon as it has 21 matching rows.
- `SEARCH u USING INTEGER PRIMARY KEY`: find one user by id, for each
  snippet. Cheap.
- `SEARCH ... USING INDEX name (column=?)`: jump into an index instead of
  reading the whole table.
- `COVERING INDEX`: the index alone has every column the query needs.
- `USE TEMP B-TREE FOR ORDER BY`: collect all matching rows, then sort
  them. Expensive when there are many matching rows.

With the two v2 indexes added, the query that lists one user's own
snippets changes from `SCAN snippets` to:

    `--SEARCH snippets USING COVERING INDEX snippets_owner (owner_id=?)

That is the plan you would expect. The home page query keeps `SCAN s`.
So far the indexes look harmless.

## The app's SQLite is not your sqlite3

Snipbox uses `modernc.org/sqlite`, a Go translation of SQLite that is
compiled into the binary. The `sqlite3` command on your machine is a
different build, often an older version. The query planner changes
between versions. Ask the app's own driver for the plan:

```bash
cp store_bench_test.go ../../projects/04-snipbox-v2/finished/   # or your own v2
cd ../../projects/04-snipbox-v2/finished
go test -run '^$' -bench ListPlan -benchtime 1x
```

Output (the log lines):

    store_bench_test.go:97: SQLite 3.54.1
    store_bench_test.go:113: MULTI-INDEX OR
    store_bench_test.go:113: INDEX 1
    store_bench_test.go:113: SEARCH s USING INDEX snippets_public (public=?)
    store_bench_test.go:113: INDEX 2
    store_bench_test.go:113: SEARCH s USING INDEX snippets_owner (owner_id=?)
    store_bench_test.go:113: SEARCH u USING INTEGER PRIMARY KEY (rowid=?)
    store_bench_test.go:113: USE TEMP B-TREE FOR ORDER BY

The `sqlite3` used for this book is version 3.46.1 and chose `SCAN s`.
The driver is 3.54.1 and, for the same query on the same data, chooses
a different plan: it reads every public snippet through one index and
every snippet of the viewer through the other, merges them, and then
sorts the whole result to find the newest 21. With one snippet in ten
public, that is 20000 rows read and sorted to show 21.

`BenchmarkListPlan` is a benchmark only so that a normal `go test` run
skips it; seeding 200000 rows takes most of a second.

## The numbers

```bash
go test -run '^$' -bench ListSnippets -benchtime 200x
```

Output:

    BenchmarkListSnippets/public1in10/indexes/visitor/page1-8         	     200	  36060972 ns/op
    BenchmarkListSnippets/public1in10/indexes/visitor/page10-8        	     200	  54254560 ns/op
    BenchmarkListSnippets/public1in10/indexes/user7/page1-8           	     200	  50180186 ns/op
    BenchmarkListSnippets/public1in10/indexes/visitor/search-8        	     200	  31762668 ns/op
    BenchmarkListSnippets/public1in10/noindexes/visitor/page1-8       	     200	    246848 ns/op
    BenchmarkListSnippets/public1in10/noindexes/visitor/page10-8      	     200	    485298 ns/op
    BenchmarkListSnippets/public1in10/noindexes/user7/page1-8         	     200	    307173 ns/op
    BenchmarkListSnippets/public1in10/noindexes/visitor/search-8      	     200	  37131281 ns/op
    BenchmarkListSnippets/public1in5000/indexes/visitor/page1-8       	     200	    259650 ns/op
    BenchmarkListSnippets/public1in5000/indexes/visitor/page10-8      	     200	    122519 ns/op
    BenchmarkListSnippets/public1in5000/indexes/user7/page1-8         	     200	    785981 ns/op
    BenchmarkListSnippets/public1in5000/indexes/visitor/search-8      	     200	    274014 ns/op
    BenchmarkListSnippets/public1in5000/noindexes/visitor/page1-8     	     200	  12090498 ns/op
    BenchmarkListSnippets/public1in5000/noindexes/visitor/page10-8    	     200	  20675649 ns/op
    BenchmarkListSnippets/public1in5000/noindexes/user7/page1-8       	     200	   1272693 ns/op
    BenchmarkListSnippets/public1in5000/noindexes/visitor/search-8    	     200	  19989832 ns/op

`ns/op` is nanoseconds per call: 36060972 ns is 36 ms. The `noindexes`
rows drop both indexes after seeding, which is what Snipbox v1's schema
amounted to. Rounded:

| Data | Case | With v2 indexes | Without |
|---|---|---|---|
| 1 in 10 public | visitor, page 1 | 36 ms | 0.25 ms |
| 1 in 10 public | user 7, page 1 | 50 ms | 0.31 ms |
| 1 in 5000 public | visitor, page 1 | 0.26 ms | 12 ms |
| 1 in 5000 public | user 7, page 1 | 0.79 ms | 1.3 ms |

The indexes are a large win when public snippets are rare and a loss of
more than a hundred times when they are common. The search rows are
slow in both cases; that is a separate problem, covered below.

Your numbers will differ: they depend on the machine and on what else
it is doing. Compare rows from the same run, never numbers from two
machines. `-benchtime 200x` runs each case 200 times; run the whole
benchmark twice and check that the pattern holds.

## Asking Claude to explain

A plan and a table of numbers are good material for a prompt:

```text
Here is the plan SQLite 3.54.1 chooses for the home page query in
ListSnippets, and benchmark results with and without the two indexes
(pasted below). Explain why the indexes make page 1 slower when one
snippet in ten is public and faster when one in 5000 is. Then propose
a query that is fast for both shapes, and say how to check it.
Do not change any files.
```

The explanation should match what the previous section said: the
`OR` lets the planner combine two index searches, but the result comes
out unsorted, so it must collect every match and sort before it can
apply `LIMIT`. The `SCAN` without indexes reads in `id` order and stops
early, which is fast exactly when matches are common.

Check an explanation against the plan; do not take it on trust. If
Claude says "the index is not used", the plan above shows that it is.

## A query for both shapes

The fix keeps both indexes and changes the query. Each index is read
newest first, and each read stops after `offset + limit` rows; only
those rows are merged and sorted:

```sql
SELECT s.id, s.owner_id, u.name, s.title, s.body, s.public, s.created
FROM (
	SELECT id FROM (SELECT id FROM snippets WHERE public = 1 ORDER BY id DESC LIMIT ?)
	UNION
	SELECT id FROM (SELECT id FROM snippets WHERE owner_id = ? ORDER BY id DESC LIMIT ?)
) AS ids
JOIN snippets s ON s.id = ids.id
JOIN users u ON u.id = s.owner_id
ORDER BY s.id DESC LIMIT ? OFFSET ?
```

`UNION` (not `UNION ALL`) removes duplicates: a public snippet of the
viewer appears in both halves. The query without a search uses this
form; the search keeps the old one. The whole function is in
`exercises/24/list_snippets_union.go`. Its plan in the driver includes:

    SEARCH snippets USING COVERING INDEX snippets_public (public=?)
    SEARCH snippets USING COVERING INDEX snippets_owner (owner_id=?)

The temporary B-trees that remain sort at most `offset + limit` rows from
each side. With `list_snippets_union.go` in place of the v2
`ListSnippets`, the existing tests pass, and the indexed cases measure:

    BenchmarkListSnippets/public1in10/indexes/visitor/page1-8         	     200	    180630 ns/op
    BenchmarkListSnippets/public1in10/indexes/visitor/page10-8        	     200	    693600 ns/op
    BenchmarkListSnippets/public1in10/indexes/user7/page1-8           	     200	    236871 ns/op
    BenchmarkListSnippets/public1in5000/indexes/visitor/page1-8       	     200	    204537 ns/op
    BenchmarkListSnippets/public1in5000/indexes/visitor/page10-8      	     200	    157172 ns/op
    BenchmarkListSnippets/public1in5000/indexes/user7/page1-8         	     200	    191699 ns/op

All between 0.16 and 0.7 ms, for both shapes. That is the target a
prompt can state, and a benchmark can check: "page 1 under 1 ms for both
shapes".

This change is not part of Snipbox v2 or of the later versions in this
book: their `ListSnippets` keeps the `OR` query. The homework and the
project ask you to decide whether to apply it.

::: try-this
Add a case to the `cases` list in the benchmark: a logged-in user on
page 10. Run the benchmark again and compare it with `user7/page1` in
each of the four groups. Where is the `OFFSET` part of the cost
visible?
:::

## Pagination: OFFSET and keyset

v2 shows pages with `LIMIT 21 OFFSET (page-1)*20`. To answer page 900,
SQLite still produces and skips 17980 rows. In the `sqlite3` shell, on
the seeded file:

```sql
.timer on
SELECT min(id) FROM (SELECT s.id FROM snippets s JOIN users u ON u.id = s.owner_id
  WHERE (s.public = 1 OR s.owner_id = 0) ORDER BY s.id DESC LIMIT 21 OFFSET 17980);
SELECT min(id) FROM (SELECT s.id FROM snippets s JOIN users u ON u.id = s.owner_id
  WHERE (s.public = 1 OR s.owner_id = 0) AND s.id < 20210 ORDER BY s.id DESC LIMIT 21);
```

Output:

    20000
    Run Time: real 0.011 user 0.008717 sys 0.001970
    20000
    Run Time: real 0.000 user 0.000054 sys 0.000018

The second form is keyset pagination: instead of a page number, the
"Older" link carries the id of the last snippet shown, and the next page
starts below it. Its cost does not grow with the page number. Its
drawback: no "jump to page 37". For a list that people read from the
top, 11 ms on page 900 is not a problem worth a new URL format. Note it
and move on.

## Search

With one snippet in ten public, a search takes 20 to 37 ms at 200000
rows, with either query. `LIKE '%term%'` has a wildcard at the start, so no ordinary index
can help: every row's title and body is read. Options, in order of
effort:

- Accept it. At this size it is fast enough.
- Full-text search with SQLite FTS5, which the `modernc.org/sqlite`
  driver includes. It matches whole words, not substrings, so it changes
  what a search finds. That makes it a spec change, not an optimization.

## What not to optimize

Measure the whole request before you speed up a part of it. bcrypt in
login and register takes tens of milliseconds on purpose
([Chapter 22](22-adding-accounts.html)); a 0.2 ms query next to it does
not matter, and a prompt that asks Claude to "make login faster" may get
a lower bcrypt cost, which is a security regression. Put a line in
`CLAUDE.md`: "Do not change the bcrypt cost."

## Homework

Files for the homework are in `exercises/24/`.

::: homework
### Problem 1 — Read the plan

Explain each line of the `BenchmarkListPlan` output in your own words.
Which line is the expensive one when one snippet in ten is public, and
why is it cheap when one in 5000 is?

### Problem 2 — Run it yourself

Copy `exercises/24/store_bench_test.go` into a copy of Snipbox v2 and run
the `ListSnippets` benchmark twice. Do your numbers show the same
pattern as the table in this chapter? Then explain why
`public1in5000/noindexes/visitor/page1` is slow.

### Problem 3 — Keyset by hand

Using `seed.sql.txt` and the `sqlite3` shell, write the keyset query for
the page after the one that ended at id 1000, for a visitor. Measure it
next to the `OFFSET` query that returns the same rows. Then write the
prompt that would add keyset pagination to Snipbox, including what the
"Older" link looks like.

### Challenge — FTS5

Write a plan-mode prompt for full-text search with FTS5. List what
changes besides the query: the schema, keeping the index in step with
the table, and what users will notice in the results. Try the SQL on a
copy of the seeded database.
:::

Stuck or finished? Open the
[homework solutions page](24-performance-solutions.html).
