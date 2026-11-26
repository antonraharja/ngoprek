package note

import (
	"strings"
	"testing"
	"time"
)

func TestNew(t *testing.T) {
	created := time.Date(2026, 11, 26, 9, 30, 0, 0, time.UTC)

	n, err := New("  buy milk  ", created)
	if err != nil {
		t.Fatalf("New gave error %v", err)
	}
	want := Note{Text: "buy milk", Created: created}
	if n != want {
		t.Errorf("New gave %+v, want %+v", n, want)
	}
}

func TestNewErrors(t *testing.T) {
	tests := []struct {
		name string
		text string
	}{
		{"empty", ""},
		{"only spaces", "   "},
		{"too long", strings.Repeat("x", MaxLength+1)},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			_, err := New(tt.text, time.Now())
			if err == nil {
				t.Errorf("New(%q) gave no error", tt.text)
			}
		})
	}
}
