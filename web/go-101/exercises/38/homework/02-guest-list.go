// Homework 38, problem 2: A guest list.
//
// Three tables each add their guests at the same time. Write the type
// guestList: a struct with a sync.Mutex and a slice of names, and three methods
// with pointer receivers:
//
//   add(name string)   adds one name
//   size() int         returns how many names there are
//   sorted() []string  returns a sorted copy of the names
//
// Each method locks the mutex, with defer to unlock it. main is finished.
//
// Run with: go run exercises/38/homework/02-guest-list.go

package main

import (
	"fmt"
	"strings"
	"sync"
)

// guestList holds names. Make one with newGuestList.
type guestList struct {
	// TODO: add the mutex and the slice.
}

func newGuestList() *guestList {
	return &guestList{}
}

func (g *guestList) add(name string) {
	// TODO: lock, then add name to the slice.
}

func (g *guestList) size() int {
	// TODO: lock, then replace this placeholder value.
	return 0
}

func (g *guestList) sorted() []string {
	// TODO: lock, copy the slice, sort the copy, and return it.
	return []string{"TODO"}
}

func main() {
	tables := [][]string{
		{"Rina", "Budi", "Sari"},
		{"Keiko", "Arif"},
		{"Maya", "Tom", "Ana", "Joko"},
	}

	guests := newGuestList()

	var wg sync.WaitGroup
	for _, table := range tables {
		wg.Go(func() {
			for _, name := range table {
				guests.add(name)
			}
		})
	}
	wg.Wait()

	fmt.Println("Guests:", guests.size())
	fmt.Println(strings.Join(guests.sorted(), ", "))
}
