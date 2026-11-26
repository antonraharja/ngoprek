package greet

import "testing"

func TestHello(t *testing.T) {
	tests := []struct {
		name string
		want string
	}{
		{"Keiko", "Hello, Keiko!"},
		{"  Arif  ", "Hello, Arif!"},
		{"", "Hello, friend!"},
	}
	for _, tt := range tests {
		got := Hello(tt.name)
		if got != tt.want {
			t.Errorf("Hello(%q) = %q, want %q", tt.name, got, tt.want)
		}
	}
}

func TestGoodbye(t *testing.T) {
	got := Goodbye("")
	if got != "Goodbye, friend." {
		t.Errorf("Goodbye(\"\") = %q, want \"Goodbye, friend.\"", got)
	}
}
