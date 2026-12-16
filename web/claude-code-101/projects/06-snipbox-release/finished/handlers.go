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
	pageSize = 20
	maxTitle = 100
	maxBody  = 20000
)

func (a *app) home(w http.ResponseWriter, r *http.Request) {
	q := strings.TrimSpace(r.URL.Query().Get("q"))
	page, err := strconv.Atoi(r.URL.Query().Get("page"))
	if err != nil || page < 1 {
		page = 1
	}
	var viewer int64
	if u := currentUser(r); u != nil {
		viewer = u.ID
	}
	// Ask for one extra row to know whether there is a next page.
	snippets, err := a.store.ListSnippets(viewer, q, pageSize+1, (page-1)*pageSize)
	if err != nil {
		a.serverError(w, r, err)
		return
	}
	more := len(snippets) > pageSize
	if more {
		snippets = snippets[:pageSize]
	}
	a.render(w, r, http.StatusOK, "home.html", map[string]any{
		"Snippets": snippets,
		"Query":    q,
		"Page":     page,
		"Prev":     page - 1,
		"Next":     page + 1,
		"More":     more,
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
	r.Body = http.MaxBytesReader(w, r.Body, 2*maxBody+4096)
	if err := r.ParseForm(); err != nil {
		http.Error(w, "Bad Request", http.StatusBadRequest)
		return
	}
	title := strings.TrimSpace(r.PostForm.Get("title"))
	body := r.PostForm.Get("body")
	public := r.PostForm.Get("public") == "on"

	var problems []string
	if title == "" || utf8.RuneCountInString(title) > maxTitle {
		problems = append(problems, fmt.Sprintf("Title must be 1 to %d characters.", maxTitle))
	}
	if strings.TrimSpace(body) == "" || utf8.RuneCountInString(body) > maxBody {
		problems = append(problems, fmt.Sprintf("Body must be 1 to %d characters.", maxBody))
	}
	if len(problems) > 0 {
		a.render(w, r, http.StatusUnprocessableEntity, "new.html", map[string]any{
			"Problems": problems, "Title": title, "Body": body, "Public": public,
		})
		return
	}

	id, err := a.store.CreateSnippet(Snippet{
		OwnerID: currentUser(r).ID, Title: title, Body: body, Public: public,
	})
	if err != nil {
		a.serverError(w, r, err)
		return
	}
	http.Redirect(w, r, fmt.Sprintf("/snippets/%d", id), http.StatusSeeOther)
}

// visibleSnippet loads the snippet in the URL if the visitor may see it.
// A private snippet of someone else is reported as not found, so its
// existence is not revealed.
func (a *app) visibleSnippet(w http.ResponseWriter, r *http.Request) (Snippet, bool) {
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
	u := currentUser(r)
	if !sn.Public && (u == nil || u.ID != sn.OwnerID) {
		a.logger.Warn("security", "event", "private_snippet_denied",
			"snippet", sn.ID, "user", userName(u), "ip", clientIP(r))
		a.notFound(w, r)
		return Snippet{}, false
	}
	return sn, true
}

func (a *app) viewSnippet(w http.ResponseWriter, r *http.Request) {
	sn, ok := a.visibleSnippet(w, r)
	if !ok {
		return
	}
	u := currentUser(r)
	a.render(w, r, http.StatusOK, "view.html", map[string]any{
		"Snippet": sn,
		"IsOwner": u != nil && u.ID == sn.OwnerID,
	})
}

func (a *app) rawSnippet(w http.ResponseWriter, r *http.Request) {
	sn, ok := a.visibleSnippet(w, r)
	if !ok {
		return
	}
	w.Header().Set("Content-Type", "text/plain; charset=utf-8")
	fmt.Fprint(w, sn.Body)
}

func (a *app) deleteSnippet(w http.ResponseWriter, r *http.Request) {
	id, err := strconv.ParseInt(r.PathValue("id"), 10, 64)
	if err != nil || id < 1 {
		a.notFound(w, r)
		return
	}
	u := currentUser(r)
	err = a.store.DeleteSnippet(id, u.ID)
	if errors.Is(err, ErrNotFound) {
		a.logger.Warn("security", "event", "delete_denied", "snippet", id, "user", u.Name, "ip", clientIP(r))
		a.notFound(w, r)
		return
	}
	if err != nil {
		a.serverError(w, r, err)
		return
	}
	a.logger.Info("snippet deleted", "snippet", id, "user", u.Name)
	http.Redirect(w, r, "/", http.StatusSeeOther)
}

func userName(u *User) string {
	if u == nil {
		return ""
	}
	return u.Name
}
