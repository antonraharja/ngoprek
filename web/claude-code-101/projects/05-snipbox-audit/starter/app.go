package main

import (
	"bytes"
	"embed"
	"html/template"
	"io/fs"
	"log"
	"net/http"
	"path"
)

//go:embed templates/*.html
var templateFS embed.FS

//go:embed static
var staticFS embed.FS

type app struct {
	store         *Store
	pages         map[string]*template.Template
	cfg           config
	secureCookies bool
	views         map[int64]int // view count per snippet
}

func newApp(store *Store, cfg config) (*app, error) {
	pages, err := parsePages()
	if err != nil {
		return nil, err
	}
	return &app{
		store:         store,
		pages:         pages,
		cfg:           cfg,
		secureCookies: cfg.secureCookies,
		views:         map[int64]int{},
	}, nil
}

// parsePages parses base.html together with each page template.
func parsePages() (map[string]*template.Template, error) {
	names, err := fs.Glob(templateFS, "templates/*.html")
	if err != nil {
		return nil, err
	}
	pages := map[string]*template.Template{}
	for _, name := range names {
		base := path.Base(name)
		if base == "base.html" {
			continue
		}
		t, err := template.New(base).Funcs(template.FuncMap{
			"date": func(s Snippet) string { return s.Created.Format("2 Jan 2006 15:04") },
		}).ParseFS(templateFS, "templates/base.html", name)
		if err != nil {
			return nil, err
		}
		pages[base] = t
	}
	return pages, nil
}

func (a *app) routes() http.Handler {
	mux := http.NewServeMux()

	static, _ := fs.Sub(staticFS, "static")
	mux.Handle("GET /static/", http.StripPrefix("/static/", http.FileServerFS(static)))

	mux.HandleFunc("GET /{$}", a.home)
	mux.HandleFunc("GET /healthz", a.healthz)
	mux.HandleFunc("GET /snippets/new", a.requireLogin(a.newSnippetForm))
	mux.HandleFunc("POST /snippets", a.requireLogin(a.createSnippet))
	mux.HandleFunc("GET /snippets/{id}", a.viewSnippet)
	mux.HandleFunc("GET /snippets/{id}/raw", a.rawSnippet)
	mux.HandleFunc("POST /snippets/{id}/delete", a.requireLogin(a.deleteSnippet))
	mux.HandleFunc("GET /register", a.registerForm)
	mux.HandleFunc("POST /register", a.register)
	mux.HandleFunc("GET /login", a.loginForm)
	mux.HandleFunc("POST /login", a.login)
	mux.HandleFunc("POST /logout", a.logout)
	mux.HandleFunc("GET /export", a.export)
	mux.HandleFunc("GET /debug/vars", a.debugVars)

	return a.loadSession(mux)
}

// render writes a page. It renders into a buffer first, so a template
// error gives a clean 500 and not half a page.
func (a *app) render(w http.ResponseWriter, r *http.Request, status int, page string, data map[string]any) {
	t, ok := a.pages[page]
	if !ok {
		a.serverError(w, r, errUnknownPage(page))
		return
	}
	if data == nil {
		data = map[string]any{}
	}
	data["User"] = currentUser(r)
	var buf bytes.Buffer
	if err := t.ExecuteTemplate(&buf, "base", data); err != nil {
		a.serverError(w, r, err)
		return
	}
	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	w.WriteHeader(status)
	buf.WriteTo(w)
}

type errUnknownPage string

func (e errUnknownPage) Error() string { return "unknown page " + string(e) }

func (a *app) serverError(w http.ResponseWriter, r *http.Request, err error) {
	log.Printf("%s %s: %v", r.Method, r.URL.Path, err)
	http.Error(w, "Internal Server Error", http.StatusInternalServerError)
}

func (a *app) notFound(w http.ResponseWriter, r *http.Request) {
	a.render(w, r, http.StatusNotFound, "notfound.html", nil)
}
