package main

import (
	"context"
	"fmt"
	"os"
	"os/signal"
	"time"
)

func main() {
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	defer stop()

	ticker := time.NewTicker(time.Second)
	defer ticker.Stop()

	for n := 5; n >= 1; n-- {
		fmt.Println(n)

		select {
		case <-ctx.Done():
			fmt.Printf("Countdown stopped at %d.\n", n)
			return
		case <-ticker.C:
		}
	}
	fmt.Println("Liftoff!")
}
