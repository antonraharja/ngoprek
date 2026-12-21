# 02a. Permissions and sudo

`Permission denied` is the message that you will meet most on a server. Chapter
2 showed how to read `-rw-r-----`. This page shows how Linux decides, why a
command fails although you typed `sudo`, and how to give a program exactly the
files that it needs.

You can try everything on any Ubuntu system. Asterisk is not needed yet.

## Who are you?

```bash
id
```

Output:

    uid=1000(budi) gid=1000(budi) groups=1000(budi),27(sudo)

`budi` is a user and also a group of the same name. The group `sudo` is the
reason that you may use `sudo`. Your list may contain more groups.

Programs have users too. Ubuntu has `www-data` for web servers, and Asterisk
will bring its own, `asterisk`. Nobody logs in with these names. They exist so
that a program can open only its own files. If an attacker takes over Asterisk,
the attacker is `asterisk`, not root.

## How Linux decides

Every file has an owner and a group. Linux asks two questions and stops at the
first "yes":

```flowchart
N a decision 0 0 Are you|the owner?
N b decision 1 0 Are you in|the group?
N c action 2 0 the last three|---
N d action 0 2 the first three|rw-
N e action 1 2 the middle three|r--
E a d label=yes
E a b label=no
E b e label=yes
E b c label=no
```

Only one group of three counts. An owner with `---` cannot read the file, even
if the group may. Root is not asked at all.

The three digits of `chmod` are sums: read is 4, write 2, execute 1.

| Digits | Letters | Typical for |
|---|---|---|
| `644` | `rw-r--r--` | a file that everybody may read |
| `640` | `rw-r-----` | configuration with passwords |
| `600` | `rw-------` | a private key |
| `755` | `rwxr-xr-x` | a program, or an open directory |
| `750` | `rwxr-x---` | a directory for one program |

You can also change one thing and leave the rest: `chmod g+w file` adds writing
for the group, `chmod o-r file` takes reading away from everyone else.

## A file for another user

Make a directory outside your home, and copy the call log there. Then look at
it as another user. `sudo -u www-data` runs one command as `www-data`:

```bash
sudo mkdir /srv/office
sudo install -o budi -g www-data -m 640 exercises/02/calls.log /srv/office/
ls -l /srv/office
```

Output:

    -rw-r----- 1 budi www-data 1668 Dec 12 19:04 calls.log

```bash
sudo -u www-data wc -l /srv/office/calls.log
```

Output:

    40 /srv/office/calls.log

```bash
sudo -u nobody wc -l /srv/office/calls.log
```

Output:

    wc: /srv/office/calls.log: Permission denied

`www-data` is in the group and may read. `nobody` is everyone else. This test is
worth remembering. After Chapter 5, this command tells you whether Asterisk can
read a file:

```bash
sudo -u asterisk cat /etc/asterisk/pjsip.conf
```

If it prints the file, the permissions are not the problem.

## Directories are different

For a directory, the letters mean something else:

| Letter | On a file | On a directory |
|---|---|---|
| `r` | read it | list the names in it |
| `w` | change it | create, rename and delete files in it |
| `x` | run it as a program | go through it to the files inside |

So the right to *delete* a file comes from its directory, not from the file. And
without `x`, nobody gets to the files. We took it away:

```bash
sudo chgrp www-data /srv/office
sudo chmod 640 /srv/office
sudo -u www-data cat /srv/office/calls.log
```

Output:

    cat: /srv/office/calls.log: Permission denied

The file itself still has the right permissions. When a file looks right and
cannot be opened, look at every directory above it. `namei` does that in one
command:

```bash
sudo chmod 750 /srv/office
namei -l ~/exercises/02/calls.log
```

Output:

    f: /home/budi/exercises/02/calls.log
    dr-xr-xr-x root root /
    drwxr-xr-x root root home
    drwxr-x--- budi budi budi
    ...

The third line is the reason why Asterisk cannot read anything in your home
directory: `drwxr-x---` closes it for everyone else. Do not open your home
directory. Copy the file to the place where it belongs.

## `sudo` works, and the command still fails

Three cases look like a broken `sudo`. In all of them, the **shell** does a part
of the work before `sudo` starts, and the shell is still you.

**Writing with `>`.**

```bash
sudo echo hello > /srv/office/note.txt
```

Output:

    -bash: /srv/office/note.txt: Permission denied

`echo` runs as root. But the file after `>` is opened by your shell. `tee`
writes what it receives into a file, and it can run as root:

```bash
echo hello | sudo tee /srv/office/note.txt
```

`sudo tee -a` adds to the end, like `>>`.

**The star.** The directory is now closed for you:

```bash
sudo ls /srv/office
```

Output:

    calls.log  note.txt

```bash
sudo ls /srv/office/*.log
```

Output:

    ls: cannot access '/srv/office/*.log': No such file or directory

Your shell replaces `*.log` with the names of the files, but it may not look into
the directory. So it passes on the star itself, and no file has that name. Give
the whole command to a shell that runs as root:

```bash
sudo sh -c 'ls /srv/office/*.log'
```

Output:

    /srv/office/calls.log

You will need this for the voicemail directory of Asterisk, which is closed in
the same way.

**`cd`.** `sudo cd /srv/office` cannot help: the change would end together with
the command. Use full paths.

## Who owns the new file?

A new file belongs to whoever creates it. With `sudo`, that is root:

| Command | Owner of the result |
|---|---|
| `cp a /srv/office/` | you (if you may write there) |
| `sudo cp a /srv/office/` | root |
| `sudo cp a b`, and `b` exists | unchanged: the owner of `b` |
| `sudo install -o asterisk -g asterisk -m 640 a b` | `asterisk`, always |

That is why this book uses `install`. The result does not depend on what was
there before.

To find files that do not fit, ask `find`:

```bash
sudo cp exercises/02/calls.log /srv/office/copy.log
sudo find /srv/office -type f ! -group www-data
```

Output:

    /srv/office/note.txt
    /srv/office/copy.log

`!` means *not*. `-perm /o=r` finds files that everyone may read. For the
configuration of Asterisk, the result should be empty:

```bash
sudo find /etc/asterisk -type f -perm /o=r
```

::: warn
On the internet, `chmod 777` is a common answer to `Permission denied`. It
allows every user and every program on the server to change the file. For a file
with passwords, that gives away all of them. Find out which user needs the file,
and give it to that user.
:::

::: try-this
Predict the result before you press Enter: can you delete
`/srv/office/calls.log` without `sudo`? You own the file. Look at the directory.
:::

## Homework

::: homework
### Problem 1 — Read and write

1. What are `rw-rw-r--`, `rwx------` and `r--r-----` in digits?
2. A file has `-rw-r----- 1 root asterisk`. Who may change it? Can Asterisk read
   it?
3. A file has `-rw-r--r-- 1 budi budi` and is in the directory
   `drwx------ 2 root root`. Who can read it?

### Problem 2 — The plan of the office

Create `/srv/office/plan.txt` with any text. You may read and write it, the group
`www-data` may only read, everyone else nothing. Prove all three with one command
each.

### Challenge — The secrets of your server

List all files in `/etc` that are *not* readable for everyone. Why are these
closed?
:::

Stuck or finished? Open the
[homework solutions page](02a-permissions-and-sudo-solutions.html).
