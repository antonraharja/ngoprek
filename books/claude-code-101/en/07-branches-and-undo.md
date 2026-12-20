# 07. Branches

Chapter 6 made a straight line of commits. This chapter adds branches:
separate lines of commits that keep an experiment away from `main`. You
create them, merge them, resolve the conflict when two branches changed
the same line, and keep the list of branches tidy.

Two related topics have their own pages: undoing changes
([07a](07a-undoing-changes.html)) and worktrees
([07b](07b-worktrees.html)).

The script `exercises/07/make-conflict.sh` builds a practice repository
with two branches that changed the same line, so you can break things on
purpose. Run it with Bash (macOS, Linux, WSL, or Git Bash on Windows),
and give it a folder name that does not exist yet:

```bash
bash make-conflict.sh conflict-practice
```

## Branches

A branch is a name that points at a commit. `main` is a branch. When you
commit, the branch you are on moves forward to the new commit; the other
branches stay where they are.

```bash
git switch -c search
```

    Switched to a new branch 'search'

`-c` creates the branch and switches to it. Without `-c`, `git switch`
moves to a branch that exists. `git branch` lists them; the `*` marks the
current one:

```bash
git branch
```

      main
    * search

Commits made now go on `search`. `main` does not see them until you merge.

A common way to work with Claude:

1. On `main`, with a clean working tree, create a branch for the task:
   `git switch -c add-search`.
2. Let Claude work. Commit as you go.
3. When the task is done and reviewed, merge into `main`.
4. If the task goes nowhere, switch back to `main` and delete the branch.

You can also ask Claude to do step 1: "Create a branch called
`add-search` and work there." Check with `git branch` that it did.

::: note
Branch names cannot contain spaces. Short names with hyphens are usual:
`add-search`, `fix-login-redirect`. Some teams add a prefix such as
`feature/` or the issue number.
:::

## Merging

Switch to the branch that should receive the changes, then merge the
other one into it:

```bash
git switch main
git merge search
```

    Updating 8e32779..a886df6
    Fast-forward
     limits.go | 1 +
     1 file changed, 1 insertion(+)

**Fast-forward** means `main` had no new commits of its own since
`search` started, so Git only moved the `main` label forward. No new
commit was needed.

When both branches have new commits, Git makes a **merge commit** with two
parents. If the two sides changed different lines, Git combines them by
itself. If they changed the same lines, you get a conflict.

Delete a branch after merging:

```bash
git branch -d search
```

    Deleted branch search (was a886df6).

`-d` refuses to delete a branch that is not merged. `-D` deletes it
anyway; use it to throw away a failed experiment.

## Conflicts

Build the practice repository and look at it:

```bash
bash make-conflict.sh conflict-practice
cd conflict-practice
git log --oneline --all --graph
```

    * e4cd434 Make the greeting friendlier
    | * 7173a1d Say that the server is running
    |/
    * 6dfcc5b Add greeting

`--graph` draws the branches. Both started at "Add greeting"; each changed
the same line of `greeting.go`. Merge:

```bash
git merge friendly
```

    Auto-merging greeting.go
    CONFLICT (content): Merge conflict in greeting.go
    Automatic merge failed; fix conflicts and then commit the result.

```bash
git status
```

    On branch main
    You have unmerged paths.
      (fix conflicts and run "git commit")
      (use "git merge --abort" to abort the merge)

    Unmerged paths:
      (use "git add <file>..." to mark resolution)
    	both modified:   greeting.go

    no changes added to commit (use "git add" and/or "git commit -a")

Git has written both versions into the file, between markers:

```go
func main() {
<<<<<<< HEAD
	fmt.Println("Snipbox is running")
=======
	fmt.Println("Hi there, welcome to snipbox")
>>>>>>> friendly
}
```

Between `<<<<<<< HEAD` and `=======` is your branch (`main`). Between
`=======` and `>>>>>>> friendly` is the branch you are merging. Resolving
means editing the file into what it should be, and deleting the three
marker lines. You can keep one side, the other, or write something that
uses both:

```go
func main() {
	fmt.Println("Snipbox is running. Welcome!")
}
```

Then mark it resolved and finish the merge:

```bash
git add greeting.go
git commit --no-edit
```

    [main 52a42f8] Merge branch 'friendly'

`--no-edit` keeps the message Git proposed. The graph now shows both lines
joining:

    *   52a42f8 Merge branch 'friendly'
    |\
    | * e4cd434 Make the greeting friendlier
    * | 7173a1d Say that the server is running
    |/
    * 6dfcc5b Add greeting

If you are not ready to resolve, `git merge --abort` puts everything back
as it was before the merge.

### Resolving with Claude

Claude can resolve conflicts. It reads the markers like you do, and it can
also read the commits on each side to understand what each change was for:

```text
git merge friendly stopped with a conflict in greeting.go. Read the
commits on both branches, explain what each side wanted, and propose a
resolution. Do not run git add or git commit; I will check first.
```

The last sentence matters. A resolution is a decision about which
behavior wins. Read Claude's version of the file and `git diff` before you
stage it. A conflict in code you do not understand is a reason to ask, not
to accept.

::: warn
After resolving, search the files for leftover markers before you commit:
`git diff --check` reports lines that still contain them. Before staging, it prints:

    greeting.go:6: leftover conflict marker
    greeting.go:8: leftover conflict marker
    greeting.go:10: leftover conflict marker

A `<<<<<<<` line in a Go file is a compile error, but in a template, a config file or a
Markdown file it can go unnoticed.
:::

## Looking after branches

`git branch -v` shows where each branch points. In the practice
repository, before the merge:

```bash
git branch -v
```

      friendly e4cd434 Make the greeting friendlier
    * main     7173a1d Say that the server is running

| Command | What it does |
|---|---|
| `git branch --no-merged` | Branches with commits that the current branch does not have |
| `git branch --merged` | Branches that can be deleted without losing a commit |
| `git branch -m <old> <new>` | Rename a branch |
| `git switch -c <name> <commit>` | Start a branch from another commit or branch |
| `git switch -` | Back to the branch you were on before |

`git switch -c` starts from where you are. If you are on `search` and
create `fix-login`, the new branch contains the unfinished search work
too. To start from `main` wherever you are:

```bash
git switch -c fix-login main
```

This happens easily with Claude: you finish one task, ask for the next
one "on a new branch", and the new branch grows out of the old one. Name
the starting point in the prompt: "Create a branch `fix-login` from
`main`."

### Switching with uncommitted changes

Uncommitted changes belong to the folder, not to a branch. When you
switch, Git carries them along if it can. If the other branch has a
different version of the same file, it refuses:

```bash
git switch friendly
```

    error: Your local changes to the following files would be overwritten by checkout:
    	greeting.go
    Please commit your changes or stash them before you switch branches.
    Aborting

Nothing was changed. Commit on the current branch, or put the changes
aside with `git stash` ([Chapter 07a](07a-undoing-changes.html)).

The case where Git does not refuse is the one to watch: you switch to
`main` with edits in the folder, they come along, and the next commit
puts them on `main`. Run `git status` before you switch.

You made changes on `main` by mistake and have not committed? The same
behavior helps: `git switch -c my-task` takes them to a new branch.

### Detached HEAD

You can also check out a commit instead of a branch, to look at old code:

```bash
git switch --detach main~1
git status
```

    HEAD is now at 6dfcc5b Add greeting
    HEAD detached at 6dfcc5b
    nothing to commit, working tree clean

**Detached HEAD** means that you are on a commit and on no branch. Looking
and running tests is fine. A commit made here belongs to no branch, and
you lose sight of it when you switch away. To keep it, make a branch
first: `git switch -c <name>`. `git switch -` takes you back.

## More on this chapter

Two pages continue from here. Read 07a before the mini-project; 07b can
wait until you want two pieces of work open at once:

- [07a Undoing changes](07a-undoing-changes.html): restore, revert,
  reset, stash, and which one to use when
- [07b Worktrees](07b-worktrees.html): several branches checked out in
  several folders

## Homework

Make a new practice folder for each problem. The prompts from this
chapter are in `exercises/07/prompts.txt`.

::: homework
### Problem 1 — Resolve a conflict

Run `bash make-conflict.sh p1`, then merge `friendly` into `main`.
Resolve the conflict so the program prints `Snipbox is running` and then,
on a second line, `Hi there, welcome to snipbox`. Finish the merge. Show
the graph with `git log --oneline --graph`.

### Problem 2 — Where does the branch start?

Run `bash make-conflict.sh p2`. Switch to `friendly`, then create two
branches: `from-here` without naming a starting point, and `from-main`
that starts at `main`. Use `git log --oneline` on each to show the
difference. Then rename `from-here` to `greeting-2` and list the branches
that are not merged into `main`.

### Problem 3 — Edits on the wrong branch

You are on `main`. You asked Claude for a change, it edited
`greeting.go`, and only now you notice that you never made a branch.

1. Nothing is committed yet. What do you run?
2. Claude also committed it, on `main`, not pushed. What do you run?
   (You need one command from [Chapter 07a](07a-undoing-changes.html).)

### Challenge — Same conflict, with Claude

Run `bash make-conflict.sh p4` and merge. Ask Claude to propose a
resolution with the prompt from this chapter, without staging or
committing. Compare its proposal with yours from Problem 1. Then answer:
what did Claude need to know to make the "right" choice, that the
repository did not tell it?
:::

Stuck or finished? Open the
[homework solutions page](07-branches-and-undo-solutions.html).
