package main

import (
	"database/sql"
	"errors"
	"fmt"
	"strings"
	"time"

	_ "modernc.org/sqlite"
)

// ErrNotFound is returned when a row does not exist or is not visible.
var ErrNotFound = errors.New("not found")

// ErrDuplicate is returned when a unique value is already taken.
var ErrDuplicate = errors.New("already exists")

const timeFormat = "2006-01-02 15:04:05"

const schema = `
CREATE TABLE IF NOT EXISTS users (
	id            INTEGER PRIMARY KEY,
	name          TEXT NOT NULL UNIQUE,
	password_hash BLOB NOT NULL,
	created       TEXT NOT NULL
);
CREATE TABLE IF NOT EXISTS snippets (
	id       INTEGER PRIMARY KEY,
	owner_id INTEGER NOT NULL REFERENCES users(id) ON DELETE CASCADE,
	title    TEXT NOT NULL,
	body     TEXT NOT NULL,
	public   INTEGER NOT NULL,
	created  TEXT NOT NULL
);
CREATE INDEX IF NOT EXISTS snippets_owner ON snippets(owner_id, id);
CREATE INDEX IF NOT EXISTS snippets_public ON snippets(public, id);
CREATE TABLE IF NOT EXISTS sessions (
	token_hash BLOB PRIMARY KEY,
	user_id    INTEGER NOT NULL REFERENCES users(id) ON DELETE CASCADE,
	expires    TEXT NOT NULL
);
`

// Snippet is one piece of saved text.
type Snippet struct {
	ID      int64
	OwnerID int64
	Owner   string
	Title   string
	Body    string
	Public  bool
	Created time.Time
}

// User is an account.
type User struct {
	ID           int64
	Name         string
	PasswordHash []byte
}

// Store wraps the SQLite database.
type Store struct {
	db *sql.DB
}

// OpenStore opens (or creates) the database file at path and applies the schema.
func OpenStore(path string) (*Store, error) {
	dsn := "file:" + path + "?_pragma=foreign_keys(1)&_pragma=busy_timeout(5000)&_pragma=journal_mode(WAL)"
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

func isUnique(err error) bool {
	return err != nil && strings.Contains(err.Error(), "UNIQUE constraint failed")
}

// CreateUser stores a new account and returns its id.
func (s *Store) CreateUser(name string, hash []byte) (int64, error) {
	res, err := s.db.Exec(`INSERT INTO users (name, password_hash, created) VALUES (?, ?, ?)`,
		name, hash, time.Now().UTC().Format(timeFormat))
	if isUnique(err) {
		return 0, ErrDuplicate
	}
	if err != nil {
		return 0, fmt.Errorf("insert user: %w", err)
	}
	return res.LastInsertId()
}

// UserByName returns the account with this name.
func (s *Store) UserByName(name string) (User, error) {
	var u User
	err := s.db.QueryRow(`SELECT id, name, password_hash FROM users WHERE name = ?`, name).
		Scan(&u.ID, &u.Name, &u.PasswordHash)
	if errors.Is(err, sql.ErrNoRows) {
		return User{}, ErrNotFound
	}
	if err != nil {
		return User{}, fmt.Errorf("select user: %w", err)
	}
	return u, nil
}

// CreateSnippet stores a snippet and returns its id.
func (s *Store) CreateSnippet(sn Snippet) (int64, error) {
	res, err := s.db.Exec(`INSERT INTO snippets (owner_id, title, body, public, created) VALUES (?, ?, ?, ?, ?)`,
		sn.OwnerID, sn.Title, sn.Body, sn.Public, time.Now().UTC().Format(timeFormat))
	if err != nil {
		return 0, fmt.Errorf("insert snippet: %w", err)
	}
	return res.LastInsertId()
}

// Snippet returns one snippet, whoever owns it. Callers check visibility.
func (s *Store) Snippet(id int64) (Snippet, error) {
	row := s.db.QueryRow(`
		SELECT s.id, s.owner_id, u.name, s.title, s.body, s.public, s.created
		FROM snippets s JOIN users u ON u.id = s.owner_id
		WHERE s.id = ?`, id)
	sn, err := scanSnippet(row)
	if errors.Is(err, sql.ErrNoRows) {
		return Snippet{}, ErrNotFound
	}
	return sn, err
}

// ListSnippets returns the snippets viewerID may see (public ones and the
// viewer's own), in the order named by sort. A non-empty query matches
// title or body. viewerID 0 means nobody is logged in.
func (s *Store) ListSnippets(viewerID int64, query, sort string, limit, offset int) ([]Snippet, error) {
	sqlText := `
		SELECT s.id, s.owner_id, u.name, s.title, s.body, s.public, s.created
		FROM snippets s JOIN users u ON u.id = s.owner_id
		WHERE (s.public = 1 OR s.owner_id = ?)`
	args := []any{viewerID}
	if query != "" {
		sqlText += ` AND (s.title LIKE ? ESCAPE '\' OR s.body LIKE ? ESCAPE '\')`
		pattern := "%" + escapeLike(query) + "%"
		args = append(args, pattern, pattern)
	}
	sqlText += ` ORDER BY ` + sortColumn(sort) + ` LIMIT ? OFFSET ?`
	args = append(args, limit, offset)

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

// DeleteSnippet removes a snippet if ownerID owns it.
func (s *Store) DeleteSnippet(id, ownerID int64) error {
	res, err := s.db.Exec(`DELETE FROM snippets WHERE id = ? AND owner_id = ?`, id, ownerID)
	if err != nil {
		return fmt.Errorf("delete snippet: %w", err)
	}
	n, err := res.RowsAffected()
	if err != nil {
		return err
	}
	if n == 0 {
		return ErrNotFound
	}
	return nil
}

// CreateSession stores the hash of a session token.
func (s *Store) CreateSession(tokenHash []byte, userID int64, expires time.Time) error {
	_, err := s.db.Exec(`INSERT INTO sessions (token_hash, user_id, expires) VALUES (?, ?, ?)`,
		tokenHash, userID, expires.UTC().Format(timeFormat))
	if err != nil {
		return fmt.Errorf("insert session: %w", err)
	}
	return nil
}

// SessionUser returns the user of an unexpired session.
func (s *Store) SessionUser(tokenHash []byte) (User, error) {
	var u User
	err := s.db.QueryRow(`
		SELECT u.id, u.name FROM sessions s JOIN users u ON u.id = s.user_id
		WHERE s.token_hash = ? AND s.expires > ?`,
		tokenHash, time.Now().UTC().Format(timeFormat)).Scan(&u.ID, &u.Name)
	if errors.Is(err, sql.ErrNoRows) {
		return User{}, ErrNotFound
	}
	if err != nil {
		return User{}, fmt.Errorf("select session: %w", err)
	}
	return u, nil
}

// DeleteSession removes one session.
func (s *Store) DeleteSession(tokenHash []byte) error {
	_, err := s.db.Exec(`DELETE FROM sessions WHERE token_hash = ?`, tokenHash)
	return err
}

// sortColumn turns the sort parameter into an ORDER BY clause. Anything
// else is passed through, so other columns can be sorted on too.
func sortColumn(sort string) string {
	switch sort {
	case "", "newest":
		return "s.id DESC"
	case "oldest":
		return "s.id ASC"
	case "title":
		return "s.title COLLATE NOCASE"
	}
	return sort
}

// AllSnippets returns every snippet, private ones included, for export.
func (s *Store) AllSnippets() ([]Snippet, error) {
	rows, err := s.db.Query(`
		SELECT s.id, s.owner_id, u.name, s.title, s.body, s.public, s.created
		FROM snippets s JOIN users u ON u.id = s.owner_id ORDER BY s.id`)
	if err != nil {
		return nil, fmt.Errorf("all snippets: %w", err)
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

type scanner interface{ Scan(dest ...any) error }

func scanSnippet(sc scanner) (Snippet, error) {
	var sn Snippet
	var created string
	if err := sc.Scan(&sn.ID, &sn.OwnerID, &sn.Owner, &sn.Title, &sn.Body, &sn.Public, &created); err != nil {
		return Snippet{}, err
	}
	t, err := time.Parse(timeFormat, created)
	if err != nil {
		return Snippet{}, fmt.Errorf("snippet %d: bad created time %q: %w", sn.ID, created, err)
	}
	sn.Created = t
	return sn, nil
}

// escapeLike makes %, _ and \ in user input match themselves in LIKE.
func escapeLike(s string) string {
	r := strings.NewReplacer(`\`, `\\`, `%`, `\%`, `_`, `\_`)
	return r.Replace(s)
}
