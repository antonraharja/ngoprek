package main

import (
	"bytes"
	"context"
	"os"
	"path/filepath"
	"testing"
)

func TestVersion(t *testing.T) {
	var out bytes.Buffer
	err := run(context.Background(), []string{"-version"}, &out)
	if err != nil {
		t.Fatalf("run gave error %v", err)
	}
	if out.String() != "notes dev\n" {
		t.Errorf("run printed %q, want \"notes dev\\n\"", out.String())
	}
}

func TestBadSettings(t *testing.T) {
	broken := filepath.Join(t.TempDir(), "broken.json")
	err := os.WriteFile(broken, []byte("{not json"), 0644)
	if err != nil {
		t.Fatal(err)
	}

	tests := [][]string{
		{"-log-format", "xml"},
		{"-log-level", "loud"},
		{"-file", broken},
	}
	for _, args := range tests {
		var out bytes.Buffer
		err := run(context.Background(), args, &out)
		if err == nil {
			t.Errorf("run(%q) gave no error", args)
		}
	}
}
