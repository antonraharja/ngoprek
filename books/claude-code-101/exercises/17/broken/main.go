// Command snipbox is a small web app for saving and sharing text snippets.
package main

import (
	"flag"
	"fmt"
	"log"
	"net/http"
	"os"
)

func main() {
	addr := flag.String("addr", "", "listen address, for example localhost:4000 (required)")
	dbPath := flag.String("db", "", "path of the SQLite database file (required)")
	flag.Parse()

	if *addr == "" || *dbPath == "" {
		fmt.Fprintln(os.Stderr, "snipbox: -addr and -db are required")
		flag.Usage()
		os.Exit(2)
	}

	store, err := OpenStore(*dbPath)
	if err != nil {
		log.Fatal(err)
	}
	defer store.Close()

	app, err := newApp(store)
	if err != nil {
		log.Fatal(err)
	}

	srv := &http.Server{Addr: *addr, Handler: app.routes()}
	log.Printf("listening on %s", *addr)
	log.Fatal(srv.ListenAndServe())
}
