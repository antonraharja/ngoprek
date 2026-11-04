package main

import "fmt"

type lightSwitch struct {
	on bool
}

func (s *lightSwitch) toggle() {
	s.on = !s.on
}

func (s *lightSwitch) isOn() bool {
	return s.on
}

func main() {
	s := lightSwitch{}
	fmt.Println(s.isOn()) // false

	s.toggle()
	fmt.Println(s.isOn()) // true

	s.toggle()
	fmt.Println(s.isOn()) // false
}
