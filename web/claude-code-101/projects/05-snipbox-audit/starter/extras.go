package main

import (
	"bytes"
	"encoding/json"
	"fmt"
	"net/http"
	"os"
	"strings"
)

// exportKey protects the export endpoint used by the backup script.
const exportKey = "sk-fake-7c1e9a40b2d84f6e93a5c0d1"

// export returns every snippet as JSON: GET /export?key=...
func (a *app) export(w http.ResponseWriter, r *http.Request) {
	if r.URL.Query().Get("key") != exportKey {
		http.Error(w, "Forbidden", http.StatusForbidden)
		return
	}
	snippets, err := a.store.AllSnippets()
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(snippets)
}

// debugVars shows the configuration, to help when something is wrong on the server.
func (a *app) debugVars(w http.ResponseWriter, r *http.Request) {
	w.Header().Set("Content-Type", "text/plain; charset=utf-8")
	fmt.Fprintf(w, "addr=%s\ndb=%s\nsecure_cookies=%v\n\n", a.cfg.addr, a.cfg.dbPath, a.cfg.secureCookies)
	for _, kv := range os.Environ() {
		fmt.Fprintln(w, kv)
	}
}

// notify posts a new snippet to the chat webhook, if one is set.
func (a *app) notify(sn Snippet) {
	hook := os.Getenv("SNIPBOX_WEBHOOK_URL")
	if hook == "" {
		return
	}
	msg := strings.NewReplacer(`"`, `'`).Replace(sn.Owner + " saved " + sn.Title)
	body, _ := json.Marshal(map[string]string{"text": msg})
	http.Post(hook, "application/json", bytes.NewReader(body))
}
