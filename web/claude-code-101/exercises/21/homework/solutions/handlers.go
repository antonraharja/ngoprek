// handlers.go: Snipbox v1 handlers with validateSnippet extracted from
// createSnippet (Chapter 21, Problem 3). Replaces handlers.go of v1.
package main

import (
	"errors"
	"fmt"
	"net/http"
	"strconv"
	"strings"
	"unicode/utf8"
)

const (
	listSize = 50
	maxTitle = 100
	maxBody  = 20000
)

func (a *app) home(w http.ResponseWriter, r *http.Request) {
	q := strings.TrimSpace(r.URL.Query().Get("q"))
	snippets, err := a.store.ListSnippets(q, listSize)
	if err != nil {
		a.serverError(w, r, err)
		return
	}
	a.render(w, r, http.StatusOK, "home.html", map[string]any{
		"Snippets": snippets,
		"Query":    q,
	})
}

func (a *app) healthz(w http.ResponseWriter, r *http.Request) {
	if err := a.store.Ping(); err != nil {
		a.serverError(w, r, err)
		return
	}
	w.Header().Set("Content-Type", "text/plain; charset=utf-8")
	fmt.Fprintln(w, "ok")
}

func (a *app) newSnippetForm(w http.ResponseWriter, r *http.Request) {
	a.render(w, r, http.StatusOK, "new.html", nil)
}

func (a *app) createSnippet(w http.ResponseWriter, r *http.Request) {
	if err := r.ParseForm(); err != nil {
		http.Error(w, "Bad Request", http.StatusBadRequest)
		return
	}
	title := strings.TrimSpace(r.PostForm.Get("title"))
	body := r.PostForm.Get("body")

	if problems := validateSnippet(title, body); len(problems) > 0 {
		a.render(w, r, http.StatusUnprocessableEntity, "new.html", map[string]any{
			"Problems": problems, "Title": title, "Body": body,
		})
		return
	}

	id, err := a.store.CreateSnippet(title, body)
	if err != nil {
		a.serverError(w, r, err)
		return
	}
	http.Redirect(w, r, fmt.Sprintf("/snippets/%d", id), http.StatusSeeOther)
}

// snippetFromURL loads the snippet named by the {id} in the URL.
func (a *app) snippetFromURL(w http.ResponseWriter, r *http.Request) (Snippet, bool) {
	id, err := strconv.ParseInt(r.PathValue("id"), 10, 64)
	if err != nil || id < 1 {
		a.notFound(w, r)
		return Snippet{}, false
	}
	sn, err := a.store.Snippet(id)
	if errors.Is(err, ErrNotFound) {
		a.notFound(w, r)
		return Snippet{}, false
	}
	if err != nil {
		a.serverError(w, r, err)
		return Snippet{}, false
	}
	return sn, true
}

func (a *app) viewSnippet(w http.ResponseWriter, r *http.Request) {
	sn, ok := a.snippetFromURL(w, r)
	if !ok {
		return
	}
	a.render(w, r, http.StatusOK, "view.html", map[string]any{"Snippet": sn})
}

func (a *app) rawSnippet(w http.ResponseWriter, r *http.Request) {
	sn, ok := a.snippetFromURL(w, r)
	if !ok {
		return
	}
	w.Header().Set("Content-Type", "text/plain; charset=utf-8")
	fmt.Fprint(w, sn.Body)
}

// validateSnippet returns one message per problem with a title and body,
// or nil when both are valid. title is expected to be trimmed already.
func validateSnippet(title, body string) []string {
	var problems []string
	if title == "" || utf8.RuneCountInString(title) > maxTitle {
		problems = append(problems, fmt.Sprintf("Title must be 1 to %d characters.", maxTitle))
	}
	if strings.TrimSpace(body) == "" || utf8.RuneCountInString(body) > maxBody {
		problems = append(problems, fmt.Sprintf("Body must be 1 to %d characters.", maxBody))
	}
	return problems
}
