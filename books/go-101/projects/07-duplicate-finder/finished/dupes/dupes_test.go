package dupes

import (
	"context"
	"errors"
	"os"
	"path/filepath"
	"slices"
	"testing"
)

// writeFile makes a file under dir, with any folders it needs, and stops the
// test if that fails.
func writeFile(t *testing.T, dir string, name string, content string) string {
	t.Helper()
	path := filepath.Join(dir, name)
	err := os.MkdirAll(filepath.Dir(path), 0755)
	if err != nil {
		t.Fatal(err)
	}
	err = os.WriteFile(path, []byte(content), 0644)
	if err != nil {
		t.Fatal(err)
	}
	return path
}

func TestFindGroupsIdenticalFiles(t *testing.T) {
	dir := t.TempDir()
	a := writeFile(t, dir, "a.txt", "hello")
	b := writeFile(t, dir, "sub/b.txt", "hello")
	writeFile(t, dir, "c.txt", "world")   // same size, different content
	writeFile(t, dir, "d.txt", "goodbye") // a size no other file has
	writeFile(t, dir, "e.txt", "")        // empty files are left out
	writeFile(t, dir, "sub/f.txt", "")

	report, err := Find(context.Background(), dir, 2)
	if err != nil {
		t.Fatalf("Find returned an error: %v", err)
	}

	if report.Files != 4 {
		t.Errorf("Files = %d, want 4", report.Files)
	}
	if report.Hashed != 3 {
		t.Errorf("Hashed = %d, want 3", report.Hashed)
	}
	if len(report.Groups) != 1 {
		t.Fatalf("got %d groups, want 1: %v", len(report.Groups), report.Groups)
	}

	g := report.Groups[0]
	if g.Size != 5 {
		t.Errorf("Size = %d, want 5", g.Size)
	}
	want := []string{a, b}
	if !slices.Equal(g.Paths, want) {
		t.Errorf("Paths = %v, want %v", g.Paths, want)
	}
	if g.Wasted() != 5 {
		t.Errorf("Wasted() = %d, want 5", g.Wasted())
	}
}

func TestFindNoDuplicates(t *testing.T) {
	dir := t.TempDir()
	writeFile(t, dir, "a.txt", "one")
	writeFile(t, dir, "b.txt", "two")

	report, err := Find(context.Background(), dir, 4)
	if err != nil {
		t.Fatalf("Find returned an error: %v", err)
	}
	if len(report.Groups) != 0 {
		t.Errorf("got %d groups, want none: %v", len(report.Groups), report.Groups)
	}
}

func TestFindSortsByWastedSpace(t *testing.T) {
	dir := t.TempDir()
	writeFile(t, dir, "small1.txt", "ab")
	writeFile(t, dir, "small2.txt", "ab")
	writeFile(t, dir, "small3.txt", "ab")
	writeFile(t, dir, "big1.txt", "0123456789")
	writeFile(t, dir, "big2.txt", "0123456789")

	report, err := Find(context.Background(), dir, 3)
	if err != nil {
		t.Fatalf("Find returned an error: %v", err)
	}
	if len(report.Groups) != 2 {
		t.Fatalf("got %d groups, want 2", len(report.Groups))
	}
	if report.Groups[0].Wasted() != 10 || report.Groups[1].Wasted() != 4 {
		t.Errorf("wasted = %d then %d, want 10 then 4",
			report.Groups[0].Wasted(), report.Groups[1].Wasted())
	}
}

func TestFindMissingFolder(t *testing.T) {
	dir := filepath.Join(t.TempDir(), "no-such-folder")

	_, err := Find(context.Background(), dir, 4)
	if !errors.Is(err, os.ErrNotExist) {
		t.Errorf("err = %v, want an error that is os.ErrNotExist", err)
	}
}

func TestFindCancelled(t *testing.T) {
	dir := t.TempDir()
	writeFile(t, dir, "a.txt", "hello")
	writeFile(t, dir, "b.txt", "hello")

	ctx, cancel := context.WithCancel(context.Background())
	cancel() // cancelled before it starts

	_, err := Find(ctx, dir, 4)
	if !errors.Is(err, context.Canceled) {
		t.Errorf("err = %v, want context.Canceled", err)
	}
}

func TestFindBadWorkers(t *testing.T) {
	_, err := Find(context.Background(), t.TempDir(), 0)
	if err == nil {
		t.Error("Find with 0 workers gave no error")
	}
}

func TestHashFile(t *testing.T) {
	path := writeFile(t, t.TempDir(), "abc.txt", "abc")

	got, err := HashFile(path)
	if err != nil {
		t.Fatalf("HashFile returned an error: %v", err)
	}
	// The SHA-256 of "abc", a value that is published in the standard.
	want := "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
	if got != want {
		t.Errorf("HashFile = %s, want %s", got, want)
	}
}

func TestFormatSize(t *testing.T) {
	tests := []struct {
		n    int64
		want string
	}{
		{0, "0 bytes"},
		{1, "1 byte"},
		{512, "512 bytes"},
		{1023, "1023 bytes"},
		{1024, "1.0 KB"},
		{1536, "1.5 KB"},
		{5 * 1024 * 1024, "5.0 MB"},
		{3 * 1024 * 1024 * 1024, "3.0 GB"},
	}
	for _, tt := range tests {
		got := FormatSize(tt.n)
		if got != tt.want {
			t.Errorf("FormatSize(%d) = %q, want %q", tt.n, got, tt.want)
		}
	}
}
