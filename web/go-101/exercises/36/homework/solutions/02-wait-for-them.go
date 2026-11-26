package main

import (
	"fmt"
	"sync"
	"time"
)

func report(room string) {
	time.Sleep(200 * time.Millisecond)
	fmt.Println(room, "is clean")
}

func main() {
	var wg sync.WaitGroup
	wg.Go(func() { report("Kitchen") })
	wg.Go(func() { report("Bedroom") })
	wg.Go(func() { report("Bathroom") })
	wg.Wait()

	fmt.Println("All reports in")
}
