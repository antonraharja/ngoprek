# 02a. Permissions and sudo — Homework solutions

Try every problem on your own first. To test a permission, use `sudo -u` and the
name of a user. Root can read everything, so a test with plain `sudo` shows
nothing.

## Problem 1 — Read and write

**Problem.** Translate three permissions, and judge two files.

**How to think about it.** Add 4, 2 and 1 in each group of three. For the files,
first find out which group of three counts for the user. Then check the directory.

**Worked solution.**

1. `664`, `700` and `440`.
2. Only root may change it. Asterisk can read it if it runs as a user in the group
   `asterisk`. It cannot write to it.
3. Only root. The file is open, but the directory lets nobody else through, not
   even `budi`, who owns the file.

**Common mistakes.** Looking only at the file in number 3.

## Problem 2 — The plan of the office

**Problem.** Three kinds of users, three different rights.

**How to think about it.** Owner `rw-`, group `r--`, everyone else `---`: that is
640. `install` sets everything in one step.

**Worked solution.**

```bash
nano plan.txt
```

```bash
sudo chmod 755 /srv/office
sudo install -o budi -g www-data -m 640 plan.txt /srv/office/plan.txt
echo "my line" >> /srv/office/plan.txt
sudo -u www-data cat /srv/office/plan.txt
echo "one more line" | sudo -u www-data tee -a /srv/office/plan.txt
```

Output:

    /srv/office/plan.txt: Permission denied (os error 13)

```bash
sudo -u nobody cat /srv/office/plan.txt
```

Output:

    cat: /srv/office/plan.txt: Permission denied

Why the second command? After the examples, the directory has
`drwxr-x--- root www-data`. You own the file, but you could not get to it. And
`nobody` would fail because of the directory, so the last test would say nothing
about the file.

**Common mistakes.** Testing with `sudo -u www-data echo x >> /srv/office/plan.txt`.
It is your own shell that writes there, so the test says nothing about `www-data`.

## Challenge — The secrets of your server

**Problem.** Find the files that are closed for everyone else.

**How to think about it.** `-perm /o=r` means "readable for others". You want the
opposite, and `!` turns a condition around.

**Worked solution.**

```bash
sudo find /etc -type f ! -perm /o=r
```

Output:

    /etc/gshadow
    /etc/shadow
    /etc/sudoers
    ...

`shadow` and `gshadow` contain the encrypted passwords of the users, `sudoers` the
rules of who may become root. After Chapter 5, the files in `/etc/asterisk` are in
this list as well.

**Common mistakes.** Leaving out `sudo`. Then `find` cannot look into closed
directories. It says `Permission denied` for each, and their files are missing in
the list.

## Done?

Tidy up with `sudo rm -r /srv/office`. The next page takes log files apart:
[02b](02b-pipes-and-filters.html).
