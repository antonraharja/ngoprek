package main

import (
	"bytes"
	"testing"
)

func TestRun(t *testing.T) {
	tests := []struct {
		args []string
		want string
	}{
		{[]string{"100"}, "100.0 C is 212.0 F\n"},
		{[]string{"-to", "f", "0"}, "0.0 C is 32.0 F\n"},
		{[]string{"-to", "c", "212"}, "212.0 F is 100.0 C\n"},
		// "--" ends the flags, so that -40 is read as a number.
		{[]string{"--", "-40"}, "-40.0 C is -40.0 F\n"},
	}
	for _, tt := range tests {
		var out bytes.Buffer
		err := run(tt.args, &out)
		if err != nil {
			t.Errorf("run(%q) gave error %v", tt.args, err)
			continue
		}
		if out.String() != tt.want {
			t.Errorf("run(%q) wrote %q, want %q", tt.args, out.String(), tt.want)
		}
	}
}

func TestRunErrors(t *testing.T) {
	tests := [][]string{
		{},
		{"1", "2"},
		{"warm"},
		{"-to", "k", "5"},
	}
	for _, args := range tests {
		var out bytes.Buffer
		err := run(args, &out)
		if err == nil {
			t.Errorf("run(%q) gave no error", args)
		}
		if out.Len() != 0 {
			t.Errorf("run(%q) wrote %q after an error", args, out.String())
		}
	}
}
