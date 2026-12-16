package main

import (
	"database/sql"
	"errors"
	"fmt"
	"strings"
	"time"

	_ "modernc.org/sqlite"
)

// ErrNotFound is returned when a row does not exist.
var ErrNotFound = errors.New("not found")

const timeFormat = "2006-01-02 15:04:05"

const schema = `
CREATE TABLE IF NOT EXISTS snippets (
	id      INTEGER PRIMARY KEY,
	title   TEXT NOT NULL,
	body    TEXT NOT NULL,
	created TEXT NOT NULL
);
`

// Snippet is one piece of saved text.
type Snippet struct {
	ID      int64
	Title   string
	Body    string
	Created time.Time
}

// Store wraps the SQLite database.
type Store struct {
	db *sql.DB
}

// OpenStore opens (or creates) the database file at path and applies the schema.
func OpenStore(path string) (*Store, error) {
	dsn := "file:" + path + "?_pragma=busy_timeout(5000)&_pragma=journal_mode(WAL)"
	db, err := sql.Open("sqlite", dsn)
	if err != nil {
		return nil, fmt.Errorf("open database: %w", err)
	}
	// One connection: SQLite allows one writer at a time, and an
	// in-memory database exists only inside its connection.
	db.SetMaxOpenConns(1)
	if _, err := db.Exec(schema); err != nil {
		db.Close()
		return nil, fmt.Errorf("apply schema: %w", err)
	}
	return &Store{db: db}, nil
}

// Close closes the database.
func (s *Store) Close() error { return s.db.Close() }

// Ping checks that the database answers.
func (s *Store) Ping() error { return s.db.Ping() }

// CreateSnippet stores a snippet and returns its id.
func (s *Store) CreateSnippet(title, body string) (int64, error) {
	res, err := s.db.Exec(`INSERT INTO snippets (title, body, created) VALUES (?, ?, ?)`,
		title, body, time.Now().UTC().Format(timeFormat))
	if err != nil {
		return 0, fmt.Errorf("insert snippet: %w", err)
	}
	return res.LastInsertId()
}

// Snippet returns one snippet.
func (s *Store) Snippet(id int64) (Snippet, error) {
	var sn Snippet
	var created string
	err := s.db.QueryRow(`SELECT id, title, body, created FROM snippets WHERE id = ?`, id).
		Scan(&sn.ID, &sn.Title, &sn.Body, &created)
	if errors.Is(err, sql.ErrNoRows) {
		return Snippet{}, ErrNotFound
	}
	if err != nil {
		return Snippet{}, err
	}
	t, err := time.Parse(timeFormat, created)
	if err != nil {
		return Snippet{}, fmt.Errorf("snippet %d: bad created time %q: %w", sn.ID, created, err)
	}
	sn.Created = t
	return sn, nil
}

// ListSnippets returns up to limit snippets, newest first. A non-empty
// query matches title or body.
func (s *Store) ListSnippets(query string, limit int) ([]Snippet, error) {
	sqlText := `SELECT id, title, body, created FROM snippets`
	var args []any
	if query != "" {
		sqlText += ` WHERE title LIKE ? ESCAPE '\' OR body LIKE ? ESCAPE '\'`
		pattern := "%" + escapeLike(query) + "%"
		args = append(args, pattern, pattern)
	}
	sqlText += ` ORDER BY id DESC LIMIT ?`
	args = append(args, limit)

	rows, err := s.db.Query(sqlText, args...)
	if err != nil {
		return nil, fmt.Errorf("list snippets: %w", err)
	}
	defer rows.Close()
	var out []Snippet
	for rows.Next() {
		var sn Snippet
		var created string
		if err := rows.Scan(&sn.ID, &sn.Title, &sn.Body, &created); err != nil {
			return nil, err
		}
		t, err := time.Parse(timeFormat, created)
		if err != nil {
			return nil, fmt.Errorf("snippet %d: bad created time %q: %w", sn.ID, created, err)
		}
		sn.Created = t
		out = append(out, sn)
	}
	return out, rows.Err()
}

// escapeLike makes %, _ and \ in user input match themselves in LIKE.
func escapeLike(s string) string {
	r := strings.NewReplacer(`\`, `\\`, `%`, `\%`, `_`, `\_`)
	return r.Replace(s)
}
