// Command snipbox is a small web app for saving and sharing text snippets.
package main

import (
	"flag"
	"fmt"
	"log"
	"net/http"
	"os"
)

type config struct {
	addr          string
	dbPath        string
	secureCookies bool
}

func main() {
	var cfg config
	flag.StringVar(&cfg.addr, "addr", "", "listen address, for example localhost:4000 (required)")
	flag.StringVar(&cfg.dbPath, "db", "", "path of the SQLite database file (required)")
	flag.BoolVar(&cfg.secureCookies, "secure-cookies", false, "send the session cookie only over HTTPS")
	flag.Parse()

	if cfg.addr == "" || cfg.dbPath == "" {
		fmt.Fprintln(os.Stderr, "snipbox: -addr and -db are required")
		flag.Usage()
		os.Exit(2)
	}

	store, err := OpenStore(cfg.dbPath)
	if err != nil {
		log.Fatal(err)
	}
	defer store.Close()

	app, err := newApp(store, cfg.secureCookies)
	if err != nil {
		log.Fatal(err)
	}

	srv := &http.Server{Addr: cfg.addr, Handler: app.routes()}
	log.Printf("listening on %s", cfg.addr)
	log.Fatal(srv.ListenAndServe())
}
