# 04. Remote access with SSH

The window of the virtual machine is small and cannot copy and paste. A
real server may be in a locked room, or in another city. **SSH** (Secure
Shell) gives you the command line of the server in a window on your own
computer. Everything that travels between the two is encrypted.

## Log in

Windows 10 and 11, macOS and Linux all include the `ssh` command. On
Windows, open **Terminal** or **PowerShell** and type:

```bash
ssh budi@192.168.1.12
```

`budi` is the username on the server, 192.168.1.12 its address. The first
time, it asks whether you trust this server:

    The authenticity of host '192.168.1.12 (192.168.1.12)' can't be established.
    ED25519 key fingerprint is SHA256:...
    Are you sure you want to continue connecting (yes/no/[fingerprint])?

Type `yes`. Your computer remembers the fingerprint, and warns you if a
different server answers at this address later. Then type your password.
The prompt changes to `budi@pbx`: commands now run on the server. `exit`
closes the connection.

::: note
If you reinstall the server, its fingerprint changes and `ssh` refuses to
connect. Remove the old one with `ssh-keygen -R 192.168.1.12`.
:::

From now on, the commands in this book are typed on the server, through
SSH.

### Is it really my server?

Most people type `yes` without looking. You can check. Log in on the
screen of the virtual machine and print the fingerprint there:

```bash
ssh-keygen -lf /etc/ssh/ssh_host_ed25519_key.pub
```

Output:

    256 SHA256:HmpUHxmQ62DL3sEKZaDyDQHU60XtH9LkVBZMQydRGx8 root@pbx (ED25519)

It must be the same as the one `ssh` shows before your `yes`. If it
changes later, `ssh` refuses to connect:

    @    WARNING: REMOTE HOST IDENTIFICATION HAS CHANGED!     @
    ...
    The fingerprint for the ED25519 key sent by the remote host is
    SHA256:HmpUHxmQ62DL3sEKZaDyDQHU60XtH9LkVBZMQydRGx8.
    ...
    Host key verification failed.

There are harmless reasons: you reinstalled the server, or another machine
now has this address. If neither is true, do not remove the old
fingerprint and do not type your password. Compare on the server's own
screen first.

## A key instead of a password

A password can be guessed. Servers on the internet receive login attempts
all day. A **key pair** is stronger and more comfortable:

- The **private key** stays on your computer. Never give it to anybody.
- The **public key** goes on the server. It is not a secret.

The server lets in whoever can prove to have the private key. Create a
pair on your own computer:

    ssh-keygen -t ed25519

Press Enter to accept the file name. Then type a **passphrase**, a
password that protects the key if somebody copies the file.

Put the public key on the server. On Windows, in PowerShell:

    type $env:USERPROFILE\.ssh\id_ed25519.pub | ssh budi@192.168.1.12 "mkdir -p .ssh && cat >> .ssh/authorized_keys && chmod 700 .ssh && chmod 600 .ssh/authorized_keys"

On macOS and Linux:

    ssh-copy-id budi@192.168.1.12

Log in again. `ssh` now asks for the passphrase of the key, not for the
password of the server.

## When the key does not work

Your computer only says this, whatever the reason is:

    budi@192.168.1.12: Permission denied (publickey,password).

The server does not tell a stranger more. The reason is in its own log. Log
in with the password or on the server's screen, and run
`journalctl -u ssh -n 20`. For example:

    Authentication refused: bad ownership or modes for file /home/budi/.ssh/authorized_keys
    Connection closed by authenticating user budi 192.168.1.101 port 40386 [preauth]

We caused each of these mistakes once:

| In the log of the server | The mistake |
|---|---|
| `bad ownership or modes for file .../authorized_keys` | Others may write to the file. `chmod 600 .ssh/authorized_keys` |
| `bad ownership or modes for directory /home/budi` | Others may write to the home directory. `chmod 750 /home/budi` |
| `Could not open user 'budi' authorized keys ...: Permission denied` | The file belongs to `root`, because it was created with `sudo`. `sudo chown budi:budi .ssh/authorized_keys` |
| `Invalid user bodi` | The username is misspelled. |
| only `Connection closed by authenticating user budi` | The server does not know the key. It was never copied, or the line was broken into several when it was pasted. |

The second one surprises people: the file is fine, but whoever may write to
the directory could put another file in its place. So `ssh` refuses.

One mistake is on your side. If others may read the *private* key, `ssh` says
`UNPROTECTED PRIVATE KEY FILE!` and does not use it.
`chmod 600 ~/.ssh/id_ed25519` helps on macOS and Linux.

To see which key your computer offers, add `-v`:

    ssh -v budi@192.168.1.12
    ...
    debug1: Offering public key: /home/budi/.ssh/id_ed25519 ED25519 SHA256:xvq3jTR0...
    debug1: Server accepts key: /home/budi/.ssh/id_ed25519 ED25519 SHA256:xvq3jTR0...

Without the second `debug1` line, the server does not accept the key.

::: note
After several failed attempts, the answer changes to
`Connection closed by 192.168.1.12 port 22`, even if you have corrected the
mistake. The server makes your address wait. In our test it was 18 seconds after
the fourth failure. Its log says `penalty: failed authentication`. Wait a
minute and try again.
:::

## A short name

Typing the address every time is not necessary. On your own computer,
create the file `config` (no extension) in the folder `.ssh` of your home
folder, with this content from `exercises/04/ssh-config.txt`:

    Host pbx
        HostName 192.168.1.12
        User budi
        IdentityFile ~/.ssh/id_ed25519

Now `ssh pbx` is enough.

::: warn
Notepad likes to save the file as `config.txt`, which `ssh` ignores. In
the save dialog, choose *All files* as the type.
:::

## Copy files

`scp` copies files over SSH. The part before the colon is the server, the
part after it the path there. Run these on your own computer:

    scp pjsip.conf pbx:              (from your computer to the server)
    scp pbx:/etc/hostname .          (from the server to your computer)
    scp -r exercises pbx:            (a whole folder)

Download the exercise files of this book from the
[first page](../index.html), unpack the zip file, open a terminal in that
folder and copy them to the server:

    scp -r exercises projects pbx:

On the server, `ls` should now list `exercises` and `projects`. The
commands in the coming chapters start from your home directory and use
these folders.

`scp` logs in as `budi`, who may not write to `/etc/asterisk`. That is why
files go to the home directory first, and from there to their place with
`sudo install`.

## Turn off password logins

When the key works, passwords are no longer needed. The file
`exercises/04/10-keys-only.conf` turns them off:

```ini
PasswordAuthentication no
KbdInteractiveAuthentication no
PermitRootLogin no
```

On the server:

```bash
sudo install -m 644 exercises/04/10-keys-only.conf /etc/ssh/sshd_config.d/
sudo sshd -t
sudo systemctl reload ssh
```

`sshd -t` checks the configuration. No output means no errors.

::: warn
Keep this window open. Open a second one and check that `ssh pbx` still
works. If it does not, use the first window to delete the file and reload
again. With a virtual machine you can always log in on its own screen. On
a server in another city you cannot.
:::

### Why the file name starts with 10

`sshd` reads the files in `sshd_config.d` in alphabetical order, and
the **first** value it finds for an option wins. The Ubuntu installer may have
put a file there named `50-cloud-init.conf`, with the line
`PasswordAuthentication yes`. We tried both orders:

| Your file | Also there | Passwords |
|---|---|---|
| `10-keys-only.conf` | `50-cloud-init.conf` | off |
| `90-keys-only.conf` | `50-cloud-init.conf` | **on** |

In the second case, `sshd -t` reports nothing, because both files are correct.
`sshd -T`, with a capital T, prints the values that are used:

```bash
sudo sshd -T | grep -E '^(passwordauth|permitroot)'
```

Output:

    permitrootlogin no
    passwordauthentication no

A misspelled option is an error, and `sshd -t` names the file and the line:

```bash
sudo sshd -t
```

Output:

    /etc/ssh/sshd_config.d/20-typo.conf: line 1: Bad configuration option: PasswordAuthentification
    /etc/ssh/sshd_config.d/20-typo.conf: terminating, 1 bad configuration options

Correct it before you reload.

## See who tried to get in

Every login is recorded:

```bash
journalctl -u ssh | grep -E 'Accepted|Failed|Invalid'
```

Run it, then try to log in with a wrong username and run it again. You
will read logs like this one for Asterisk as well, in Chapter 14 and
Chapter 32.

## Homework

This chapter has no solutions page. You know it works when it works.

::: homework
### Problem 1 — There and back

Write a text file on your computer, copy it to the server, add a line to
it there with `nano`, and copy it back.

### Problem 2 — Your backup key

What happens if your computer breaks and the key is gone? Find a way back
into the server *before* you need it, and write it down.

### Challenge — Log in from your phone

Install an SSH app on your mobile phone, create a key *in the app*, and
add its public key to `.ssh/authorized_keys` on the server. The file holds
one key per line. Do not copy the private key of your computer to the
phone: if the phone is lost, you want to delete one line, not replace
every key.
:::

Continue with the [Part 1 project](project-00-office-plan.html).
