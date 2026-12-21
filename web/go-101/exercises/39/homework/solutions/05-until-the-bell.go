package main

import (
	"fmt"
	"time"
)

// work does one step of the job.
func work() {
	time.Sleep(200 * time.Millisecond)
}

func main() {
	bell := time.After(500 * time.Millisecond)
	steps := 0

	for {
		select {
		case <-bell:
			fmt.Printf("Bell! Stopped after %d steps.\n", steps)
			return
		default:
			// The bell has not rung yet: go on working.
		}

		work()
		steps++
		fmt.Println("step", steps)
	}
}
