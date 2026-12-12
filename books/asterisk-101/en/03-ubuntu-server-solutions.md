# 03. Ubuntu Server and a fixed address — Homework solutions

Try every problem on your own first, then compare.

## Problem 1 — Draw your network

**Problem.** Draw your network with the address of each device.

**How to think about it.** Every device gets its address in one of two
ways: somebody typed it in, or the router handed it out. Windows shows
its address with `ipconfig`, a mobile phone in the details of the Wi-Fi
connection.

**Worked solution.** For the network in this book:

| Device | Address | How |
|---|---|---|
| Router | 192.168.1.1 | fixed |
| Virtual machine `pbx` | 192.168.1.12 | fixed |
| Computer | 192.168.1.104 | DHCP |
| Mobile phone | 192.168.1.101 | DHCP |

**Common mistakes.** Drawing the virtual machine *behind* the computer.
With a bridged adapter it is connected to the router like the others.

## Problem 2 — Find the mistakes

**Problem.** Find four mistakes in a netplan file.

**How to think about it.** Go through the file line by line and ask two
questions: is the value right, and is it indented under the right name?

**Worked solution.**

1. `dhcp4: true` asks the router for an address as well. It must be
   `false`.
2. `192.168.1.12` has no prefix length. It must be `192.168.1.12/24`.
3. The gateway `192.168.0.1` is in a different network. It must be
   `192.168.1.1`.
4. `addresses` below `nameservers` is at the same level as
   `nameservers`. It belongs inside it, two spaces further in.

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

**Common mistakes.** Missing number 4. The file looks tidy, but it now has
two `addresses` lists for the card, and an empty `nameservers`.

`netplan` finds the second and the fourth one for you, one at a time. The third is worse: the file is
valid, and the server simply has no way out.

## Challenge — Same network or not?

**Problem.** Which addresses can 192.168.1.12/24 reach without the
router?

**How to think about it.** `/24` means the first three numbers must be
equal.

**Worked solution.** 1 and 4. The others start with 192.168.2 and 10.0.0,
so packets to them go to the router first.

**Common mistakes.** Leaving out number 4 because it *is* the router. The
server reaches the router directly. Without that, it could not reach
anything else either.

## Done?

If `ip -br address` shows your fixed address after a restart, continue
with [Chapter 4](04-remote-access-ssh.html).
