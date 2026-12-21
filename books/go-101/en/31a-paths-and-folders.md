# 31a. Paths and folders

Chapter 31 read and wrote files whose names were written into the code. This page
continues from there: where Go looks for a file when you give it a name, how to build
paths that work on Windows and Ubuntu, and how to list and walk folders. On the way it
introduces functions without a name, which walking a folder needs.

## Where files are found

`"greeting.txt"` and `"exercises/31/poem.txt"` in Chapter 31 are **relative paths**. They do not
start at the top of the disk, like `C:\` on Windows or `/` on Ubuntu. Go looks for
them starting from the **working directory**: the folder that the terminal is in when
you run the program. You run every program from your `Go` folder:

| | Windows | Ubuntu |
|---|---|---|
| Working folder | `C:\Workspace\Go` | `~/Workspace/Go` |
| `greeting.txt` | `C:\Workspace\Go\greeting.txt` | `~/Workspace/Go/greeting.txt` |
| `exercises/31/poem.txt` | `C:\Workspace\Go\exercises\31\poem.txt` | `~/Workspace/Go/exercises/31/poem.txt` |

Windows separates the parts of a path with `\`, Ubuntu with `/`. `~` is Ubuntu's short
name for your home folder, such as `/home/keiko`.

This means the *same program* finds different files depending on where you run it.
If you `cd exercises` first and then run `go run 31/02-read-file.go`, it looks for
`exercises/31/poem.txt` inside `exercises`, that is
`C:\Workspace\Go\exercises\exercises\31\poem.txt` on Windows, which does not exist.
When a program cannot find a file that you can see, check the folder you ran it from
first.

To build a path from parts, use `filepath.Join` from the `path/filepath` package. It
puts the right separator between the parts: `\` on Windows and `/` on Ubuntu. Go
accepts `/` on Windows too, which is why `"exercises/31/poem.txt"` works on both
systems, but `filepath.Join` gives the form the user expects to see. This is
`exercises/31/08-paths.go`, inside `main`:

```go
dir, err := os.Getwd()
if err != nil {
	fmt.Println("Error:", err)
	return
}
fmt.Println("Working directory:", dir)

path := filepath.Join("exercises", "31", "poem.txt")
fmt.Println("Path:", path)
fmt.Println("Base:", filepath.Base(path))
fmt.Println("Dir: ", filepath.Dir(path))
fmt.Println("Ext: ", filepath.Ext(path))

data, err := os.ReadFile(path)
if err != nil {
	fmt.Println("Error:", err)
	return
}
fmt.Println("Bytes:", len(data))
```

On Windows it prints this.

Output:

    Working directory: C:\Workspace\Go
    Path: exercises\31\poem.txt
    Base: poem.txt
    Dir:  exercises\31
    Ext:  .txt
    Bytes: 199

On Ubuntu the working directory is the full path of `~/Workspace/Go`, and the
separator is `/`.

Output:

    Working directory: /home/keiko/Workspace/Go
    Path: exercises/31/poem.txt
    Base: poem.txt
    Dir:  exercises/31
    Ext:  .txt
    Bytes: 199

`os.Getwd` ("get working directory") tells you where the program is running.
`filepath.Base` gives the last part of a path, `filepath.Dir` everything before it,
and `filepath.Ext` the extension, with its dot.

## Listing a folder

`os.ReadDir` lists what is inside one folder. This is
`exercises/31/09-list-folder.go`, inside `main`:

```go
folder := filepath.Join("exercises", "31", "sample")

entries, err := os.ReadDir(folder)
if err != nil {
	fmt.Println("Error:", err)
	return
}

for _, entry := range entries {
	if entry.IsDir() {
		fmt.Println("[folder]", entry.Name())
	} else {
		fmt.Println("        ", entry.Name())
	}
}
```

Output:

             readme.txt
    [folder] recipes
             shopping.txt

The entries come back sorted by name. Each has a `Name` method and an `IsDir`
method, which says whether it is a folder. `os.ReadDir` does not look *inside*
`recipes`. For that, you walk.

## Functions without a name

The next section hands a function to another function, written right where it is
used. That needs one more idea first.

Chapter 24 passed a named function, `byLength`, to `slices.SortFunc`. Go also lets you
write a function with no name, in the middle of other code. This is a **function
literal**: `func`, the parameters, the result type and a body, like any function, but
no name after `func`. It is a value, like a number or a string, so you can store it in
a variable, call it through that variable, and pass it to another function. This is
`exercises/31/11-function-literal.go`:

```go
// applyToAll calls change on every number and returns the results.
func applyToAll(numbers []int, change func(int) int) []int {
	results := []int{}
	for _, n := range numbers {
		results = append(results, change(n))
	}
	return results
}

func main() {
	// A function literal stored in a variable.
	double := func(n int) int {
		return n * 2
	}
	fmt.Println(double(4))

	numbers := []int{1, 2, 3}

	// Passing the variable to another function.
	fmt.Println(applyToAll(numbers, double))

	// Writing the literal right where it is passed.
	fmt.Println(applyToAll(numbers, func(n int) int {
		return n + 10
	}))

	// A literal can use and change the variables around it.
	count := 0
	addOne := func() {
		count++
	}
	addOne()
	addOne()
	addOne()
	fmt.Println("count:", count)
}
```

Output:

    8
    [2 4 6]
    [11 12 13]
    count: 3

Step by step:

- **`double := func(n int) int { ... }`** makes a function and stores it in the
  variable `double`. `double(4)` calls it, as if `double` were its name.
- **`change func(int) int`** is a parameter that holds a function. Its type says what
  kind of function fits: one that takes an `int` and returns an `int`. `double` fits,
  so `applyToAll(numbers, double)` works.
- **The second `applyToAll` call** writes the function literal right inside the call.
  This is the most common way to use one: a small piece of work, needed in one place,
  with no reason to give it a name.
- **`addOne`** uses `count`, a variable of `main`, and changes it. A function literal
  can read and change the variables of the function it is written in. A named function
  at the top level of the file cannot see them.

::: try-this
In `exercises/31/11-function-literal.go`, call `applyToAll` with a function literal
that squares each number, so that it prints `[1 4 9]`.
:::

## Walking a folder tree

`filepath.WalkDir` visits a folder, every file in it, every folder in it, every file
in those, and so on, all the way down. For each one, it calls a function that you
give it. This is `exercises/31/10-walk.go`, inside `main`:

```go
root := filepath.Join("exercises", "31", "sample")
files := 0
var total int64

err := filepath.WalkDir(root, func(path string, d fs.DirEntry, err error) error {
	if err != nil {
		return err
	}
	if d.IsDir() {
		fmt.Println("[folder]", path)
		return nil
	}

	info, err := d.Info()
	if err != nil {
		return err
	}
	fmt.Printf("%8d %s\n", info.Size(), path)
	files++
	total += info.Size()
	return nil
})
if err != nil {
	fmt.Println("Error:", err)
	return
}

fmt.Printf("%d files, %d bytes\n", files, total)
```

On Windows it prints this.

Output:

    [folder] exercises\31\sample
          85 exercises\31\sample\readme.txt
    [folder] exercises\31\sample\recipes
          80 exercises\31\sample\recipes\rice.txt
          39 exercises\31\sample\recipes\soup.txt
          14 exercises\31\sample\shopping.txt
    4 files, 218 bytes

On Ubuntu the paths have `/` in place of `\`.

Output:

    [folder] exercises/31/sample
          85 exercises/31/sample/readme.txt
    [folder] exercises/31/sample/recipes
          80 exercises/31/sample/recipes/rice.txt
          39 exercises/31/sample/recipes/soup.txt
          14 exercises/31/sample/shopping.txt
    4 files, 218 bytes

The second argument of `WalkDir` is a function literal, as in the section above,
written right inside the call. Because it is a literal, it can add to `files` and
`total`, which belong to `main`.

`WalkDir` calls your function once for every file and folder, with three
arguments:

- `path`: the path of this file or folder, starting with `root`.
- `d`: an `fs.DirEntry`, the same kind of entry `os.ReadDir` gives, from the
  `io/fs` package. It has `Name`, `IsDir` and `Info`.
- `err`: not `nil` if `WalkDir` could not read this entry, for example a folder you
  have no permission to open.

What your function returns tells `WalkDir` what to do next. `nil` means "carry on".
An error stops the walk at once, and `WalkDir` returns that same error to `main`.

`d.Info()` gives more details about the file, including `Size()`, the size in bytes.
The size has the type `int64`, a whole number that can hold much larger values than
you would ever count by hand, because files can be huge. `total` is declared as an
`int64` so that the two can be added; Go does not mix number types, as Chapter 13
showed.

::: try-this
Change `exercises/31/10-walk.go` to walk `"exercises"` instead, and print only the
files whose name ends in `.go`. `strings.HasSuffix` from Chapter 14 will help.
:::

## Homework

Homework starters are in `exercises/31/homework/`. Each one runs as it is, with a
placeholder.

::: homework
### Problem 1 — Full paths in a folder

Open `exercises/31/homework/05-list-paths.go`. List `exercises/31/sample` with
`os.ReadDir`. For each entry, build its full path with `filepath.Join`. Print a file
as its path and its extension, and a folder as its path and `is a folder`. End with
the number of files and folders.

### Challenge — A folder report

Open `exercises/31/homework/04-folder-report.go`. Walk `exercises/31/sample` with
`filepath.WalkDir`. Count the files (not the folders), add up their sizes, and find
the largest file. Print the three results.
:::

Stuck or done? Open the [homework solutions page](31a-paths-and-folders-solutions.html).

That is the end of Chapter 31. The next chapter is [Chapter 32 — Command-line arguments](32-command-line-arguments.html).
