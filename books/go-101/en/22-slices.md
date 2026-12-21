# 22. Slices

A **slice** holds an ordered sequence of values, and it can grow and shrink. You
met one in Chapter 14, when `strings.Fields` and `strings.Split` gave you back a
list of words. It is not the same thing as slicing a string in Chapter 12, which
gives you a shorter string, although slices use the same `[start:stop]`
brackets, as you will see below. This chapter shows how to make them, change
them and walk through them.

## Creating a slice

A slice literal is the type, `[]string`, followed by the values in curly braces:

```go
fruits := []string{"apple", "banana", "cherry"}
fmt.Println(fruits[0]) // apple
fmt.Println(fruits[1]) // banana
fmt.Println(fruits[2]) // cherry
```

Read `[]string` as "a slice of strings". The `[]` comes first, then the type of
each item. All the items in a slice have that one type, so mixing them does not
compile:

```go
mixed := []int{1, "two", 3}
fmt.Println(mixed)
```

Output:

    cannot use "two" (untyped string constant) as int value in array or slice literal

**Important: slices count from 0.** The first item is at position `0`, not `1`,
which you already know from strings in Chapter 12. It trips up nearly every
beginner at least once.

- `fruits[0]` is `"apple"`, the first item.
- `fruits[1]` is `"banana"`, the second item.
- `fruits[2]` is `"cherry"`, the third item.

Use the same notation to change an item, and `fmt.Println` to see a whole slice:

```go
fruits := []string{"apple", "banana", "cherry"}
fruits[1] = "blueberry"
fmt.Println(fruits) // [apple blueberry cherry]
```

A slice with three items has the valid positions `0`, `1` and `2`. Position `3`
does not exist, and asking for it crashes the program while it runs:

```go
fruits := []string{"apple", "banana", "cherry"}
position := 3
fmt.Println(fruits[position])
```

Output:

    panic: runtime error: index out of range [3] with length 3

This is the same kind of crash as in Chapters 12 and 17: the program compiled,
then stopped.

## Length with `len`

`len` gives the number of items, as it did for strings:

```go
fruits := []string{"apple", "banana", "cherry"}
fmt.Println(len(fruits))           // 3
fmt.Println(fruits[len(fruits)-1]) // cherry
```

The last valid position is always `len(fruits)-1`. Go has no negative positions,
so that is how you reach the last item. `fruits[-1]` does not compile.

Output:

    invalid argument: index -1 (constant of type int) must not be negative

A slice can also be empty. Writing `[]string{}` makes one, and you will start
from it often:

```go
empty := []string{}
fmt.Println(len(empty)) // 0
fmt.Println(empty)      // []
```

## Looping over a slice

Chapter 18 used `range` to count. It also walks through a slice, one item at a
time.

### Values only

`range` gives you two things in each round, the position and the value. When you
only want the value, put `_` in place of the position:

```go
for _, fruit := range fruits {
	fmt.Println(fruit)
}
```

Output:

    apple
    banana
    cherry

The loop stops by itself after the last item, and on an empty slice its body
never runs. You cannot simply leave the position unused, because every variable
you declare must be used:

```go
for i, fruit := range fruits {
	fmt.Println(fruit)
}
```

Output:

    declared and not used: i

### Position and value together

When you also need the position, give it a name. It starts at `0`:

```go
for i, fruit := range fruits {
	fmt.Println(i, fruit)
}
```

Output:

    0 apple
    1 banana
    2 cherry

For numbers that start at 1, such as a numbered list for the user, add 1 when
you print:

```go
for i, fruit := range fruits {
	fmt.Printf("%d. %s\n", i+1, fruit)
}
```

Output:

    1. apple
    2. banana
    3. cherry

If you want only the position, write `for i := range fruits`.

::: warn
The value variable holds a copy of the item. Changing it does not change the
slice. To change the items, use the position:

```go
scores := []int{1, 2, 3}

for _, score := range scores {
	score = score * 10
	fmt.Println(score)
}
fmt.Println(scores)

for i := range scores {
	scores[i] = scores[i] * 10
}
fmt.Println(scores)
```

Output:

    10
    20
    30
    [1 2 3]
    [10 20 30]
:::

::: try-this
Open `exercises/22/01-slice-loop.go`. Add a fourth fruit and run it again. Both
`len(fruits)` and the loop adjust without any other change.
:::

### Slices from text

Now the slices from Chapter 14 are useful. `strings.Fields` splits on spaces of
any length, and `strings.Split` splits on the text you give it:

```go
words := strings.Fields("go north   now")
fmt.Println(len(words)) // 3
for _, word := range words {
	fmt.Println(word)
}

parts := strings.Split("red,green,blue", ",")
for i, part := range parts {
	fmt.Println(i, part)
}
```

This is `exercises/22/05-from-text.go`.

Output:

    3
    go
    north
    now
    0 red
    1 green
    2 blue

## Adding and removing items

A slice does not grow when you assign past its end. Try it in
`exercises/22/04-past-the-end.go`, which assigns to `fruits[3]` on a slice of
three items. It compiles, then crashes.

Output:

    3
    panic: runtime error: index out of range [3] with length 3

To add to the end, use `append`. It takes the slice and the new value, and gives
back the longer slice. **You must keep the result**, usually by assigning it
back to the same variable:

```go
fruits := []string{"apple", "banana"}

fruits = append(fruits, "cherry")
fmt.Println(fruits[len(fruits)-1]) // cherry
fmt.Println(len(fruits))           // 3
```

Leaving out the assignment does not compile:

```go
fruits := []string{"apple", "banana"}
append(fruits, "cherry")
fmt.Println(fruits)
```

Output:

    append(fruits, "cherry") (value of type []string) is not used

Assigning the result to a different variable does compile, and here the
original stays as it was:

```go
fruits := []string{"apple", "banana"}
more := append(fruits, "cherry")
fmt.Println(fruits) // [apple banana]
fmt.Println(more)   // [apple banana cherry]
```

That is not always so. "Length and capacity" below shows when two such variables
end up sharing items. The safe habit is to assign the result of `append` back to
the same variable.

Adding at the front takes one more step. Make a new one-item slice, and append
the old slice to it. `...` after a slice passes its items one by one, as if you
had typed them:

```go
fruits := []string{"apple", "banana", "cherry"}

fruits = append([]string{"apricot"}, fruits...)
fmt.Println(fruits[0]) // apricot
fmt.Println(fruits[1]) // apple
```

To remove items at the ends, use the slicing from Chapter 12. It works on slices
the same way it does on strings, and again you assign the result back:

```go
fruits := []string{"apricot", "apple", "banana", "cherry"}

fruits = fruits[:len(fruits)-1]
fmt.Println(fruits) // [apricot apple banana]

fruits = fruits[1:]
fmt.Println(fruits) // [apple banana]
```

To remove from the middle, keep the part before the item and add the part after
it:

```go
fruits := []string{"apple", "banana", "cherry", "date"}

i := 1
fruits = append(fruits[:i], fruits[i+1:]...)
fmt.Println(fruits) // [apple cherry date]
```

This looks strange at first, so read it in pieces. `fruits[:i]` is everything
before position `i`. `fruits[i+1:]` is everything after it. `append` joins the
two, leaving out position `i`. These examples are in
`exercises/22/02-insert-remove.go`.

::: warn
Do not set an item to `""` to "remove" it, as in `fruits[1] = ""`. That replaces
the value but keeps the position, leaving a hole in your slice. `len` still
counts it.
:::

## Slices share their items

Slices behave differently from numbers and strings in one important way:
assigning a slice to another variable does **not** make a copy of the items.

```go
a := []int{1, 2, 3}
b := a
b[0] = 99
fmt.Println(a[0]) // 99
```

Both `a` and `b` name the same items. The picture shows the two variables
leading to one row of items:

<div class="flowchart"><svg class="fc" width="400" height="130" viewBox="0 0 400 130" role="img" aria-label="Variables a and b both lead to the same three items 99, 2, 3" xmlns="http://www.w3.org/2000/svg"><defs><marker id="dg22-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path class="fc-arrowhead" d="M0,0 L10,5 L0,10 z"/></marker></defs><rect class="fc-term" x="20" y="16" width="64" height="36" rx="6"/><text class="fc-text" x="52" y="34" text-anchor="middle" dominant-baseline="middle">a</text><rect class="fc-term" x="20" y="78" width="64" height="36" rx="6"/><text class="fc-text" x="52" y="96" text-anchor="middle" dominant-baseline="middle">b</text><rect class="fc-action" x="200" y="47" width="60" height="36" rx="6"/><text class="fc-text" x="230" y="65" text-anchor="middle" dominant-baseline="middle">99</text><rect class="fc-action" x="260" y="47" width="60" height="36" rx="6"/><text class="fc-text" x="290" y="65" text-anchor="middle" dominant-baseline="middle">2</text><rect class="fc-action" x="320" y="47" width="60" height="36" rx="6"/><text class="fc-text" x="350" y="65" text-anchor="middle" dominant-baseline="middle">3</text><line class="fc-edge" x1="84" y1="34" x2="198" y2="58" marker-end="url(#dg22-arrow)"/><line class="fc-edge" x1="84" y1="96" x2="198" y2="72" marker-end="url(#dg22-arrow)"/></svg></div>

For a real copy, make a new slice of the
right length with `make`, then fill it with `copy`:

```go
a := []int{99, 2, 3}

c := make([]int, len(a))
copy(c, a)
c[0] = 0
fmt.Println(a[0]) // 99
fmt.Println(c[0]) // 0
```

`make([]int, len(a))` makes a slice of that many zeros. `copy` then copies the
items from its second argument into its first.

The same sharing happens when you pass a slice to a function. A function that
changes the items changes them for the caller too. An int parameter does not
behave like this, as Chapter 21 said:

```go
func doubleAll(numbers []int) {
	for i := range numbers {
		numbers[i] = numbers[i] * 2
	}
}

func main() {
	scores := []int{10, 20}
	doubleAll(scores)
	fmt.Println(scores) // [20 40]
}
```

Adding to the slice is different. The function's `append` gives a longer slice
to the function's own variable, and the caller never sees it. So a function that
grows a slice must return the result, and the caller must keep it, exactly like
`append` itself:

```go
func addBonusWrong(numbers []int) {
	numbers = append(numbers, 100)
}

func addBonus(numbers []int) []int {
	return append(numbers, 100)
}

func main() {
	scores := []int{20, 40}

	addBonusWrong(scores)
	fmt.Println(scores) // [20 40]

	scores = addBonus(scores)
	fmt.Println(scores) // [20 40 100]
}
```

One more effect is worth knowing. Removing from the middle moves items within
the shared storage, so another variable sharing them sees the items move:

```go
fruits := []string{"apple", "banana", "cherry"}
other := fruits

fruits = append(fruits[:1], fruits[2:]...)
fmt.Println(fruits) // [apple cherry]
fmt.Println(other)  // [apple cherry cherry]
```

If you need the old version afterwards, make a copy first. These examples are in
`exercises/22/03-sharing.go`.

## Length and capacity

A slice keeps its items in a row of storage. That row can be longer than the
slice. `len` gives the number of items the slice uses, and `cap`, its
**capacity**, gives how many fit in the row before Go needs a new one. The
places between the two are spare room.

A slice literal has no spare room. Cutting the last item off leaves some:

```go
fruits := []string{"apple", "banana", "cherry"}
fmt.Println(len(fruits), cap(fruits)) // 3 3

fruits = fruits[:2]
fmt.Println(len(fruits), cap(fruits)) // 2 3
```

`append` uses spare room when there is some. It writes the new item into the
same row, and the result shares its items with the slice you started from. When
there is no spare room, `append` makes a new, longer row, copies the items over,
and the result shares nothing. That is why `more` in "Adding and removing items"
left `fruits` alone: the literal had no spare room.

::: warn
Two `append`s from the same slice can write into the same place:

```go
fruits := []string{"apple", "banana", "cherry"}
fruits = fruits[:2]

more := append(fruits, "kiwi")
other := append(fruits, "lime")
fmt.Println(more)  // [apple banana lime]
fmt.Println(other) // [apple banana lime]
```

Both used the one spare place, and `"lime"` replaced `"kiwi"`. Always assign
the result of `append` back to the same variable, as in
`fruits = append(fruits, "kiwi")`. Then there is only one slice, and nothing
else to overwrite.
:::

When a row is full, Go picks the size of the new one, so `cap` can jump by
more than one. You rarely need to look at `cap` yourself. The habit above is
what keeps you safe. These examples are in `exercises/22/06-capacity.go`.

## Homework

Homework starters are in `exercises/22/homework/`. Each one runs as it is and
prints a placeholder line.

::: homework
### Problem 1 — Favourite games

Open `exercises/22/homework/01-favourite-games.go`. Create a slice of five game
names. With a `range` loop, print each one as `1. Minecraft`, `2. Terraria`, and
so on.

### Problem 2 — Sum the slice

Open `exercises/22/homework/02-sum-list.go`. A slice of numbers is declared at
the top. Compute and print its sum.

### Problem 3 — Insert and remove

Open `exercises/22/homework/03-insert-remove.go`. The starter has a short slice.
Do four things, printing the full slice after each step:

1. Append a new item.
2. Insert another item at position 0.
3. Remove the last item.
4. Remove the item at position 1.

### Challenge — Reverse a slice

Open `exercises/22/homework/04-reverse.go`. Define a function
`reverse(items []string) []string` that returns a *new* slice with the items
reversed, leaving the original unchanged. Test it on a slice of strings and
print both before and after.
:::

Stuck or finished? Open the [homework solutions page](22-slices-solutions.html).
