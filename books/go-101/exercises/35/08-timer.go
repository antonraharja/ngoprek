// Chapter 35a example: a duration flag and time.Sleep.
// Run with: go run exercises/35/08-timer.go -wait 2s

package main

import (
	"flag"
	"fmt"
	"time"
)

func main() {
	wait := flag.Duration("wait", 3*time.Second, "how long to wait, such as 90s or 2m")
	flag.Parse()

	fmt.Printf("Waiting %v...\n", *wait)
	time.Sleep(*wait)
	fmt.Println("Time is up!")
}
