# Part 8 mini-project: Duplicate Finder

Photos copied twice, a backup of a backup, the same download saved three times: most
computers hold files that are exact copies of each other. This project finds them. It
walks a folder as in Chapter 31a, reads many files at the same time with a pool of
workers as in Chapter 38, and stops cleanly on Ctrl+C as in Chapter 39a. It only
reads. It never deletes anything.

## What to build

A program `dupfinder` that takes one folder, and prints groups of files with the same
content. It works in three steps:

1. **Walk the folder, and group the files by size.** Two files with different sizes
   cannot be the same, so a file whose size no other file has is never read. On a real
   folder that skips most files, and reading is the slow part.
2. **Hash the files that share a size**, several at a time, with a pool of workers.
   The flag `-workers N` says how many (4 if it is not given).
3. **Group the files by size and hash.** Every group with more than one file is a set
   of duplicates.

The rules:

- Empty files are left out. They are all alike, and take no space.
- Folders, and anything that is not a plain file, are skipped.
- A file or folder that cannot be read does not stop the search. It is listed at the
  end, on standard error.
- A folder that does not exist, or a bad number of workers, stops it with an error.
- The groups that waste the most space come first. Within a group, the paths are
  sorted.
- Ctrl+C stops the search, with `Stopped by Ctrl+C. Nothing was changed.` Files that are
  already being read are finished first, which can take a moment for a large file.

Both versions come with a small folder, `sample`, to try it on:

| File | Size | Content |
|------|------|---------|
| `sample\report.txt` | 3927 bytes | a club report, 62 lines |
| `sample\backup\report.txt` | 3927 bytes | the same report |
| `sample\notes.txt` | 39 bytes | three notes |
| `sample\backup\notes.txt` | 39 bytes | the same notes |
| `sample\old\notes-copy.txt` | 39 bytes | the same notes again |
| `sample\todo.txt` | 14 bytes | `Fix the bike.` |
| `sample\old\todo.txt` | 14 bytes | `Wash the car.` |
| `sample\poem.txt` | 70 bytes | a short poem |
| `sample\empty.txt` | 0 bytes | nothing |
| `sample\old\empty.txt` | 0 bytes | nothing |

The finished program, run in its folder:

```bash
go run . sample
```

Output:

    Looking for duplicates in sample, with 4 workers.
    Looked at 8 files. 7 shared a size with another file, so their content was compared.

    2 files of 3.8 KB each (3.8 KB could be saved):
        sample\backup\report.txt
        sample\report.txt

    3 files of 39 bytes each (78 bytes could be saved):
        sample\backup\notes.txt
        sample\notes.txt
        sample\old\notes-copy.txt

    Groups of identical files: 2
    Space that could be saved: 3.9 KB
    Nothing was deleted. Check each group yourself before you remove a file.

On Ubuntu, the paths in the table and in the output use `/` in place of `\`. Check it
against the table. The two empty files are left out, so 8 files are looked at.
`poem.txt` is the only file of 70 bytes, so it is never read: that leaves 7. The two
`todo.txt` files share a size, so both are hashed, but their content differs, so they
are not a group. The report group comes first, because one extra copy of 3927 bytes
wastes more than two extra copies of 39 bytes. In all, 3927 + 78 = 4005 bytes could be
saved, which is 3.9 KB.

The output is the same with any number of workers. The workers finish in a different
order on each run, but the groups are sorted at the end.

Now point it at a real folder of your own. It only reads, so this is safe:

Windows:

```bash
go run . -workers 8 C:\Users\you\Pictures
```

Ubuntu:

```bash
go run . -workers 8 ~/Pictures
```

On Windows, replace `you` with your user name. If OneDrive backs up your Pictures
folder, some files may exist only online, and reading them downloads them, so a folder
such as `Downloads` is a better first try. On Ubuntu, `~/Downloads` is a good first try
too. On a large folder, press Ctrl+C partway.

Output:

    Stopped by Ctrl+C. Nothing was changed.

Give it a folder that does not exist, and it stops with `Error:` and a message that
names the folder. Give it no folder at all, and it prints its help:

```bash
go run .
```

Output:

    Usage: dupfinder [-workers N] folder
    Finds files with the same content. It never deletes anything.
      -workers int
        	how many files to read at the same time (default 4)
    exit status 2

A number of workers below 1 stops it before it starts:

```bash
go run . -workers 0 sample
```

Output:

    Error: -workers must be at least 1, not 0
    exit status 2

Both are mistakes in how the tool was run, so they end with exit code 2, as in
Chapter 32.

## File layout

The project is a module with one package of your own, as in Part 7. Both versions are
under `projects/07-duplicate-finder/`:

    starter/
        go.mod
        main.go
        dupes/
            dupes.go
            dupes_test.go
        sample/
            ...
    finished/
        go.mod
        main.go
        dupes/
            dupes.go
            dupes_test.go
        sample/
            ...

To work on the starter, go into its folder:

```bash
cd projects/07-duplicate-finder/starter
go run . sample
go test ./...
```

To run the finished version:

```bash
cd projects/07-duplicate-finder/finished
go run . sample
```

To go back up to your `Go` folder afterwards:

```bash
cd ../../..
```

`sample` is a path relative to the folder the program runs from, as Chapter 31a
explained, so run it from the project folder.

The starter runs as it is. `main.go` is finished, and so is the walk in step 1, so the
first two lines of the output are already right. Nothing is hashed yet, though, so it
ends with `No duplicate files found.` The TODOs are in `dupes/dupes.go`: `HashFile`,
`hashAll` and `makeGroups`. `dupes_test.go` is the same in both versions, and in the
starter, the tests for those three fail.

## What to build it from

`main.go` reads the flag and the folder, makes a context that Ctrl+C cancels, as in
Chapter 39a, and calls the package:

```go
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	defer stop()

	fmt.Printf("Looking for duplicates in %s, with %d workers.\n", root, *workers)

	report, err := dupes.Find(ctx, root, *workers)
	if errors.Is(err, context.Canceled) {
		fmt.Fprintln(os.Stderr, "Stopped by Ctrl+C. Nothing was changed.")
		stop() // os.Exit skips deferred calls
		os.Exit(1)
	}
```

The rest of `main.go` prints the `Report`. As in the To-do Tool, the package knows
nothing about printing, and `main.go` knows nothing about hashing.

The package `dupes` has, already written in the starter:

- `Group`, with the fields `Size` and `Paths`, and a method `Wasted`, the space taken
  by every copy but one.
- `Report`, with the counts, the groups, and the errors for skipped files.
- `Find(ctx, root, workers)`, which runs the three steps and fills in the `Report`.
- `groupBySize(ctx, root)`, step 1. It walks with `filepath.WalkDir` as in Chapter 31a,
  but a file it cannot read is added to a list instead of stopping the walk.
  `d.Type().IsRegular()` is true only for a plain file, not a folder or a link to another file.
- `mostWastedFirst(a, b)`, for `slices.SortFunc`, and `FormatSize(n)`, which turns
  `3927` into `3.8 KB`.

The TODOs:

- `HashFile(path)` returns the hash of one file.
- `hashAll(ctx, paths, workers)`, step 2, returns a map from path to hash, and the
  errors for files it could not read.
- `makeGroups(bySize, hashes)`, step 3, returns the sorted groups.

## Hashes

Comparing every file with every other file, byte by byte, would read each file many
times. A **hash** reads a file once and boils its content down to a short fingerprint.
Two files with the same content always give the same hash, and two different files
practically never do. So instead of comparing files, you compare their hashes, which
are just strings.

Go has several hash functions. This project uses SHA-256, from the package
`crypto/sha256`. Its hash is 32 bytes, usually written as 64 hexadecimal digits. The
test for `HashFile` checks the hash of the text `abc`:

    ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad

A hash works like a writer: you write bytes into it, and then ask for the result.
`sha256.New()` makes one. `io.Copy(h, f)`, from the package `io`, reads the open file
`f` a piece at a time and writes each piece into `h`, so even a file of several
gigabytes is never held in memory at once. `h.Sum(nil)` gives the 32 bytes, and
`fmt.Sprintf("%x", ...)` writes them as hexadecimal digits.

Step 3 still groups by size *and* hash, not by hash alone. With the size in the key,
two files must agree on both to count as duplicates.

## Hints

- `HashFile` opens the file and closes it with `defer`, as in Chapter 31. Wrap the
  error from `io.Copy` with the path, so a skipped file says which one it was.
- `hashAll` is the worker pool from Chapter 38 with the context from Chapter 39a. Put
  the three pieces in order: start the workers with `wg.Go`, start a goroutine that
  sends the paths and closes `jobs`, and start a goroutine that waits for the workers
  and closes `results`. Then read `results` in a `for range` loop until it is closed.
- The sender uses `select` with `case <-ctx.Done()` and `case jobs <- path`, so that
  Ctrl+C does not leave it stuck waiting for a worker. Close `jobs` with `defer`, so
  it is closed however the loop ends.
- A worker checks `ctx.Err()` before it starts on each file, and returns if it is
  not `nil`. A file that is already being read finishes first.
- The map of hashes needs no mutex. Only the loop that reads `results` writes to it,
  and that loop runs in one goroutine, the one that called `hashAll`. The workers
  never touch the map. They send what they found, as in Chapter 37.
- In `makeGroups`, a path that is not in `hashes` could not be read, so leave it out:
  `hash, ok := hashes[path]` from Chapter 23 tells you. A group's paths come from a
  map, in no fixed order, so sort them with `slices.Sort`.
- Try `go run . -workers 1 sample`. The output is the same, only slower on a big
  folder. `-workers 0` is refused in `main`, and `Find` refuses it too, so the package
is safe when another program calls it.

## A bigger challenge (optional)

- **Progress.** On a big folder the program is silent for a long time. Print
  `Hashed 200 of 1500 files...` every second, with a ticker as in Chapter 39, while
  the results come in.
- **A smaller first step.** Before hashing a whole file, hash only its first 4 KB.
  Files whose first 4 KB differ cannot be the same, so most large files never need to
  be read in full.
- **Skip folders.** Add a flag `-skip .git`, and return `filepath.SkipDir` from the
  walk function for a folder with that name. `WalkDir` then does not go into it.
- **Only some files.** Add a flag `-ext .jpg` that looks only at files with that
  extension, using `filepath.Ext` from Chapter 31a.
- **A report file.** Add a flag `-out dupes.txt` that writes the groups to a file
  instead of the screen.

Do not add a flag that deletes files. A tool like this should never decide on its own
which copy you meant to keep.

None of these are required to finish the project.

## Done?

When `go test ./...` says `ok` and `go run . sample` prints the two groups above, Part 8
is complete. Move on to [Chapter 40 — From Go to the web](40-from-go-to-the-web.html),
the start of Part 9.
