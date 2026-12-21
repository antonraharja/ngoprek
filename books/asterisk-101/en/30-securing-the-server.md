# 30. Securing the server

A phone server can spend money. That makes it an interesting target.
Programs search the whole internet for SIP servers, try passwords, and
within minutes of a success they start calls to expensive numbers,
usually at night or on a weekend. This chapter closes every door you do
not need.

## Three layers

| Layer | Question | Where |
|---|---|---|
| Firewall | Who can reach the server at all? | `ufw` |
| Asterisk | What does it offer, and to whom? | modules, passwords, contexts |
| Money | How much can be lost at worst? | limits, at your provider too |

No layer is perfect. Together they are good enough that an attacker
moves on.

## What is listening?

```bash
sudo ss -lntup | grep asterisk
```

Each line is a port on which Asterisk accepts traffic. After the
installation there is one you never asked for:

| Port | Protocol |
|---|---|
| 5060/udp | SIP. Needed. |
| 4569/udp | IAX2, an older way to connect Asterisk servers. Not needed. |
| 127.0.0.1:5038 | The manager interface. Only reachable from the server itself. |

Each comes from a **module**, a part of Asterisk that is loaded at the
start. Other modules wait for a configuration file before they open a
port. What is not loaded cannot be attacked. `exercises/30/modules.conf`:

```ini
[modules]
autoload=yes

; Other phone protocols. Each one opens a network port.
noload = chan_iax2.so
noload = chan_unistim.so
noload = chan_ooh323.so
noload = chan_motif.so
noload = pbx_dundi.so

; Other dialplan languages. Their sample files add contexts we never wrote.
noload = pbx_ael.so
noload = pbx_lua.so

; The same voicemail application twice: keep app_voicemail.so.
noload = app_voicemail_odbc.so
noload = app_voicemail_imap.so

; Sound cards: a server has no headset.
noload = chan_alsa.so
noload = chan_console.so

; Packet capture export and databases that are not set up.
noload = res_hep.so
noload = res_hep_pjsip.so
noload = res_hep_rtcp.so
noload = cdr_pgsql.so
noload = cdr_radius.so
noload = cdr_tds.so
noload = cel_pgsql.so
noload = cel_radius.so
noload = cel_tds.so
noload = cdr_sqlite3_custom.so
noload = cel_sqlite3_custom.so
noload = res_config_pgsql.so
noload = res_config_ldap.so
```

`autoload=yes` loads everything, and `noload` makes exceptions. Not all
of them are about ports. `pbx_ael` and `pbx_lua` load example dialplans
that came with the package, with contexts you never wrote.
`app_voicemail_odbc` is the line from Chapter 28.

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/30/modules.conf /etc/asterisk/
sudo systemctl restart asterisk
sudo ss -lntup | grep asterisk
```

Compare with the list you made in Chapter 5. 5060 and 5038 remain. One or
two UDP ports with high, random numbers also remain. Asterisk uses them to
*send* requests, for example for names. The firewall closes them to the
outside.

::: note
If you use a DAHDI card or IAX2, remove the line that switches off its
module.
:::

## The firewall

`ufw` is Ubuntu's simple firewall. `exercises/30/firewall.sh` sets it up:

```bash
set -eu

LAN=192.168.1.0/24
PROVIDER=192.168.1.22

ufw default deny incoming
ufw default allow outgoing

# SSH, only from the office.
ufw allow from "$LAN" to any port 22 proto tcp comment 'SSH from the office'

# SIP, from the office phones and from the provider.
ufw allow from "$LAN" to any port 5060 proto udp comment 'SIP from the office'
ufw allow from "$PROVIDER" to any port 5060 proto udp comment 'SIP from the provider'

# Audio. The ports are the ones in rtp.conf (Chapter 16).
ufw allow 10000:10200/udp comment 'RTP'

ufw logging low
ufw enable
ufw status verbose
```

The first rule forbids everything that comes in. The others are
exceptions:

- SSH and SIP only from the office network.
- SIP from the provider. If the provider uses several addresses, add a rule
  for each.
- The audio ports from everywhere, because the provider often sends sound
  from a different address than SIP. These ports only listen while a call
  is running.

Adapt the two addresses at the top, then run it:

```bash
nano exercises/30/firewall.sh
```

```bash
sudo bash exercises/30/firewall.sh
```

::: warn
If you are connected with SSH from outside `LAN`, the script locks you out.
Check the address twice. Keep a second SSH window open until you have
tested a new login.
:::

`sudo ufw status numbered` lists the rules, `sudo ufw delete 3` removes
number 3. Rejected packets are in the log:
`sudo journalctl -k | grep UFW`.

## Phones outside the office

Colleagues at home have addresses that change. You have two choices:

1. A **VPN**, for example WireGuard. The phone or laptop becomes part of
   the office network, and the firewall stays closed. Prefer this one.
2. Open the port for encrypted SIP, 5061, to everybody, and protect it with
   the next two chapters.

Never open 5060/udp to the whole internet.

## Passwords

```bash
sudo grep -rnE '^[^;]*CHANGE-ME' /etc/asterisk
```

The result must be empty. For every account:

- at least 16 random characters: `openssl rand -base64 18`
- a different one for each phone
- not stored in a shared document

Nobody has to remember these passwords. They are typed into a phone once.

Also check who may read the configuration. It contains all of them:

```bash
sudo chmod -R o-rwx /etc/asterisk
```

## The dialplan is part of the security

Ask these questions about your own dialplan:

1. Which contexts can a call from outside reach? `from-provider`, the voice
   menu and everything they include must not contain a context that starts
   with `out-`.
2. Which phones can call other countries? Do they really have to?
3. How many outside calls can run at once? `MAX_OUTSIDE_CALLS` is the limit
   of your loss per minute.
4. Can somebody forward a phone to an outside number? In Chapter 13 the
   pattern prevents it.
5. What can the phone in the lobby do?

## Limit the loss

Some things only your provider can do:

- Block other countries, or allow only those you need.
- Set a limit for the amount of money per day.
- Use prepaid credit. When it is used up, it stops.
- Send a message when a limit is reached.

Set them up even if you trust your configuration.

## Keep it current

```bash
sudo apt update
sudo apt upgrade
```

Ubuntu installs security updates for its main packages by itself every day
(`unattended-upgrades`). Do not rely on this for Asterisk. It is in the part
of Ubuntu named *universe*, which the community looks after, and fixes may
come late or only with Ubuntu Pro. So run the two commands regularly, and
read the security advisories of the Asterisk project at
<https://github.com/asterisk/asterisk/security/advisories> once a month. If
one concerns a module you do not use, switch the module off.

An update of Asterisk restarts it and ends running calls. Choose a quiet
hour, and reboot when `/var/run/reboot-required` exists.

::: try-this
Switch off the firewall for a moment with `sudo ufw disable` and look at
your server from another computer in the network. Install `nmap` there, and run
`sudo nmap -sU -p 4569,5060 192.168.1.12`. Turn it on again and repeat. Only scan
computers that belong to you.
:::

## Homework

::: homework
### Problem 1 — Read the rules

`firewall.sh` was run without changes. Decide for each whether it is
allowed:

1. A phone with the address 192.168.1.101 registers on 5060/udp.
2. Somebody in a café tries SSH.
3. The provider at 192.168.1.22 sends an incoming call.
4. A phone in the office opens the web page of the router.

### Problem 2 — Find the hole

A colleague has written this context. What can a caller from outside do,
and how do you repair it?

    [from-provider]
    include = office
    exten = 02100001000,1,Goto(ivr-main,s,1)

### Challenge — Your own list

Write a checklist of ten lines for your server that you can go through in
ten minutes. For each line, note the command and the result you expect.
You will need it for the final project.
:::

Stuck or finished? Open the
[homework solutions page](30-securing-the-server-solutions.html).
