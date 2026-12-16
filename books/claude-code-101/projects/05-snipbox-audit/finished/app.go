package main

import (
	"bytes"
	"embed"
	"html/template"
	"io/fs"
	"log/slog"
	"net/http"
	"path"
)

//go:embed templates/*.html
var templateFS embed.FS

//go:embed static
var staticFS embed.FS

type app struct {
	store         *Store
	logger        *slog.Logger
	pages         map[string]*template.Template
	secureCookies bool
	loginLimit    *limiter
}

func newApp(store *Store, logger *slog.Logger, secureCookies bool) (*app, error) {
	pages, err := parsePages()
	if err != nil {
		return nil, err
	}
	return &app{
		store:         store,
		logger:        logger,
		pages:         pages,
		secureCookies: secureCookies,
		loginLimit:    newLimiter(5, loginWindow),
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

	csrf := http.NewCrossOriginProtection()
	csrf.SetDenyHandler(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		a.logger.Warn("security", "event", "cross_origin_rejected",
			"method", r.Method, "path", r.URL.Path, "ip", clientIP(r),
			"origin", r.Header.Get("Origin"), "sec_fetch_site", r.Header.Get("Sec-Fetch-Site"))
		http.Error(w, "Forbidden", http.StatusForbidden)
	}))

	var h http.Handler = mux
	h = a.loadSession(h)
	h = csrf.Handler(h)
	h = secureHeaders(h)
	h = a.logRequests(h)
	h = a.recoverPanic(h)
	return h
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
	a.logger.Error("request failed", "method", r.Method, "path", r.URL.Path, "err", err)
	http.Error(w, "Internal Server Error", http.StatusInternalServerError)
}

func (a *app) notFound(w http.ResponseWriter, r *http.Request) {
	a.render(w, r, http.StatusNotFound, "notfound.html", nil)
}
