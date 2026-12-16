package main

import "testing"

func TestConvert(t *testing.T) {
	tests := []struct {
		in, want string
	}{
		{"0C", "32.0F"},
		{"100c", "212.0F"},
		{"32F", "0.0C"},
		{"-40F", "-40.0C"},
	}
	for _, tt := range tests {
		got, err := convert(tt.in)
		if err != nil || got != tt.want {
			t.Errorf("convert(%q) = %q, %v; want %q", tt.in, got, err, tt.want)
		}
	}
	if _, err := convert("12K"); err == nil {
		t.Error("convert(12K): want an error")
	}
}
