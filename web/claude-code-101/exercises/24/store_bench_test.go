// store_bench_test.go: benchmarks for ListSnippets on a seeded database.
// Copy this file into the Snipbox v2 directory and run:
//
//	go test -run '^$' -bench ListSnippets -benchtime 200x
//
// BenchmarkListPlan prints the plan SQLite chooses for the home page
// query, using the same SQLite as the app:
//
//	go test -run '^$' -bench ListPlan -benchtime 1x
package main

import (
	"path/filepath"
	"testing"
)

// seed fills a new database file with users and snippets. Every
// publicEvery-th snippet is public; owners rotate through the users.
// With indexes false, the two snippet indexes are dropped.
func seed(b testing.TB, users, snippets, publicEvery int, indexes bool) *Store {
	b.Helper()
	s, err := OpenStore(filepath.Join(b.TempDir(), "bench.db"))
	if err != nil {
		b.Fatal(err)
	}
	b.Cleanup(func() { s.Close() })
	_, err = s.db.Exec(`
		WITH RECURSIVE n(i) AS (SELECT 1 UNION ALL SELECT i + 1 FROM n WHERE i < ?)
		INSERT INTO users (name, password_hash, created)
		SELECT 'user' || i, x'00', '2026-12-01 00:00:00' FROM n`, users)
	if err != nil {
		b.Fatal(err)
	}
	_, err = s.db.Exec(`
		WITH RECURSIVE n(i) AS (SELECT 1 UNION ALL SELECT i + 1 FROM n WHERE i < ?)
		INSERT INTO snippets (owner_id, title, body, public, created)
		SELECT 1 + (i % ?), 'Snippet ' || i, 'body of snippet ' || i,
		       (i % ? = 0), '2026-12-01 00:00:00' FROM n`, snippets, users, publicEvery)
	if err != nil {
		b.Fatal(err)
	}
	if !indexes {
		if _, err := s.db.Exec(`DROP INDEX snippets_owner; DROP INDEX snippets_public`); err != nil {
			b.Fatal(err)
		}
	}
	if _, err := s.db.Exec(`ANALYZE`); err != nil {
		b.Fatal(err)
	}
	return s
}

func BenchmarkListSnippets(b *testing.B) {
	for _, db := range []struct {
		name        string
		publicEvery int
		indexes     bool
	}{
		{"public1in10/indexes", 10, true},
		{"public1in10/noindexes", 10, false},
		{"public1in5000/indexes", 5000, true},
		{"public1in5000/noindexes", 5000, false},
	} {
		s := seed(b, 1000, 200000, db.publicEvery, db.indexes)
		cases := []struct {
			name   string
			viewer int64
			query  string
			offset int
		}{
			{"visitor/page1", 0, "", 0},
			{"visitor/page10", 0, "", 9 * pageSize},
			{"user7/page1", 7, "", 0},
			{"visitor/search", 0, "99999", 0},
		}
		for _, c := range cases {
			b.Run(db.name+"/"+c.name, func(b *testing.B) {
				for b.Loop() {
					if _, err := s.ListSnippets(c.viewer, c.query, pageSize+1, c.offset); err != nil {
						b.Fatal(err)
					}
				}
			})
		}
	}
}

// BenchmarkListPlan logs the query plan of the v2 home page query. The
// SQL is copied from ListSnippets in store.go; keep the two the same.
// It is a benchmark only so that go test without -bench skips it.
func BenchmarkListPlan(b *testing.B) {
	s := seed(b, 1000, 200000, 10, true)
	var version string
	if err := s.db.QueryRow(`SELECT sqlite_version()`).Scan(&version); err != nil {
		b.Fatal(err)
	}
	b.Log("SQLite", version)
	rows, err := s.db.Query(`EXPLAIN QUERY PLAN
		SELECT s.id, s.owner_id, u.name, s.title, s.body, s.public, s.created
		FROM snippets s JOIN users u ON u.id = s.owner_id
		WHERE (s.public = 1 OR s.owner_id = ?)
		ORDER BY s.id DESC LIMIT ? OFFSET ?`, 0, pageSize+1, 0)
	if err != nil {
		b.Fatal(err)
	}
	defer rows.Close()
	for rows.Next() {
		var id, parent, unused int
		var detail string
		if err := rows.Scan(&id, &parent, &unused, &detail); err != nil {
			b.Fatal(err)
		}
		b.Log(detail)
	}
	if err := rows.Err(); err != nil {
		b.Fatal(err)
	}
}
