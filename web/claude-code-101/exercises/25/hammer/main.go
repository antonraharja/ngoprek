// hammer sends GET requests to one URL from many goroutines at once.
// Usage: go run . URL WORKERS SECONDS
package main

import (
	"fmt"
	"io"
	"net/http"
	"os"
	"strconv"
	"sync"
	"sync/atomic"
	"time"
)

func main() {
	url := os.Args[1]
	workers, _ := strconv.Atoi(os.Args[2])
	secs, _ := strconv.Atoi(os.Args[3])
	stop := time.Now().Add(time.Duration(secs) * time.Second)
	client := &http.Client{Transport: &http.Transport{MaxIdleConnsPerHost: workers}}
	var ok, failed atomic.Int64
	var wg sync.WaitGroup
	for range workers {
		wg.Go(func() {
			for time.Now().Before(stop) {
				res, err := client.Get(url)
				if err != nil {
					failed.Add(1)
					continue
				}
				io.Copy(io.Discard, res.Body)
				res.Body.Close()
				ok.Add(1)
			}
		})
	}
	wg.Wait()
	fmt.Printf("ok %d, failed %d\n", ok.Load(), failed.Load())
}
