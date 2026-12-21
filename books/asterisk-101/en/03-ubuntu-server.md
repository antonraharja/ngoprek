# 03. Ubuntu Server and a fixed address

The phone system needs a computer that is always on and always has the
same address. In this chapter you install Ubuntu Server 26.04 in a
virtual machine, give it the address 192.168.1.12, and set its clock.

A **virtual machine** is a computer simulated by a program. It has its own
disk, memory and network card. If you break it, you delete it and start
again. Installing on a spare PC works the same way from "Install Ubuntu
Server" on: write the ISO file to a USB stick and start the PC from it.

## Download two things

1. **VirtualBox** from <https://www.virtualbox.org/wiki/Downloads>. Choose
   the package for Windows and install it with the default answers.
2. **Ubuntu Server 26.04 LTS** from <https://ubuntu.com/download/server>.
   The result is an ISO file, an image of an installation disc.

LTS means long-term support: the release gets security fixes for five
years.

## Create the virtual machine

In VirtualBox, click **New** and enter:

| Setting | Value |
|---|---|
| Name | `pbx` |
| ISO image | the file you downloaded |
| Unattended installation | off, if it is offered |
| Memory | 2048 MB |
| Processors | 2 |
| Disk | 20 GB |

Then open **Settings**, go to **Network**, and change *Attached to* from
**NAT** to **Bridged Adapter**. Choose the network card your computer uses
for the internet.

::: warn
Do not skip the network setting. With NAT, the virtual machine hides
behind your computer, and phones cannot reach it. With a bridged adapter
it is a device in your network like any other.
:::

## Install Ubuntu Server

Start the machine. The installer uses the keyboard: arrow keys to move,
Space to select, Enter to confirm. Accept what it suggests, except:

- **Your name, server name, username, password.** This book uses `pbx` as
  the server name and `budi` as the username. Use your own username
  wherever you see `budi`.
- **Install OpenSSH server.** Select it. Chapter 4 needs it.
- **Featured server snaps.** Select nothing.

When it finishes, choose **Reboot Now**. If it asks you to remove the
installation medium, press Enter. Then log in with your username and
password. The password does not appear while you type.

Install the updates:

```bash
sudo apt update
sudo apt upgrade
```

## Look at the network

```bash
ip -br address
```

Output:

    lo               UNKNOWN        127.0.0.1/8 ::1/128
    enp0s3           UP             192.168.1.107/24 ...

`lo` is the server talking to itself. `enp0s3` is the network card. Your
name and address can be different. The address came from the router, by a
service called **DHCP**, and it may change after a restart. Phones have
to know where their server is, so it needs an address that stays the
same.

Find the address of the router:

```bash
ip route | grep default
```

Output:

    default via 192.168.1.1 dev enp0s3 proto dhcp src 192.168.1.107 metric 100

The number after `via` is the **gateway**, the way out of your network.

`/24` means that the first 24 bits, the first three numbers, are the same
for every device in this network: 192.168.1.*anything*. Devices with the
same first three numbers reach each other directly.

## Choose an address

You need a free address that the router does not hand out to other
devices:

1. Open the router's settings page in a browser, usually
   `http://` followed by the gateway address. The DHCP settings show the
   range, for example 192.168.1.100 to 192.168.1.200.
2. Choose an address outside that range with the same first three
   numbers. This book uses **192.168.1.12**.
3. Check that nobody answers there: `ping -c 3 192.168.1.12` should
   report `100% packet loss`.

If your network is, for example, 192.168.0.x, choose 192.168.0.12 and
replace the address everywhere in this book.

## Set the fixed address

Ubuntu keeps its network settings in `/etc/netplan/`. Files there are read
in alphabetical order, and a later file overrides an earlier one. The
installer wrote one that starts with `50-cloud-init`. Create a second one:

```bash
sudo nano /etc/netplan/50-office.yaml
```

Type this, with your own card name and addresses. The file is also in
`exercises/03/50-office.yaml`.

```yaml
network:
  version: 2
  ethernets:
    enp0s3:
      dhcp4: false
      addresses:
        - 192.168.1.12/24
      routes:
        - to: default
          via: 192.168.1.1
      nameservers:
        addresses:
          - 192.168.1.1
```

The indentation matters in a YAML file. Use two spaces for each level and
never the Tab key. `nameservers` is the server that translates names such
as `ubuntu.com` to addresses. At home the router does that.

Only root may read the file, otherwise `netplan` complains. Then try it:

```bash
sudo chmod 600 /etc/netplan/50-office.yaml
sudo netplan try
```

`netplan try` switches to the new settings and waits 120 seconds. Press
Enter to keep them. If you do nothing, for example because the connection
is gone, it returns to the old ones.

Check the result:

```bash
ip -br address
ping -c 3 192.168.1.1
ping -c 3 ubuntu.com
```

The first `ping` tests your own network, the second tests the way to the
internet and the translation of names.

::: note
If `ip -br address` shows two addresses on the card, the old one is left
over from before. It disappears after `sudo reboot`.
:::

## Set the clock

The server's clock ends up in call records, voicemail messages and log
files, and the dialplan uses it to decide whether the office is open. Set
your time zone:

```bash
timedatectl list-timezones | grep Asia
sudo timedatectl set-timezone Asia/Jakarta
timedatectl
```

Look for `System clock synchronized: yes` in the output. The server
compares its clock with time servers on the internet, so you do not have
to set it by hand.

## Take a snapshot

VirtualBox can save the state of the machine. Shut it down with
`sudo poweroff`, select it, open **Snapshots** and click **Take**. Name it
`clean server`. If something goes wrong later, you return to this point in
a minute.

::: try-this
Make a file in your home directory with `touch test.txt`, take a second
snapshot, delete the file, then restore the snapshot. Is the file back?
:::

## When it does not work

| What you see | What to check |
|---|---|
| The virtual machine does not start and mentions VT-x or AMD-V | Turn on virtualisation in the BIOS settings of the computer. |
| `ip -br address` shows no address | The network setting in VirtualBox, and the cable or Wi-Fi of the computer. |
| `ping 192.168.1.1` works, `ping ubuntu.com` does not | `nameservers` and `via` in the netplan file. |
| `netplan try` prints an error with a line number | The indentation of that line, and the `/24`. |
| A bridged network over Wi-Fi gives no connection | Some Wi-Fi drivers do not support it. Use a cable. |

## Homework

::: homework
### Problem 1 — Draw your network

On paper, draw the router, your computer, the virtual machine and your
phone. Write the address of each next to it. Mark which addresses are
fixed and which come from DHCP.

### Problem 2 — Find the mistakes

The file `exercises/03/homework/01-find-the-mistakes.yaml` should give a
server the address 192.168.1.12 with the router 192.168.1.1. It has four
mistakes. Find them by reading, without trying the file.

### Challenge — Same network or not?

Which of these can a server at 192.168.1.12/24 reach without the router?

1. 192.168.1.200
2. 192.168.2.12
3. 10.0.0.12
4. 192.168.1.1
:::

Stuck or finished? Open the
[homework solutions page](03-ubuntu-server-solutions.html).
