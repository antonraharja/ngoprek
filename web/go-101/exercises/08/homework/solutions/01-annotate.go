// Prints a tiny scoreboard line for one player.
// Used to check the score formula by eye.

package main

import "fmt"

func main() {
	fmt.Println("Player: Keiko") // the scoreboard only tracks one player for now
	// Everyone starts the round with 50. The 25 is the reward for a no-damage run.
	fmt.Println("Score:", 50+25)
}
