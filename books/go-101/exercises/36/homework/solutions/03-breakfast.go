package main

import (
	"fmt"
	"sync"
	"time"
)

// cook pretends to do a kitchen job that takes the given time.
func cook(job string, d time.Duration) {
	time.Sleep(d)
	fmt.Println("Finished:", job)
}

func main() {
	start := time.Now()

	var wg sync.WaitGroup
	wg.Go(func() { cook("boil the water", 500*time.Millisecond) })
	wg.Go(func() { cook("fry the egg", 400*time.Millisecond) })
	wg.Go(func() { cook("toast the bread", 300*time.Millisecond) })
	wg.Wait()

	fmt.Println("Breakfast took", time.Since(start).Round(100*time.Millisecond))
}
