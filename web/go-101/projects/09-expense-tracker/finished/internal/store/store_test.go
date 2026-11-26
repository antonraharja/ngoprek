package store

import (
	"errors"
	"os"
	"path/filepath"
	"testing"

	"expenses/internal/expense"
)

func lunch() expense.Expense {
	return expense.Expense{Date: "2026-11-03", Category: "food", Note: "lunch", Cents: 1250}
}

func TestOpenMissingFile(t *testing.T) {
	s, err := Open(filepath.Join(t.TempDir(), "expenses.json"))
	if err != nil {
		t.Fatalf("Open gave error %v", err)
	}
	if len(s.List()) != 0 {
		t.Errorf("a new store should be empty")
	}
}

func TestOpenBrokenFile(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "expenses.json")
	err := os.WriteFile(filename, []byte("{not json"), 0644)
	if err != nil {
		t.Fatal(err)
	}
	_, err = Open(filename)
	if err == nil {
		t.Errorf("Open of a broken file gave no error")
	}
}

func TestAddGivesIDsAndSaves(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "expenses.json")
	s, err := Open(filename)
	if err != nil {
		t.Fatal(err)
	}

	first, err := s.Add(lunch())
	if err != nil {
		t.Fatalf("Add gave error %v", err)
	}
	second, err := s.Add(lunch())
	if err != nil {
		t.Fatalf("Add gave error %v", err)
	}
	if first.ID != 1 || second.ID != 2 {
		t.Errorf("IDs are %d and %d, want 1 and 2", first.ID, second.ID)
	}

	// A second store reading the same file must see both.
	again, err := Open(filename)
	if err != nil {
		t.Fatalf("Open after Add gave error %v", err)
	}
	if len(again.List()) != 2 {
		t.Errorf("after reopening, the store has %d expenses, want 2", len(again.List()))
	}
}

func TestListSortsByDate(t *testing.T) {
	s, err := Open(filepath.Join(t.TempDir(), "expenses.json"))
	if err != nil {
		t.Fatal(err)
	}
	for _, date := range []string{"2026-11-05", "2026-11-01", "2026-11-03"} {
		e := lunch()
		e.Date = date
		_, err := s.Add(e)
		if err != nil {
			t.Fatal(err)
		}
	}

	list := s.List()
	if list[0].Date != "2026-11-01" || list[1].Date != "2026-11-03" || list[2].Date != "2026-11-05" {
		t.Errorf("List is not sorted by date: %v", list)
	}
}

func TestGetAndDelete(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "expenses.json")
	s, err := Open(filename)
	if err != nil {
		t.Fatal(err)
	}
	added, err := s.Add(lunch())
	if err != nil {
		t.Fatal(err)
	}

	got, err := s.Get(added.ID)
	if err != nil || got != added {
		t.Errorf("Get(%d) = %+v, %v; want %+v, nil", added.ID, got, err, added)
	}

	err = s.Delete(added.ID)
	if err != nil {
		t.Fatalf("Delete gave error %v", err)
	}
	_, err = s.Get(added.ID)
	if !errors.Is(err, ErrNotFound) {
		t.Errorf("Get after Delete gave %v, want ErrNotFound", err)
	}
	err = s.Delete(added.ID)
	if !errors.Is(err, ErrNotFound) {
		t.Errorf("a second Delete gave %v, want ErrNotFound", err)
	}

	// IDs are never used twice, even after a restart.
	again, err := Open(filename)
	if err != nil {
		t.Fatal(err)
	}
	next, err := again.Add(lunch())
	if err != nil {
		t.Fatal(err)
	}
	if next.ID != 2 {
		t.Errorf("the next ID after a delete is %d, want 2", next.ID)
	}
}

func TestListReturnsACopy(t *testing.T) {
	s, err := Open(filepath.Join(t.TempDir(), "expenses.json"))
	if err != nil {
		t.Fatal(err)
	}
	_, err = s.Add(lunch())
	if err != nil {
		t.Fatal(err)
	}

	list := s.List()
	list[0].Note = "changed"
	if s.List()[0].Note != "lunch" {
		t.Errorf("changing the slice from List changed the store")
	}
}
