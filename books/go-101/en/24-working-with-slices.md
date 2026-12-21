# 24. Working with slices

You have built slices by hand and walked them with `range`. Go's standard
library also has the **`slices`** package, with functions for the common jobs:
sorting, reversing, searching. Learn these and you rarely need to write the loop
yourself.

Add `"slices"` to your imports. This package needs Go 1.21 or newer, which the
setup in Chapter 6 gives you. Most of the tools in this chapter are also in
`exercises/24/02-slice-tools.go`.

## Sorting a slice: `slices.Sort`

`slices.Sort` reorders the slice **in place**. It changes the original, and it
returns nothing:

```go
scores := []int{30, 12, 7, 24}
slices.Sort(scores)
fmt.Println(scores) // [7 12 24 30]
```

It sorts text alphabetically too:

```go
names := []string{"Cara", "Ada", "Ben"}
slices.Sort(names)
fmt.Println(names) // [Ada Ben Cara]
```

Because it returns nothing, there is no value to assign:

```go
scores := []int{30, 12, 7, 24}
sorted := slices.Sort(scores)
fmt.Println(sorted)
```

Output:

    slices.Sort(scores) (no value) used as value

To keep the original order, sort a copy. This is the `make` and `copy` from
Chapter 22:

```go
scores := []int{30, 12, 7, 24}

ascending := make([]int, len(scores))
copy(ascending, scores)
slices.Sort(ascending)

fmt.Println(ascending) // [7 12 24 30]
fmt.Println(scores)    // [30 12 7 24]
```

### Sorting your own way

For highest to lowest, sort first, then reverse:

```go
scores := []int{30, 12, 7, 24}
slices.Sort(scores)
slices.Reverse(scores)
fmt.Println(scores) // [30 24 12 7]
```

To sort by something else, write a function that compares two items and pass it
to `slices.SortFunc`. The function returns a negative number if `a` goes first,
a positive number if `b` goes first, and `0` if they are equal. Here is sorting
by length:

```go
func byLength(a string, b string) int {
	return len(a) - len(b)
}

func main() {
	words := []string{"banana", "fig", "apple", "kiwi"}
	slices.SortFunc(words, byLength)
	fmt.Println(words) // [fig kiwi apple banana]
}
```

Notice `byLength` has no `()` in that call. You are handing the function itself
to `slices.SortFunc`, which calls it as often as it needs to.

::: try-this
Open `exercises/24/01-sort.go`. A slice of numbers is provided. Sort it from
lowest to highest and print it, then sort it from highest to lowest and print it
again.
:::

## Reversing a slice: `slices.Reverse`

`slices.Reverse` flips the slice in place:

```go
items := []string{"a", "b", "c"}
slices.Reverse(items)
fmt.Println(items) // [c b a]
```

To get a reversed copy without changing the original, copy first:

```go
items := []string{"a", "b", "c"}

flipped := make([]string, len(items))
copy(flipped, items)
slices.Reverse(flipped)

fmt.Println(flipped) // [c b a]
fmt.Println(items)   // [a b c]
```

## Joining a slice into text

`strings.Join`, from the `strings` package, glues every item into one string,
with the separator between each. The slice comes first, and the items must be
strings:

```go
fruits := []string{"apple", "banana", "cherry"}
fmt.Println(strings.Join(fruits, ", "))  // apple, banana, cherry
fmt.Println(strings.Join(fruits, " - ")) // apple - banana - cherry
fmt.Println(strings.Join(fruits, ""))    // applebananacherry
```

For a slice of numbers, turn them into text first, with the loop and
`strconv.Itoa`:

```go
scores := []int{7, 12, 24, 30}

parts := []string{}
for _, score := range scores {
	parts = append(parts, strconv.Itoa(score))
}
fmt.Println(strings.Join(parts, " ")) // 7 12 24 30
```

Passing the numbers directly does not compile.

Output:

    cannot use scores (variable of type []int) as []string value in argument to strings.Join

## Copying a slice: `copy`

`copy` needs a slice to copy into, of the right length. `make` gives you one:

```go
original := []int{1, 2, 3}

duplicate := make([]int, len(original))
copy(duplicate, original)
duplicate[0] = 99

fmt.Println(original)  // [1 2 3]
fmt.Println(duplicate) // [99 2 3]
```

Without `copy`, assigning a slice to another variable gives you a second name
for the same items, as Chapter 22 showed. `copy` fills only as many items as
fit, so if the new slice is shorter, the rest are left out.

## Searching: `slices.Index` and `slices.Contains`

`slices.Index` gives the position of the first match, or `-1` if there is none.
It is the same answer `strings.Index` gives in Chapter 14:

```go
fruits := []string{"apple", "banana", "cherry", "banana"}
fmt.Println(slices.Index(fruits, "banana")) // 1
fmt.Println(slices.Index(fruits, "grape"))  // -1
```

`slices.Contains` gives `true` or `false`, for when you do not need the
position:

```go
fruits := []string{"apple", "banana", "cherry", "banana"}

if slices.Contains(fruits, "grape") {
	fmt.Println("found")
} else {
	fmt.Println("not found")
}
```

The package has no function that counts matches, but it is a short function to
write yourself, using the count pattern from Chapter 20:

```go
func countOf(items []string, value string) int {
	count := 0
	for _, item := range items {
		if item == value {
			count++
		}
	}
	return count
}

func main() {
	fruits := []string{"apple", "banana", "cherry", "banana"}
	fmt.Println(countOf(fruits, "banana")) // 2
	fmt.Println(countOf(fruits, "grape"))  // 0
}
```

## Removing an item by value

Now you can find an item and remove it, with the slicing from Chapter 22:

```go
fruits := []string{"apple", "banana", "cherry"}

i := slices.Index(fruits, "banana")
if i != -1 {
	fruits = append(fruits[:i], fruits[i+1:]...)
}
fmt.Println(fruits) // [apple cherry]

i = slices.Index(fruits, "grape")
if i != -1 {
	fruits = append(fruits[:i], fruits[i+1:]...)
}
fmt.Println(fruits) // [apple cherry]
```

The `if` matters. Without it, `slices.Index` gives `-1` for a missing item,
`fruits[:i]` is asked to stop at position `-1`, and the program crashes.

Output:

    panic: runtime error: slice bounds out of range [:-1]

The package also has `slices.Insert`, which adds items at any position, and
`slices.Delete`, which removes a range of positions. Both give back the new
slice, so keep the result, as with `append`:

```go
fruits := []string{"apple", "cherry"}

fruits = slices.Insert(fruits, 1, "banana")
fmt.Println(fruits) // [apple banana cherry]

fruits = slices.Delete(fruits, 0, 1)
fmt.Println(fruits) // [banana cherry]
```

`slices.Delete(fruits, 0, 1)` removes the positions from `0` up to, but not
including, `1`, the same rule as `fruits[0:1]`.

## Building a new slice with a loop

To make a new slice from an old one, start with an empty slice and `append` in a
`range` loop:

```go
nums := []int{1, 2, 3, 4, 5}

doubled := []int{}
for _, n := range nums {
	doubled = append(doubled, n*2)
}
fmt.Println(doubled) // [2 4 6 8 10]
```

Add an `if` to keep only some of the items:

```go
nums := []int{1, 2, 3, 4, 5}

evens := []int{}
for _, n := range nums {
	if n%2 == 0 {
		evens = append(evens, n)
	}
}
fmt.Println(evens) // [2 4]
```

Most Go code you read does exactly this. It takes a few lines, but each one is
plain.

## Homework

Homework files are in `exercises/24/homework/`. Each one runs as it is and
prints a placeholder line, and its top comment lists the imports you need.

::: homework
### Problem 1 — Shopping line

Open `exercises/24/homework/01-shopping-line.go`. A slice of item names is
provided. Print it as one line separated by commas, using `strings.Join`.

### Problem 2 — High to low

Open `exercises/24/homework/02-high-to-low.go`. A slice of numbers is provided.
Sort it highest to lowest, then print it on one line with `strings.Join`.

### Problem 3 — Leaderboard

Open `exercises/24/homework/03-leaderboard.go`. A jumbled slice of player names
is provided. Sort them alphabetically and print a numbered leaderboard, one per
line (`1. Ada`, `2. Ben`, and so on).

### Challenge — Top three

Open `exercises/24/homework/04-top-three.go`. A slice of scores is provided.
Sort it highest first, then print only the top three on one line separated by
spaces. Use `slices.Sort`, `slices.Reverse` and `strings.Join`, plus slicing to
take just the first three.
:::

Stuck or finished? Open the [homework solutions
page](24-working-with-slices-solutions.html).
