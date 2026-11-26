package main

import (
	"context"
	"flag"
	"fmt"
	"os"
	"time"
)

const chunks = 8

// download fetches the chunks one after another, and stops early if ctx is
// done.
func download(ctx context.Context) error {
	for i := 1; i <= chunks; i++ {
		select {
		case <-ctx.Done():
			return ctx.Err()
		case <-time.After(300 * time.Millisecond):
			fmt.Printf("chunk %d of %d\n", i, chunks)
		}
	}
	return nil
}

func main() {
	timeout := flag.Duration("timeout", time.Second, "how long to wait for the download")
	flag.Parse()

	ctx, cancel := context.WithTimeout(context.Background(), *timeout)
	defer cancel()

	err := download(ctx)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Download stopped:", err)
		cancel() // os.Exit skips deferred calls
		os.Exit(1)
	}
	fmt.Println("Download complete.")
}
