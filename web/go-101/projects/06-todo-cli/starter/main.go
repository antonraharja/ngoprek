// To-do Tool -- main (starter). This file is finished: the TODOs are in
// tasks/tasks.go.
//
// Run from this folder:
//   cd projects/06-todo-cli/starter
//   go run . add "buy milk"
//   go run . list
//
// Or build it once, and run the program file:
//   go build -o todo.exe   then   .\todo.exe list   (Windows)
//   go build -o todo       then   ./todo list       (Ubuntu)

package main

import (
	"errors"
	"flag"
	"fmt"
	"os"
	"strconv"
	"time"

	"todoapp/tasks"
)

const usage = `Usage: todo [-file NAME] COMMAND

Commands:
  add "TEXT"     add a task
  list [-all]    show the tasks not done yet (-all: every task)
  done N         mark task N as done
  remove N       remove task N

Flags:`

// usageError is a mistake in how the tool was run, such as an unknown
// command. main ends with exit code 2 for it, and 1 for any other problem.
type usageError struct {
	problem string
}

func (e usageError) Error() string {
	return e.problem
}

func main() {
	err := run()
	if err == nil {
		return
	}

	fmt.Fprintln(os.Stderr, "todo:", err)
	var wrongUsage usageError
	if errors.As(err, &wrongUsage) {
		os.Exit(2)
	}
	os.Exit(1)
}

// run does the work. Every problem comes back as an error, and main prints it.
func run() error {
	file := flag.String("file", "todo.txt", "the file that holds the tasks")
	flag.Usage = func() {
		fmt.Fprintln(os.Stderr, usage)
		flag.PrintDefaults()
	}
	flag.Parse()

	args := flag.Args()
	if len(args) == 0 {
		flag.Usage()
		return usageError{"no command given"}
	}
	command := args[0]
	rest := args[1:]

	list, err := tasks.Load(*file)
	if err != nil {
		return err
	}

	switch command {
	case "add":
		return add(list, *file, rest)
	case "list":
		return show(list, rest)
	case "done":
		return done(list, *file, rest)
	case "remove":
		return remove(list, *file, rest)
	default:
		return usageError{fmt.Sprintf("unknown command %q (try add, list, done or remove)", command)}
	}
}

func add(list *tasks.List, file string, args []string) error {
	if len(args) != 1 {
		return usageError{`add needs the task text in quotes, as in: todo add "buy milk"`}
	}

	n, err := list.Add(args[0], time.Now())
	if err != nil {
		return err
	}
	err = list.Save(file)
	if err != nil {
		return err
	}

	fmt.Printf("Added task %d: %s\n", n, list.Tasks()[n-1].Text)
	return nil
}

func show(list *tasks.List, args []string) error {
	flags := flag.NewFlagSet("list", flag.ExitOnError)
	all := flags.Bool("all", false, "show the done tasks too")
	flags.Parse(args)

	now := time.Now()
	shown := 0
	for i, task := range list.Tasks() {
		if task.Done && !*all {
			continue
		}

		box := "[ ]"
		if task.Done {
			box = "[x]"
		}
		fmt.Printf("%3d. %s %s (%s)\n", i+1, box, task.Text, tasks.Age(task.Created, now))
		shown++
	}

	if shown == 0 {
		fmt.Println("Nothing to do.")
	}
	return nil
}

func done(list *tasks.List, file string, args []string) error {
	n, err := taskNumber("done", args)
	if err != nil {
		return err
	}

	task, err := list.Done(n)
	if err != nil {
		return err
	}
	err = list.Save(file)
	if err != nil {
		return err
	}

	fmt.Printf("Done: %s\n", task.Text)
	return nil
}

func remove(list *tasks.List, file string, args []string) error {
	n, err := taskNumber("remove", args)
	if err != nil {
		return err
	}

	task, err := list.Remove(n)
	if err != nil {
		return err
	}
	err = list.Save(file)
	if err != nil {
		return err
	}

	fmt.Printf("Removed: %s\n", task.Text)
	return nil
}

// taskNumber reads the one argument of done and remove.
func taskNumber(command string, args []string) (int, error) {
	if len(args) != 1 {
		return 0, usageError{fmt.Sprintf("%s needs one task number, as in: todo %s 2", command, command)}
	}

	n, err := strconv.Atoi(args[0])
	if err != nil {
		return 0, usageError{fmt.Sprintf("%q is not a task number", args[0])}
	}
	return n, nil
}
