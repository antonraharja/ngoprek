// Chapter 25 example: package greet, in its own folder.

package greet

import "fmt"

func Hello(name string) {
	fmt.Printf("Hello, %s!\n", name)
}

func Bye(name string) {
	fmt.Printf("Goodbye, %s.\n", name)
}
