# 26. Structs and methods — Homework solutions

The `.go` solution files are in `exercises/26/homework/solutions/`.

## Problem 1 — Counter

**Problem.** A `counter` struct with `inc`, `get` and `reset` methods.

**How to think about it.** The struct holds the state in `count`. A value
receiver gets a copy, so `inc` and `reset` change their copy and return it.
`get` only reads, so it returns the int.

**Worked solution.**

```go
package main

import "fmt"

type counter struct {
	count int
}

func (c counter) inc() counter {
	c.count = c.count + 1
	return c
}

func (c counter) get() int {
	return c.count
}

func (c counter) reset() counter {
	c.count = 0
	return c
}

func main() {
	c := counter{}
	fmt.Println(c.get()) // 0

	c = c.inc()
	fmt.Println(c.get()) // 1

	c = c.inc()
	c = c.inc()
	fmt.Println(c.get()) // 3

	c = c.reset()
	fmt.Println(c.get()) // 0
}
```

**Common mistakes.**

- Writing `c.inc()` on a line by itself. It compiles, and `c` does not change.
  Assign the result: `c = c.inc()`.
- Leaving out the receiver. Go then stops with
  `c.inc undefined (type counter has no field or method inc)`.
- Writing `c.get` with no parentheses inside `fmt.Println`. It compiles, and
  `go vet` warns about it, but it prints an address and not the count.

## Problem 2 — Dog with bark

**Problem.** Two `dog` values with their own names, each calling its own
`bark()`.

**How to think about it.** Each literal makes a separate value with its own
`name`. The same method code runs for both, and the receiver is a different dog
each time. `bark` changes nothing, so it returns nothing.

**Worked solution.**

```go
package main

import "fmt"

type dog struct {
	name string
}

func (d dog) bark() {
	fmt.Printf("%s: Woof!\n", d.name)
}

func main() {
	rex := dog{name: "Rex"}
	lassie := dog{name: "Lassie"}

	rex.bark()    // Rex: Woof!
	lassie.bark() // Lassie: Woof!
}
```

**Common mistakes.**

- Using a variable `name` outside the functions instead of `d.name`. Both dogs
  would then print the same name.

## Problem 3 — Calculator

**Problem.** A `calc` struct with arithmetic methods that update a value.

**How to think about it.** The three arithmetic methods have the same shape:
change the copy, return it. The name `total` keeps the variable from looking
like the type.

**Worked solution.**

```go
package main

import "fmt"

type calc struct {
	value int
}

func (c calc) add(n int) calc {
	c.value = c.value + n
	return c
}

func (c calc) sub(n int) calc {
	c.value = c.value - n
	return c
}

func (c calc) mul(n int) calc {
	c.value = c.value * n
	return c
}

func (c calc) show() {
	fmt.Printf("Value: %d\n", c.value)
}

func main() {
	total := calc{}

	total = total.add(10)
	total.show() // Value: 10

	total = total.mul(3)
	total.show() // Value: 30

	total = total.sub(5)
	total.show() // Value: 25
}
```

Each method returns a `calc`, so calls can also follow one another on one line:
`total = total.add(10).mul(3)` gives `30`.

**Common mistakes.**

- Forgetting `return c` in a method that promises a `calc`. Go stops with
  `missing return`.
- Naming the variable `calc` too. The variable then hides the type for the rest
  of the function, so a second `calc{}` stops with
  `calc (variable of type calc) is not a type`.

## Challenge — Stack

**Problem.** A stack of strings with `push`, `pop`, `peek` and `size`.

**How to think about it.** The top is the end of the slice. `append` adds there,
and `s.items[:last]` drops it. `pop` has two things to give back, the shorter
stack and the item, so it returns two values, as Chapter 21 showed.

**Worked solution.**

```go
package main

import "fmt"

type stack struct {
	items []string
}

func (s stack) push(v string) stack {
	s.items = append(s.items, v)
	return s
}

func (s stack) pop() (stack, string) {
	last := len(s.items) - 1
	top := s.items[last]
	s.items = s.items[:last]
	return s, top
}

func (s stack) peek() (string, bool) {
	if len(s.items) == 0 {
		return "", false
	}
	return s.items[len(s.items)-1], true
}

func (s stack) size() int {
	return len(s.items)
}

func main() {
	s := stack{}
	s = s.push("a")
	s = s.push("b")
	s = s.push("c")

	fmt.Println(s.size()) // 3

	top, ok := s.peek()
	fmt.Println(top, ok) // c true

	s, top = s.pop()
	fmt.Println(top) // c

	s, top = s.pop()
	fmt.Println(top) // b

	fmt.Println(s.size()) // 1
}
```

Output:

    3
    c true
    c
    b
    1

**Common mistakes.**

- Not guarding `peek`. On an empty stack, `s.items[len(s.items)-1]` crashes with
  `panic: runtime error: index out of range [-1]`.
- Calling this `pop` on an empty stack, which crashes in the same way.
  Chapter 30 designs a stack that refuses safely.
- Taking the item from the front with `s.items[0]`. That makes a queue, where
  the first item in is the first out.

## Done?

You can group data in a struct and give it methods. Assigning back after every
change is clumsy, though. The next chapter, **Pointers**, lets a method change
the original.
