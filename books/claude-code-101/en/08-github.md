# 08. GitHub

So far the repository exists only on your computer. GitHub keeps a copy
on a server: a backup, a place to share the code, and the home of pull
requests (Chapter 9) and of Claude in GitHub Actions (Chapter 32). This
chapter connects your local repository to GitHub and covers the commands
that move commits between the two: `push`, `clone`, `fetch` and `pull`.

::: note
The GitHub steps in this chapter (creating an account, keys, `gh`,
creating a repository on github.com) were not run for this book. The
outputs of `git push`, `git fetch` and `git pull` come from real runs
against a practice remote that was a folder on the same disk
(`../remote.git`). Against GitHub the commands are the same and the
output has the same lines, with the GitHub address in place of
`../remote.git` and, sometimes, extra lines that start with `remote:`.
GitHub changes its pages often; follow the current GitHub documentation
where the screens differ from the description here.
:::

## Remote repositories

A **remote** is another copy of the repository that yours knows about, by
name and address. By convention the main one is called `origin`. Git
does not keep the two in sync by itself. You send your commits with
`git push` and receive others' with `git fetch` or `git pull`.

Every copy is a full repository with the whole history. GitHub's copy is
not special to Git; it is special because everyone agrees to treat it as
the shared one.

## An account and a way to log in

Create an account at github.com. Then turn on two-factor authentication
in the account's security settings; GitHub asks most accounts to have it.

Git needs to prove who you are when it pushes. Your GitHub password does
not work for this. Choose one of these:

**The GitHub CLI.** `gh` is GitHub's command-line tool. Install it (from
cli.github.com, or `brew install gh`, `winget install GitHub.cli`, or your
Linux distribution's package) and log in:

```bash
gh auth login
```

It asks which host, which protocol for Git (HTTPS or SSH), and how to
authenticate (in the browser, usually). With HTTPS it can also set Git up
to use the login it stored. `gh auth status` shows whether you are logged
in. Claude Code uses `gh` to open pull requests (Chapter 9), and
`/install-github-app` needs it (Chapter 32), so this is the route this
book recommends.

**An SSH key.** Make a key pair, and give GitHub the public half:

```bash
ssh-keygen -t ed25519 -C "ana@example.com"
cat ~/.ssh/id_ed25519.pub
```

`ssh-keygen` asks where to save the key (accept the default) and for a
passphrase (use one). Copy the line that `cat` prints, the **public**
key, into GitHub under Settings, "SSH and GPG keys". Never copy the file
without `.pub`: that is the private key, and it never leaves your
computer. Test the connection:

```bash
ssh -T git@github.com
```

GitHub answers with a greeting that contains your user name.

**HTTPS with a credential manager.** Git for Windows includes Git
Credential Manager, which opens a browser login the first time you push
over HTTPS and stores the result. On macOS and Linux, `gh auth login`
does the same job.

The choice decides the form of the repository address:

| Protocol | Address |
|---|---|
| HTTPS | `https://github.com/ana/snipbox.git` |
| SSH | `git@github.com:ana/snipbox.git` |

## Creating the repository on GitHub

You already have a local repository with commits, so create an **empty**
repository on GitHub and connect the two.

On the website: "New repository", a name (`snipbox`), public or private,
and no README, `.gitignore` or license. Those options would make a first
commit on GitHub that your local history does not have, and the first
push would be rejected (see "When a push is rejected" below).

With `gh`, from inside the local repository:

```bash
gh repo create snipbox --private --source=. --remote=origin --push
```

This creates the repository on GitHub, adds it as the remote `origin`,
and pushes the current branch, in one step.

### Public or private

- **Public**: anyone can read and clone it, and it may be indexed by
  search engines. Add a license (Chapter 31 discusses this); without one,
  others may read the code but have no permission to reuse it.
- **Private**: only you and people you invite. You can make it public
  later. Making it public makes the **whole history** public, including
  anything in old commits.

Start private. Snipbox will hold your experiments, and in Part 6 a
version with planted security problems.

## Connecting and pushing

If you created the repository on the website, add the remote yourself:

```bash
git remote add origin git@github.com:ana/snipbox.git
git remote -v
```

With the practice remote, the output was:

    origin	../remote.git (fetch)
    origin	../remote.git (push)

`-v` shows the address for fetching and for pushing; normally they are
the same.

Push `main` and set it to track `origin/main`:

```bash
git push -u origin main
```

    To ../remote.git
     * [new branch]      main -> main
    branch 'main' set up to track 'origin/main'.

`-u` (long form `--set-upstream`) is needed only the first time for each
branch. After it, `git push` and `git pull` on `main` know where to go,
and `git status` compares your branch with `origin/main`.

Refresh the repository page on GitHub: the files, the commits and the
commit messages are there.

## Clone

`git clone` makes a new local copy of a remote repository, with the
remote already set up as `origin`:

```bash
git clone git@github.com:ana/snipbox.git
```

With the practice remote:

    Cloning into 'laptop2'...
    done.

Use clone to work on a second computer, to get someone else's project,
or to check that a fresh copy of your repository builds. That last one is
a good test of your `.gitignore`: a fresh clone has only what was
committed, so a missing file shows up as a build error.

## Fetch, pull and status

When commits arrive on GitHub from elsewhere (your other computer, a
teammate, a pull request you merged on the website, Claude in GitHub
Actions), your local repository does not know until it asks.

In the practice setup, the second clone `laptop2` pushed a commit "Add
readme". In the first copy, `git status` still said "Your branch is up to
date with 'origin/main'". That sentence compares with what your
repository last *heard* from `origin`, not with GitHub right now.

`git fetch` downloads new commits and updates `origin/main`, but does not
touch your branch or your files:

```bash
git fetch
```

    From ../remote
       65b9f62..f8d20c7  main       -> origin/main

```bash
git status
```

    On branch main
    Your branch is behind 'origin/main' by 1 commit, and can be fast-forwarded.
      (use "git pull" to update your local branch)

    nothing to commit, working tree clean

`git log --oneline main..origin/main` lists the commits you do not have
yet; read them before you bring them in. Then:

```bash
git pull
```

    Updating 65b9f62..f8d20c7
    Fast-forward
     readme.md | 1 +
     1 file changed, 1 insertion(+)
     create mode 100644 readme.md

`git pull` is `git fetch` followed by integrating `origin/main` into your
branch. When your branch has no commits of its own, that is a
fast-forward.

Make it a habit to pull before you start a session with Claude, so that
Claude works on the current code, not on last week's.

## When a push is rejected

If someone pushed to `main` after your last pull, and you also committed,
your push is rejected:

```bash
git push
```

    To ../remote.git
     ! [rejected]        main -> main (fetch first)
    error: failed to push some refs to '../remote.git'
    hint: Updates were rejected because the remote contains work that you do not
    hint: have locally. This is usually caused by another repository pushing to
    hint: the same ref. If you want to integrate the remote changes, use
    hint: 'git pull' before pushing again.
    hint: See the 'Note about fast-forwards' in 'git push --help' for details.

Git refuses to overwrite commits on the remote that you have not seen.
Your branch and `origin/main` have **diverged**: each has a commit the
other does not. `git status` after a fetch says so:

    On branch main
    Your branch and 'origin/main' have diverged,
    and have 2 and 1 different commits each, respectively.
      (use "git pull" if you want to integrate the remote branch with yours)

A plain `git pull` in this state stops and asks you to choose:

    hint: You have divergent branches and need to specify how to reconcile them.
    hint: You can do so by running one of the following commands sometime before
    hint: your next pull:
    hint:
    hint:   git config pull.rebase false  # merge
    hint:   git config pull.rebase true   # rebase
    hint:   git config pull.ff only       # fast-forward only
    ...
    fatal: Need to specify how to reconcile divergent branches.

Two ways to combine them:

- **Merge** (`git pull --no-rebase`): makes a merge commit, as in
  Chapter 7.
- **Rebase** (`git pull --rebase`): sets your unpushed commits aside,
  takes the remote commits, and replays yours on top, so the history stays
  a straight line.

```bash
git pull --rebase
git push
```

    From ../remote
       f8d20c7..8909f28  main       -> origin/main
    Successfully rebased and updated refs/heads/main.
    To ../remote.git
       8909f28..b759f07  main -> main

Rebasing rewrites your *unpushed* commits (they get new hashes), which is
fine because nobody else has them. Conflicts are resolved like a merge
conflict, then `git rebase --continue`. To make one of the two the
default, run one of the `git config` lines from the hint.

::: warn
`git push --force` overwrites the remote branch with yours and deletes the
commits you had not seen, for everyone. Do not use it on `main`. If you
ever need it on your own branch, prefer `git push --force-with-lease`,
which refuses when the remote has commits you have not fetched.
:::

## Never push secrets

Chapter 6 kept `.env` out with `.gitignore`. That protects against
`git add .`; it does not protect against a key typed into a Go file, a
test fixture, a log file copied into the repository, or a prompt that
asked Claude to "just put the token in the config for now".

Before pushing, look at what you are about to send:

```bash
git log --oneline origin/main..main   # the commits you will push
git diff origin/main..main            # every line in them
```

GitHub also scans pushes for known token formats and can block a push
that contains one (its "push protection" feature). Treat that as a last
net, not as the check.

### If you pushed one

Assume it is compromised. Anyone who cloned or fetched, any fork, and any
service that mirrors GitHub may have it, even if you delete it a minute
later. In this order:

1. **Revoke or rotate the secret** where it was issued: create a new API
   key, change the password, revoke the token. This is the only step that
   actually protects you. Do it first.
2. **Check whether it was used**, in the logs of the service it belongs
   to.
3. **Remove it from the code** and load it from the environment or a
   secrets manager instead. Commit and push that.
4. **Stop tracking the file** if a whole file was committed:

   ```bash
   git rm --cached .env
   echo ".env" >> .gitignore
   git add .gitignore
   git commit -m "Stop tracking .env"
   ```

   `git rm --cached` removes the file from the repository and keeps it on
   disk.
5. **Optionally, rewrite history** to remove it from old commits, with a
   tool such as `git filter-repo`, and force-push. This changes every
   later commit hash, and every clone has to be replaced. It does not
   undo step 1's exposure, which is why step 1 comes first.

Step 4 alone is not enough. The old commit still contains the file:

```bash
git log --oneline --all -- .env
git show HEAD~1:.env
```

    81e310e Stop tracking .env
    8bb5dff Add config
    TOKEN=sk-fake-abc

Chapter 27 returns to secrets: how Snipbox reads them, and how to scan a
repository's history for them.

## Asking Claude to do it

With `gh` installed and logged in, Claude can run all of this:

```text
Create a private GitHub repository called snipbox with gh, set it as
origin, and push main. Show me each command before you run it.
```

```text
Fetch from origin and tell me what commits are on origin/main that I do
not have. Do not pull yet.
```

Commands that reach the network, such as `git push` and `gh`, ask for
permission in the default mode. A push is the step where your code leaves
your computer, so it is a good one to keep confirming by hand. Chapter 14
shows how to allow `git status` and `git diff` without asking, while
keeping `git push` behind a prompt.

A remote also unlocks Claude Code features that compare against it. The
`/security-review` command in Chapter 26, for example, reviews your branch
against the default branch of `origin`.

::: try-this
Push your practice repository to a new private repository on GitHub.
Then clone it into a second folder, commit a change there, push, and
bring it into the first folder with `git fetch`, `git log
main..origin/main` and `git pull`.
:::

## More on this chapter

One page goes deeper, with more examples and homework:

- [08a Working with remotes](08a-working-with-remotes.html)

## Homework

The prompts for this chapter are in `exercises/08/prompts.txt`.

::: homework
### Problem 1 — Connect

Set up one way to authenticate (`gh auth login` or an SSH key), create a
private repository on GitHub, and push the Snipbox repository from
Chapter 6 to it. Write down the address of the remote and the command
that proves your login works.

### Problem 2 — Read the status

Explain each message and give the command you would run next:

1. `Your branch is ahead of 'origin/main' by 2 commits.`
2. `Your branch is behind 'origin/main' by 1 commit, and can be fast-forwarded.`
3. `Your branch and 'origin/main' have diverged, and have 2 and 1
   different commits each, respectively.`
4. `Your branch is up to date with 'origin/main'.`, while you know that a
   teammate pushed ten minutes ago.

### Problem 3 — A pushed key

Yesterday a commit with the line `PAYMENT_KEY=sk-fake-live-0042` in
`config.go` was pushed to a public repository. Put these steps in order,
and cross out any that should not be done: rewrite the history with
`git filter-repo`; revoke the key at the payment provider; delete the
repository and create it again; move the key to an environment variable;
check the provider's logs for use of the key; add `config.go` to
`.gitignore`.

### Problem 4 — Rejected

Your `git push` was rejected with `(fetch first)`. Write the commands to
see what is on the remote, combine it with your commits so the history
stays a straight line, and push.

### Challenge — Switch protocol

Your remote is `https://github.com/ana/snipbox.git` and you have just set
up an SSH key. Change the remote to use SSH without cloning again, and
check the result.
:::

Stuck or finished? Open the
[homework solutions page](08-github-solutions.html).
