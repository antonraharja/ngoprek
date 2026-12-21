# 31a. Paths and folders — Homework solutions

The `.go` solution files are in `exercises/31/homework/solutions/`. Run each one from
your `Go` folder, as usual.

## Problem 1 — Full paths in a folder

**Problem.** List one folder, and print each entry with its full path.

**How to think about it.** This is `exercises/31/09-list-folder.go` with two changes.
The entry only knows its own name, `readme.txt`, so the path is built with
`filepath.Join(folder, entry.Name())`, which puts the right separator in. Then the
`if entry.IsDir()` that the example already has picks what to print, and adds to one
of two counters.

**Worked solution.**

```go
folder := filepath.Join("exercises", "31", "sample")

entries, err := os.ReadDir(folder)
if err != nil {
	fmt.Println("Error:", err)
	return
}

files := 0
folders := 0
for _, entry := range entries {
	path := filepath.Join(folder, entry.Name())
	if entry.IsDir() {
		fmt.Println(path, "is a folder")
		folders++
	} else {
		fmt.Printf("%s (%s)\n", path, filepath.Ext(path))
		files++
	}
}
fmt.Printf("Files: %d, folders: %d\n", files, folders)
```

On Windows it prints this.

Output:

    exercises\31\sample\readme.txt (.txt)
    exercises\31\sample\recipes is a folder
    exercises\31\sample\shopping.txt (.txt)
    Files: 2, folders: 1

On Ubuntu the paths have `/` in place of `\`.

Output:

    exercises/31/sample/readme.txt (.txt)
    exercises/31/sample/recipes is a folder
    exercises/31/sample/shopping.txt (.txt)
    Files: 2, folders: 1

**Common mistakes.**

- Joining with `+`, as in `folder + "/" + entry.Name()`. It runs, but on Windows the
  path then mixes `\` and `/`: `exercises\31\sample/readme.txt`. `filepath.Join`
  always uses one separator.
- Calling `filepath.Ext` on a folder. `recipes` has no dot, so the result is `""`, and
  the line prints `()`. Check `IsDir` first.
- Expecting `recipes/rice.txt` in the list. `os.ReadDir` looks at one folder only. The
  Challenge walks into the folders below.

## Challenge — A folder report

**Problem.** Walk a folder tree, count the files, add up their sizes, and find the
largest one.

**How to think about it.** Start from `exercises/31/10-walk.go`, which already counts
and adds up. The largest file is another "best so far" pair: its path and its size.
Those variables live in `main`, and the function literal changes them, which is why
it is a literal and not a named function. Folders are skipped with `return nil`
before anything is counted.

**Worked solution.**

```go
root := filepath.Join("exercises", "31", "sample")
files := 0
var total int64
largestPath := ""
var largestSize int64

err := filepath.WalkDir(root, func(path string, d fs.DirEntry, err error) error {
	if err != nil {
		return err
	}
	if d.IsDir() {
		return nil
	}

	info, err := d.Info()
	if err != nil {
		return err
	}
	files++
	total += info.Size()
	if largestPath == "" || info.Size() > largestSize {
		largestPath = path
		largestSize = info.Size()
	}
	return nil
})
if err != nil {
	fmt.Println("Error:", err)
	return
}

fmt.Println("Files:  ", files)
fmt.Println("Total:  ", total, "bytes")
if files > 0 {
	fmt.Printf("Largest: %s (%d bytes)\n", largestPath, largestSize)
}
```

On Windows it prints this.

Output:

    Files:   4
    Total:   218 bytes
    Largest: exercises\31\sample\readme.txt (85 bytes)

On Ubuntu the path has `/` in place of `\`.

Output:

    Files:   4
    Total:   218 bytes
    Largest: exercises/31/sample/readme.txt (85 bytes)

`largestPath == ""` makes the first file the largest so far, even if it is empty.
The last `if` avoids printing a nonsense line for a folder with no files in it.

**Common mistakes.**

- Writing `largestSize := 0`. That makes it an `int`, and comparing it with
  `info.Size()` stops with `mismatched types int64 and int`. Declare it with
  `var largestSize int64`.
- Returning `fs.SkipDir` or an error for folders. That stops the walk going into
  them. Return `nil` to carry on.
- Forgetting `return nil` at the end of the function literal. Go stops with
  `missing return`, as for any function with a return type.

## Done?

You can now read, write and walk files. The next chapter gives your programs
instructions from the command line, so that the same program can work on any file
you name, and builds your first program file that runs without `go run`.
