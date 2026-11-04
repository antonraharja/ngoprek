package stack

import "errors"

// Stack is a stack of strings. Make one with New.
type Stack struct {
	items []string
}

// New returns an empty stack.
func New() *Stack {
	return &Stack{}
}

// Push adds v on top.
func (s *Stack) Push(v string) {
	s.items = append(s.items, v)
}

// Pop removes and returns the top item, or returns an error if the stack is
// empty.
func (s *Stack) Pop() (string, error) {
	if len(s.items) == 0 {
		return "", errors.New("the stack is empty")
	}
	last := len(s.items) - 1
	top := s.items[last]
	s.items = s.items[:last]
	return top, nil
}

// Size returns the number of items.
func (s *Stack) Size() int {
	return len(s.items)
}
