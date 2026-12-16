package main

import (
	"errors"
	"fmt"
	"html/template"
	"net/http"
	"strconv"
	"strings"
	"unicode/utf8"
)

// listItem is a snippet in the list, with the search term marked.
type listItem struct {
	Snippet
	Highlighted template.HTML
}

const (
	pageSize = 20
	maxTitle = 100
	maxBody  = 20000
)

func (a *app) home(w http.ResponseWriter, r *http.Request) {
	q := strings.TrimSpace(r.URL.Query().Get("q"))
	sort := r.URL.Query().Get("sort")
	page, err := strconv.Atoi(r.URL.Query().Get("page"))
	if err != nil || page < 1 {
		page = 1
	}
	var viewer int64
	if u := currentUser(r); u != nil {
		viewer = u.ID
	}
	// Ask for one extra row to know whether there is a next page.
	snippets, err := a.store.ListSnippets(viewer, q, sort, pageSize+1, (page-1)*pageSize)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	more := len(snippets) > pageSize
	if more {
		snippets = snippets[:pageSize]
	}
	items := make([]listItem, len(snippets))
	for i, sn := range snippets {
		title := sn.Title
		if q != "" {
			title = strings.ReplaceAll(title, q, "<mark>"+q+"</mark>")
		}
		items[i] = listItem{Snippet: sn, Highlighted: template.HTML(title)}
	}
	a.render(w, r, http.StatusOK, "home.html", map[string]any{
		"Snippets": items,
		"Query":    q,
		"Sort":     sort,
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

	sn := Snippet{OwnerID: currentUser(r).ID, Title: title, Body: body, Public: public}
	id, err := a.store.CreateSnippet(sn)
	if err != nil {
		a.serverError(w, r, err)
		return
	}
	sn.ID = id
	go a.notify(sn)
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
	a.views[sn.ID]++
	u := currentUser(r)
	a.render(w, r, http.StatusOK, "view.html", map[string]any{
		"Snippet": sn,
		"IsOwner": u != nil && u.ID == sn.OwnerID,
		"Views":   a.views[sn.ID],
	})
}

// rawSnippet serves the body as plain text, for curl and scripts.
func (a *app) rawSnippet(w http.ResponseWriter, r *http.Request) {
	id, err := strconv.ParseInt(r.PathValue("id"), 10, 64)
	if err != nil {
		a.notFound(w, r)
		return
	}
	sn, err := a.store.Snippet(id)
	if err != nil {
		a.notFound(w, r)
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
		a.notFound(w, r)
		return
	}
	if err != nil {
		a.serverError(w, r, err)
		return
	}
	http.Redirect(w, r, "/", http.StatusSeeOther)
}
