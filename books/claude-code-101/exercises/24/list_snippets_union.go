// list_snippets_union.go: a ListSnippets for Snipbox v2 that uses the
// snippets_public and snippets_owner indexes. Replace the ListSnippets
// function in store.go of v2 with the function below; the rest of
// store.go stays as it is. See Chapter 24.
package main

import "fmt"

// ListSnippets returns the snippets viewerID may see (public ones and the
// viewer's own), newest first. A non-empty query matches title or body.
// viewerID 0 means nobody is logged in.
//
// Without a query, the public snippets and the viewer's own snippets are
// read through their own index, each newest first and each stopped after
// offset+limit rows. Only those rows are merged and sorted.
func (s *Store) ListSnippets(viewerID int64, query string, limit, offset int) ([]Snippet, error) {
	const columns = `s.id, s.owner_id, u.name, s.title, s.body, s.public, s.created`
	var sqlText string
	var args []any
	if query == "" {
		sqlText = `
		SELECT ` + columns + `
		FROM (
			SELECT id FROM (SELECT id FROM snippets WHERE public = 1 ORDER BY id DESC LIMIT ?)
			UNION
			SELECT id FROM (SELECT id FROM snippets WHERE owner_id = ? ORDER BY id DESC LIMIT ?)
		) AS ids
		JOIN snippets s ON s.id = ids.id
		JOIN users u ON u.id = s.owner_id
		ORDER BY s.id DESC LIMIT ? OFFSET ?`
		n := offset + limit
		args = []any{n, viewerID, n, limit, offset}
	} else {
		sqlText = `
		SELECT ` + columns + `
		FROM snippets s JOIN users u ON u.id = s.owner_id
		WHERE (s.public = 1 OR s.owner_id = ?)
		  AND (s.title LIKE ? ESCAPE '\' OR s.body LIKE ? ESCAPE '\')
		ORDER BY s.id DESC LIMIT ? OFFSET ?`
		pattern := "%" + escapeLike(query) + "%"
		args = []any{viewerID, pattern, pattern, limit, offset}
	}

	rows, err := s.db.Query(sqlText, args...)
	if err != nil {
		return nil, fmt.Errorf("list snippets: %w", err)
	}
	defer rows.Close()
	var out []Snippet
	for rows.Next() {
		sn, err := scanSnippet(rows)
		if err != nil {
			return nil, err
		}
		out = append(out, sn)
	}
	return out, rows.Err()
}
