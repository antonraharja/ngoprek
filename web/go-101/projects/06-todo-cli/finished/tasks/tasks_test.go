// Tests for package tasks. They are the same in the starter and the finished
// version: in the starter, they show what is left to write.

package tasks

import (
	"errors"
	"os"
	"path/filepath"
	"testing"
	"time"
)

// day makes a time on 2025-08-<d> at the given hour, in UTC.
func day(d int, hour int) time.Time {
	return time.Date(2025, time.August, d, hour, 0, 0, 0, time.UTC)
}

// sameTask compares two tasks. Times are compared with Equal, not ==, as
// Chapter 35 explains.
func sameTask(a Task, b Task) bool {
	return a.Text == b.Text && a.Done == b.Done && a.Created.Equal(b.Created)
}

func TestAdd(t *testing.T) {
	list := &List{}

	n, err := list.Add("  buy milk  ", day(17, 15))
	if err != nil {
		t.Fatalf("Add gave the error %v", err)
	}
	if n != 1 {
		t.Errorf("first Add returned number %d, want 1", n)
	}

	n, err = list.Add("call Arif", day(18, 9))
	if err != nil {
		t.Fatalf("Add gave the error %v", err)
	}
	if n != 2 {
		t.Errorf("second Add returned number %d, want 2", n)
	}

	got := list.Tasks()
	if len(got) != 2 {
		t.Fatalf("the list has %d tasks, want 2", len(got))
	}
	if got[0].Text != "buy milk" {
		t.Errorf("text = %q, want %q", got[0].Text, "buy milk")
	}
	if got[0].Done {
		t.Error("a new task is already done")
	}
	if !got[0].Created.Equal(day(17, 0)) {
		t.Errorf("created = %v, want midnight on Aug 17", got[0].Created)
	}
}

func TestAddBadText(t *testing.T) {
	list := &List{}

	_, err := list.Add("   ", day(17, 15))
	if !errors.Is(err, ErrEmptyText) {
		t.Errorf("Add of spaces: error = %v, want ErrEmptyText", err)
	}

	_, err = list.Add("one\ttwo", day(17, 15))
	if err == nil {
		t.Error("Add of a text with a tab gave no error")
	}

	if len(list.Tasks()) != 0 {
		t.Errorf("a bad Add changed the list")
	}
}

// threeTasks makes a list with three tasks, for the tests below.
func threeTasks(t *testing.T) *List {
	list := &List{}
	for _, text := range []string{"one", "two", "three"} {
		_, err := list.Add(text, day(17, 10))
		if err != nil {
			t.Fatalf("Add(%q): %v", text, err)
		}
	}
	return list
}

func TestDone(t *testing.T) {
	list := threeTasks(t)

	task, err := list.Done(2)
	if err != nil {
		t.Fatalf("Done(2) gave the error %v", err)
	}
	if task.Text != "two" {
		t.Errorf("Done(2) returned %q, want %q", task.Text, "two")
	}
	if !list.Tasks()[1].Done {
		t.Error("task 2 is not marked done")
	}

	_, err = list.Done(2)
	if err == nil {
		t.Error("Done(2) a second time gave no error")
	}
}

func TestRemove(t *testing.T) {
	list := threeTasks(t)

	task, err := list.Remove(1)
	if err != nil {
		t.Fatalf("Remove(1) gave the error %v", err)
	}
	if task.Text != "one" {
		t.Errorf("Remove(1) returned %q, want %q", task.Text, "one")
	}

	got := list.Tasks()
	if len(got) != 2 || got[0].Text != "two" || got[1].Text != "three" {
		t.Errorf("after Remove(1) the list is %v, want two and three", got)
	}
}

func TestBadNumbers(t *testing.T) {
	for _, n := range []int{0, -1, 4} {
		list := threeTasks(t)

		_, err := list.Done(n)
		if !errors.Is(err, ErrNoTask) {
			t.Errorf("Done(%d): error = %v, want ErrNoTask", n, err)
		}

		_, err = list.Remove(n)
		if !errors.Is(err, ErrNoTask) {
			t.Errorf("Remove(%d): error = %v, want ErrNoTask", n, err)
		}
	}
}

func TestAge(t *testing.T) {
	created := day(17, 0)

	tests := []struct {
		now  time.Time
		want string
	}{
		{day(17, 23), "today"},
		{day(18, 1), "yesterday"},
		{day(20, 12), "3 days ago"},
	}

	for _, tc := range tests {
		got := Age(created, tc.now)
		if got != tc.want {
			t.Errorf("Age on %s = %q, want %q", tc.now.Format("Jan 2 15:04"), got, tc.want)
		}
	}
}

func TestFormatAndParseLine(t *testing.T) {
	tests := []struct {
		task Task
		line string
	}{
		{Task{Text: "buy milk", Created: day(17, 0)}, "todo\t2025-08-17\tbuy milk"},
		{Task{Text: "call Arif", Done: true, Created: day(3, 0)}, "done\t2025-08-03\tcall Arif"},
	}

	for _, tc := range tests {
		line := formatLine(tc.task)
		if line != tc.line {
			t.Errorf("formatLine gave %q, want %q", line, tc.line)
		}

		task, err := parseLine(tc.line)
		if err != nil {
			t.Fatalf("parseLine(%q) gave the error %v", tc.line, err)
		}
		if !sameTask(task, tc.task) {
			t.Errorf("parseLine(%q) = %v, want %v", tc.line, task, tc.task)
		}
	}
}

func TestParseLineBad(t *testing.T) {
	bad := []string{
		"buy milk",
		"todo\t2025-08-17",
		"maybe\t2025-08-17\tbuy milk",
		"todo\t17-08-2025\tbuy milk",
		"todo\t2025-08-17\t   ",
	}

	for _, line := range bad {
		_, err := parseLine(line)
		if err == nil {
			t.Errorf("parseLine(%q) gave no error", line)
		}
	}
}

func TestSaveAndLoad(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "todo.txt")

	list := threeTasks(t)
	_, err := list.Done(3)
	if err != nil {
		t.Fatalf("Done(3): %v", err)
	}

	err = list.Save(filename)
	if err != nil {
		t.Fatalf("Save: %v", err)
	}

	loaded, err := Load(filename)
	if err != nil {
		t.Fatalf("Load: %v", err)
	}

	want := list.Tasks()
	got := loaded.Tasks()
	if len(got) != len(want) {
		t.Fatalf("loaded %d tasks, want %d", len(got), len(want))
	}
	for i := range want {
		if !sameTask(got[i], want[i]) {
			t.Errorf("task %d: loaded %v, want %v", i+1, got[i], want[i])
		}
	}
}

func TestLoadMissingFile(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "todo.txt")

	list, err := Load(filename)
	if err != nil {
		t.Fatalf("Load of a missing file gave the error %v", err)
	}
	if len(list.Tasks()) != 0 {
		t.Errorf("a missing file gave %d tasks, want 0", len(list.Tasks()))
	}
}

func TestLoadBadFile(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "todo.txt")
	text := "todo\t2025-08-17\tbuy milk\n\nmaybe\t2025-08-17\tcall Arif\n"
	err := os.WriteFile(filename, []byte(text), 0644)
	if err != nil {
		t.Fatalf("setting up: %v", err)
	}

	_, err = Load(filename)
	if err == nil {
		t.Fatal("Load of a bad file gave no error")
	}
	want := filename + " line 3: the state \"maybe\" is not todo or done"
	if err.Error() != want {
		t.Errorf("error = %q, want %q", err.Error(), want)
	}
}
