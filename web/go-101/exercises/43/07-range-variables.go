// Chapter 43 example: variables in range, for the index and the item.
// Run with: go run exercises/43/07-range-variables.go

package main

import (
	"fmt"
	"html/template"
	"os"
)

type task struct {
	Name string
}

const tasksText = `<ul>
{{range $i, $task := .}}<li>{{$i}}: {{$task.Name}}
<form action="/delete/{{$i}}" method="post"><button type="submit">Delete</button></form></li>
{{end}}</ul>
`

var tasksTemplate = template.Must(template.New("tasks").Parse(tasksText))

func main() {
	tasks := []task{
		{Name: "Buy milk"},
		{Name: "Call Grandma"},
		{Name: "Water the plants"},
	}

	// os.Stdout is a writer too, so the page goes to the terminal.
	err := tasksTemplate.Execute(os.Stdout, tasks)
	if err != nil {
		fmt.Println("Template error:", err)
	}
}
