# Part 1 mini-project: Explore a repository

Most work starts in code someone else wrote. In this project you use
Claude Code on a small Go program you have never seen: you have it
explain the structure, check the explanation against the code, find a
bug from a user's report, write a test that shows the bug, and fix it.
That is the same sequence you will use on Snipbox in Part 6, at a size
that fits in one sitting.

## The program

`projects/00-explore-a-repo/starter/` is **wordcount**, a command-line
tool that counts the words in files or standard input and prints them,
most frequent first. It has four Go files, a `readme.md`, and tests that
pass:

```bash
go test ./...
```

    ok  	example.com/wordcount	0.001s

Copy the folder out of the book's files and start Claude Code in it:

```bash
cp -r projects/00-explore-a-repo/starter ~/code/wordcount
cd ~/code/wordcount
claude
```

The prompts below are also in `projects/00-explore-a-repo/prompts.txt`.
Stay in the default permission mode for the whole project.

## Step 1 — The structure

Ask for an explanation, and say that nothing should change:

```text
Explain how this project is organised. For each file, say what it does in one
or two sentences, and trace what happens from the moment I run
`go run . notes.txt` until a line is printed. Do not change any files.
```

Watch which files Claude reads. Then read the answer, with the code
open next to it.

## Step 2 — Check the explanation

An explanation can be fluent and wrong. Ask two questions whose answers
you can check yourself in the code:

```text
Which function decides what counts as a word? Point me to the line.
What does -top 0 do, and where is that handled?
```

Open the files and confirm both answers. The answer to the second
question is in two places: the flag's help text in `main.go`, and the
`n > 0` check in `Top` in `report.go`. If Claude names only one, that
is fine, but you should know both.

## Step 3 — The bug report

A user reports this:

> When I run `printf 'the cat saw the dog' | wordcount`, the output has
> "the", "cat" and "saw", but "dog" is missing. With a newline at the end
> of the input, "dog" is there.

Reproduce it yourself first. In a second terminal:

```bash
printf 'the cat saw the dog' | go run .
```

         2 the
         1 cat
         1 saw

```bash
printf 'the cat saw the dog\n' | go run .
```

         2 the
         1 cat
         1 dog
         1 saw

Then give Claude the report, and ask for the cause before any fix:

```text
When I run:
  printf 'the cat saw the dog' | go run .
the output has "the", "cat" and "saw", but "dog" is missing. With a newline at
the end of the input, "dog" is there. Find the cause. Explain it before you
change anything.
```

Read the explanation. Can you point to the line where a word is added
to the counts, and say why the last word never gets there?

## Step 4 — A failing test first

The tests pass, so they do not cover this case. Before fixing the bug,
get a test that fails because of it:

```text
Add a test case to TestCount that reproduces this bug. Do not fix the bug yet.
Run go test and show me that the new case fails.
```

You should see a failure like this one:

    --- FAIL: TestCount (0.00s)
        --- FAIL: TestCount/no_newline_at_end (0.00s)
            wordcount_test.go:31: Count("the cat saw the dog") = map[cat:1 saw:1 the:2], want map[cat:1 dog:1 saw:1 the:2]
    FAIL
    FAIL	example.com/wordcount	0.001s
    FAIL

A test that fails before the fix and passes after it proves two things:
that the test checks the bug, and that the fix fixes it. A test written
after the fix only proves the second, and only if you trust it.

## Step 5 — The fix

```text
Now fix the bug with the smallest change that makes the new test pass. Run
go vet ./... and go test ./... and show me the output.
```

Read the diff before you approve it. The fix is a few lines in
`count.go`. If the proposed change touches other files, or rewrites the
whole function, refuse it and ask for the smallest change.

Then check yourself:

```bash
printf 'the cat saw the dog' | go run .
go test ./...
```

## Files

- `projects/00-explore-a-repo/starter/`: the program with the bug.
- `projects/00-explore-a-repo/prompts.txt`: the prompts of this project.
- `projects/00-explore-a-repo/solution/`: the program after the fix,
  with the new test case. Compare it with yours after you finish.

## What you cannot use yet

There is no Git in this project; that starts in Part 2. Use `/rewind`
if a step goes wrong, and keep the original `starter/` folder as your
"before" copy.

## Done?

You are done when:

- you can explain, without Claude, how input becomes output in
  wordcount,
- `printf 'the cat saw the dog' | go run .` prints four words,
- `go test ./...` passes, with a test case that failed before your fix,
- your fix is a few lines in one file.

Then continue with [Chapter 5](05-why-version-control.html).
