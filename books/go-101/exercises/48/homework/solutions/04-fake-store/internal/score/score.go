// Package score holds the rules for a score. It knows nothing about files or
// the web.
package score

import (
	"errors"
	"strings"
)

// Score is the points one player got in one game.
type Score struct {
	Player string `json:"player"`
	Points int    `json:"points"`
}

// New trims and checks the values.
func New(player string, points int) (Score, error) {
	player = strings.TrimSpace(player)
	if player == "" {
		return Score{}, errors.New("the player has no name")
	}
	if points < 0 {
		return Score{}, errors.New("the points cannot be below 0")
	}
	return Score{Player: player, Points: points}, nil
}
