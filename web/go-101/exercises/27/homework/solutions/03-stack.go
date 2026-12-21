package main

import "fmt"

type stack struct {
	items []string
}

func (s *stack) push(v string) {
	s.items = append(s.items, v)
}

func (s *stack) pop() (string, bool) {
	if len(s.items) == 0 {
		return "", false
	}
	last := len(s.items) - 1
	top := s.items[last]
	s.items = s.items[:last]
	return top, true
}

func (s *stack) peek() (string, bool) {
	if len(s.items) == 0 {
		return "", false
	}
	return s.items[len(s.items)-1], true
}

func (s *stack) size() int {
	return len(s.items)
}

func main() {
	s := stack{}
	s.push("a")
	s.push("b")
	s.push("c")

	fmt.Println("size:", s.size()) // size: 3
	top, _ := s.peek()
	fmt.Println("top:", top) // top: c

	v, _ := s.pop()
	fmt.Println("popped:", v) // popped: c
	v, _ = s.pop()
	fmt.Println("popped:", v) // popped: b

	for s.size() > 0 {
		v, _ := s.pop()
		fmt.Println("popped:", v) // popped: a
	}

	v, ok := s.pop()
	fmt.Printf("empty pop: %q %v\n", v, ok) // empty pop: "" false
}
