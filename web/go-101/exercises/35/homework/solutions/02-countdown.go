// Homework 35a, problem 1: Countdown. Solution.
//
// Run with: go run exercises/35/homework/solutions/02-countdown.go -from 3s

package main

import (
	"flag"
	"fmt"
	"os"
	"time"
)

func main() {
	from := flag.Duration("from", 5*time.Second, "where to count down from, such as 10s")
	flag.Parse()

	if *from <= 0 {
		fmt.Fprintln(os.Stderr, "countdown: -from must be more than 0")
		os.Exit(2)
	}

	for left := *from; left > 0; left -= time.Second {
		fmt.Println(left)
		time.Sleep(time.Second)
	}
	fmt.Println("Go!")
}
