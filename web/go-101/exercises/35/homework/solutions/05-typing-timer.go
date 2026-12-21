// Homework 35a, problem 2: Typing timer. Solution.
//
// Run with: go run exercises/35/homework/solutions/05-typing-timer.go

package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
	"time"
)

const sentence = "The quick brown fox jumps over the lazy dog"

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Println("Type this sentence and press Enter:")
	fmt.Println(sentence)

	start := time.Now()
	text, err := reader.ReadString('\n')
	elapsed := time.Since(start)

	typed := strings.TrimSpace(text)
	if err != nil && typed == "" {
		fmt.Println("Nothing was typed.")
		return
	}
	speed := float64(len(sentence)) / elapsed.Seconds()

	fmt.Println("Time:", elapsed.Round(100*time.Millisecond))
	fmt.Printf("Speed: %.1f characters per second\n", speed)
	if typed == sentence {
		fmt.Println("Perfect!")
	} else {
		fmt.Println("Not quite the same.")
	}
}
