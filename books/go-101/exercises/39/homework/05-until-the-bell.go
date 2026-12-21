// Homework 39, problem 2: Work until the bell.
//
// work does one step of a job, which takes 200 milliseconds. Keep doing steps
// until the bell rings after 500 milliseconds, then print
// "Bell! Stopped after N steps." Before each step, check the bell with a
// select that has a default case, so that the check never waits. Print
// "step N" after each step.
//
// Run with: go run exercises/39/homework/05-until-the-bell.go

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

	// TODO: loop forever. At the top of the loop, use a select with two
	// cases: one that receives from bell, prints the message and returns,
	// and a default case that does nothing. After the select, call work,
	// add one to steps and print "step N". Then remove the next line, which
	// only stops Go from complaining that bell is not used.
	_ = bell
	work()
	steps++
	fmt.Println("TODO: step", steps)
}
