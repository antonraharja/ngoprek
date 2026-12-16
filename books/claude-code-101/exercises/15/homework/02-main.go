// Chapter 15, Problem 2. A main.go for the Snipbox skeleton.
// It compiles. Compare it with spec.md (Configuration) and CLAUDE.md.
package main

import (
	"flag"
	"log"
	"net/http"
)

func main() {
	addr := flag.String("addr", "localhost:4000", "listen address")
	dbPath := flag.String("db", "", "path of the SQLite database file")
	flag.Parse()

	store, err := OpenStore(*dbPath)
	if err != nil {
		log.Println("could not open database:", err)
	}

	app := newApp(store)
	srv := &http.Server{Addr: *addr, Handler: app.routes()}
	log.Printf("listening on %s", *addr)
	srv.ListenAndServe()
}
