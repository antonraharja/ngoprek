# 02. The Linux command line

An Asterisk server has no desktop and no mouse. You type commands, and
you change text files. This chapter covers the commands used in this
book. You do not have to remember them all: come back here when you need
one.

You can practise in any Linux terminal. If you have none yet, read this
chapter once and go on. Come back for the homework after Chapter 4, when the
server is ready and the exercise files are on it.

Commands are in blocks that you can copy and paste as they are. What a
command prints follows under **Output:**. What you type into a program
that is already running, such as the Asterisk console, is under
**Input:**.

## Files and directories

| Command | What it does |
|---|---|
| `pwd` | Prints the directory you are in. |
| `ls` | Lists the files. `ls -l` adds owner, size and date. |
| `cd name` | Goes into the directory `name`. `cd ..` goes up, `cd` goes home. |
| `mkdir name` | Creates a directory. `mkdir -p a/b` creates every missing level. |
| `cp a b` | Copies a file. `cp -r` copies a directory. |
| `mv a b` | Moves or renames. |
| `rm a` | Deletes a file. `rm -r` deletes a directory and all it contains. |
| `cat a` | Prints a whole file. |
| `less a` | Shows a file page by page. Arrow keys scroll, `/` searches, `q` quits. |

A path that starts with `/` counts from the top of the system. Any other
path counts from the directory you are in. `~` is your home directory.

These directories matter on an Asterisk server:

| Directory | Contents |
|---|---|
| `/etc/asterisk` | The configuration files. You will work here most. |
| `/var/log/asterisk` | Log files and call records. |
| `/var/lib/asterisk` | The small internal database, your own recordings and music. |
| `/var/spool/asterisk` | Voicemail messages and recorded calls. |
| `/usr/share/asterisk/sounds` | The spoken messages that come with Asterisk. |

::: warn
Linux has no recycle bin. A file deleted with `rm` is gone. Before
`rm -r`, run `ls` with the same path and look at what you are about to
delete.
:::

## Doing things as administrator

Normal users may not change the system. Put `sudo` in front of a command
to run it as the administrator, called **root**:

```bash
sudo systemctl restart asterisk
```

The first time, it asks for your own password. Use `sudo` only for
commands that need it.

Each file has an owner, a group, and permissions:

```bash
ls -l /etc/asterisk/pjsip.conf
```

Output:

    -rw-r----- 1 asterisk root 90196 Aug 29  2025 /etc/asterisk/pjsip.conf

Read the first column in groups of three after the first character. The
owner (`asterisk`) may read and write, `rw-`. The group may read, `r--`.
Everyone else may do nothing, `---`. That is right for a file that will
contain passwords.

- `sudo chown asterisk:asterisk file` changes the owner and the group.
- `sudo chmod 640 file` sets the permissions shown above: 6 is read and
  write, 4 is read, 0 is nothing.
- `sudo install -o asterisk -g asterisk -m 640 a b` copies `a` to `b` and
  sets owner, group and permissions in one step. This book uses it often.

## Editing a file

`nano` is a small editor that shows its keys at the bottom of the screen:

```bash
sudo nano /etc/asterisk/pjsip.conf
```

| Key | What it does |
|---|---|
| Ctrl+O, Enter | Saves. |
| Ctrl+X | Quits. |
| Ctrl+W | Searches. |
| Ctrl+K, Ctrl+U | Cuts a line, pastes it. |
| Alt+U | Undoes the last change. |

If you know `vim`, use that.

## Filtering text

Log files have thousands of lines. These commands pick out the ones you
need:

| Command | What it does |
|---|---|
| `grep word file` | Prints the lines that contain `word`. `-i` ignores case, `-v` prints the lines *without* it, `-c` counts. |
| `head -n 20 file` | Prints the first 20 lines. |
| `tail -n 20 file` | Prints the last 20 lines. |
| `tail -f file` | Keeps printing new lines as they are written. Ctrl+C stops. |
| `cut -d';' -f2` | Prints column 2, with `;` between columns. |
| `sort` | Sorts lines. `-n` by number, `-r` reversed. |
| `uniq -c` | Counts equal lines that follow each other. |
| `wc -l` | Counts lines. |

The **pipe**, `|`, sends the output of one command into the next. `>`
writes output to a file and replaces what was there. `>>` adds to it.

The file `exercises/02/calls.log` has one line per call: date and time,
caller, called number, result, and seconds of talking, separated by `;`.

```bash
head -n 3 exercises/02/calls.log
```

Output:

    2026-12-07 08:03:23;5502;5501;BUSY;0
    2026-12-07 08:12:00;5502;5503;ANSWERED;383
    2026-12-07 08:24:07;5503;5501;ANSWERED;142

How many calls were answered?

```bash
grep -c ANSWERED exercises/02/calls.log
```

Output:

    25

Who made the most calls?

```bash
cut -d';' -f2 exercises/02/calls.log | sort | uniq -c | sort -rn
```

Output:

         14 5503
         12 5502
          9 5501
          5 5504

Read that command from left to right: take column 2, sort it so that
equal numbers are next to each other, count them, then sort the counts
from high to low. This pattern solves many questions about log files.

::: try-this
Change the column in the last command so that it shows which number was
*called* the most. Then change it again to count the results.
:::

## Programs that run in the background

Asterisk is a **service**: it starts with the server and runs without a
window. `systemctl` controls services:

| Command | What it does |
|---|---|
| `systemctl status asterisk` | Shows whether it runs. `q` quits. |
| `sudo systemctl restart asterisk` | Stops and starts it. Ends all calls. |
| `sudo systemctl stop asterisk` | Stops it. |
| `sudo systemctl enable asterisk` | Starts it with the server from now on. |
| `journalctl -u asterisk` | Shows what the service manager logged about it. |

## Installing software

```bash
sudo apt update
sudo apt install unzip
```

`apt update` downloads the current list of packages. `apt install`
installs one. `sudo apt upgrade` installs newer versions of everything
that is installed, including security fixes.

## Getting help

`man grep` opens the manual of `grep`. Most commands also explain
themselves with `--help`.

Three keys save a lot of typing. **Tab** completes the name of a file or
command. The **up arrow** brings back earlier commands. **Ctrl+C** stops
the command that is running.

## More on this chapter

Two pages go deeper, with more examples and homework. Read them after the
homework below, or come back to them later:

- [02a Permissions and sudo](02a-permissions-and-sudo.html)
- [02b Pipes and filters](02b-pipes-and-filters.html)

## Homework

Use `exercises/02/calls.log` for all problems. Each can be solved with one
line of commands.

::: homework
### Problem 1 — Missed calls

Print only the calls that were not answered (`NO ANSWER`). How many are
there?

### Problem 2 — One phone

How many calls did 5503 *make*? Careful: 5503 also appears as the called
number.

### Problem 3 — A busy day

Count the calls of each date.

### Challenge — The longest call

Print the line of the call with the most seconds of talking. `sort` can
sort by a column: `-t';'` sets the separator and `-k5` the column.
:::

Stuck or finished? Open the
[homework solutions page](02-linux-command-line-solutions.html).
