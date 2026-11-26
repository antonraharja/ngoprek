package main

import (
	"context"
	"fmt"
	"os"
	"os/signal"
	"sync"
	"time"
)

const jobCount = 12

// doJob pretends to work for n times 100 milliseconds, and gives up if ctx is
// done first.
func doJob(ctx context.Context, n int) error {
	select {
	case <-ctx.Done():
		return ctx.Err()
	case <-time.After(time.Duration(n) * 100 * time.Millisecond):
		return nil
	}
}

func worker(ctx context.Context, jobs <-chan int, results chan<- int) {
	for n := range jobs {
		err := doJob(ctx, n)
		if err != nil {
			return
		}
		results <- n
	}
}

func sendJobs(ctx context.Context, jobs chan<- int) {
	defer close(jobs)
	for n := 1; n <= jobCount; n++ {
		select {
		case <-ctx.Done():
			return
		case jobs <- n:
		}
	}
}

func main() {
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	defer stop()

	start := time.Now()

	jobs := make(chan int)
	results := make(chan int)

	var wg sync.WaitGroup
	for range 4 {
		wg.Go(func() {
			worker(ctx, jobs, results)
		})
	}
	go sendJobs(ctx, jobs)
	go func() {
		wg.Wait()
		close(results)
	}()

	ticker := time.NewTicker(500 * time.Millisecond)
	defer ticker.Stop()

	done := 0
	for done < jobCount {
		select {
		case _, ok := <-results:
			if !ok {
				// Every worker has stopped before all the jobs were done.
				fmt.Printf("Stopped by Ctrl+C after %d of %d jobs.\n", done, jobCount)
				return
			}
			done = done + 1
		case <-ticker.C:
			fmt.Printf("progress: %d of %d done\n", done, jobCount)
		}
	}

	fmt.Printf("All %d jobs done.\n", jobCount)
	fmt.Println("Took about", time.Since(start).Round(100*time.Millisecond))
}
