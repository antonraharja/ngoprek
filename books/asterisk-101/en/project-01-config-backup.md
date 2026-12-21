# Part 2 mini-project: Configuration backup

Everything that makes this server *your* phone system is in
`/etc/asterisk`. In this project you write a script that packs it into
one file, and you copy that file to another computer.

## What to build

A shell script that is called with the name of a folder:

```bash
cd ~/projects/01-config-backup
sudo bash starter.sh /var/backups/asterisk
```

Output:

    wrote /var/backups/asterisk/asterisk-2026-12-12-0830.tar.gz: 109 files, 176K

Requirements:

- It stops with an error message if the folder is missing or not given.
- The file name contains the date and the time.
- The archive contains `etc/asterisk` with all subdirectories.
- Only root can read the archive. It contains passwords.
- It checks that the archive can be read.
- It deletes its own archives that are older than 30 days, and nothing
  else.
- It writes one line about the result to the system log.

## Files

In `projects/01-config-backup/`:

- `projects/01-config-backup/starter.sh`: the beginning, with TODO
  comments.
- `projects/01-config-backup/finished.sh`: a working version. Look after
  you have tried.

Create the folder for the backups first:

```bash
sudo install -d -m 700 /var/backups/asterisk
```

## Hints

- `tar -czf FILE -C / etc/asterisk` creates a compressed archive. `-C /`
  means: go to `/` first, so that the paths inside do not start with `/`.
- `tar -tzf FILE` lists the contents. It fails if the file is damaged.
- `umask 077` near the top makes every new file readable by its owner
  only.
- `date +%F-%H%M` prints `2026-12-12-0830`.
- `find FOLDER -maxdepth 1 -name 'asterisk-*.tar.gz' -mtime +30` lists old
  archives. Look at the list before you add `-delete`.
- `logger -t asterisk-backup "text"` writes to the system log. Read it with
  `journalctl -t asterisk-backup`.

## Run it every night

`cron` starts programs at fixed times. Put the script in its place and
open root's table:

```bash
sudo install -m 700 starter.sh /usr/local/sbin/asterisk-backup
sudo crontab -e
```

Add one line. It means: at minute 30 of hour 2, every day.

    30 2 * * * /usr/local/sbin/asterisk-backup /var/backups/asterisk

## Copy it somewhere else

A backup on the same disk does not survive a broken disk. `budi` may not
read the archives, so let `sudo` read the file and send it through SSH.
On your own computer:

    ssh -t pbx "sudo cp /var/backups/asterisk/asterisk-2026-12-12-0830.tar.gz /home/budi/ && sudo chown budi: /home/budi/asterisk-*.tar.gz"
    scp pbx:asterisk-2026-12-12-0830.tar.gz .
    ssh pbx "rm asterisk-*.tar.gz"

The file contains the passwords of all phones. Do not put it in a shared
folder.

## Test the way back

A backup is proven when you have restored it:

```bash
sudo systemctl stop asterisk
sudo mv /etc/asterisk /etc/asterisk.broken
sudo tar -xzf /var/backups/asterisk/asterisk-2026-12-12-0830.tar.gz -C /
sudo systemctl start asterisk
```

Make a call. If it works, delete `/etc/asterisk.broken`.

## What you cannot use yet

Voicemail messages and recorded prompts are stored in other directories.
They do not exist yet. Come back after Chapter 28 and add them.

## Done?

When the script has run by itself at night, and you have restored an
archive once, continue with Part 3:
[Chapter 9](09-writing-a-dialplan.html).
