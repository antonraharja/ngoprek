# 31. Encrypted calls

SIP and RTP are sent in the clear. Anybody who can read the traffic, in
the Wi-Fi of a café or on a switch in the office, can see who calls whom
and listen to the call. In this chapter you encrypt both.

## Two parts again

| Traffic | Encrypted version | What it hides |
|---|---|---|
| SIP | **TLS**, the same as for `https://` | numbers, names, who calls whom |
| RTP | **SRTP** | the sound |

You need both. SRTP uses a key, and this key is in the SDP of the SIP
message. If SIP is not encrypted, everybody can read the key.

## A certificate

With TLS, the server proves who it is with a **certificate**. The phone
checks that a **certificate authority** (CA) has signed it. A server in an
office network with an address such as 192.168.1.12 cannot get a
certificate from a public CA, so you make your own:

1. A CA with a key that you keep secret. Its certificate `ca.crt` goes on
   each phone.
2. A certificate for the server, signed by your CA.

`exercises/31/make-certs.sh` does both with `openssl`:

```bash
sudo bash exercises/31/make-certs.sh 192.168.1.12
sudo openssl x509 -in /etc/asterisk/keys/asterisk.crt -noout -subject -issuer -ext subjectAltName
```

Output:

    subject=CN=192.168.1.12
    issuer=CN=Office Phone CA
    X509v3 Subject Alternative Name:
        IP Address:192.168.1.12

The address in the certificate must be exactly what the phones use as the
server. If they use a name, run the script with the name.

::: warn
Whoever has `ca.key` can create certificates that your phones trust. Copy
it to a USB stick, put that in a drawer, and delete the file from the
server. The certificate of the server is valid for 825 days. Write the date
into your calendar. To renew it, copy `ca.key` back and run the script
again. It keeps the CA, so the phones need nothing new. Then restart
Asterisk and delete `ca.key` again.
:::

If your server has a public name, a certificate from a public CA such as
Let's Encrypt is simpler, because the phones know it already.

## Asterisk

`exercises/31/pjsip.conf` has a second transport:

```ini
[transport-tls]
type=transport
protocol=tls
bind=0.0.0.0:5061
cert_file=/etc/asterisk/keys/asterisk.crt
priv_key_file=/etc/asterisk/keys/asterisk.key
method=tlsv1_2
```

and two new lines in the template `[phone]`:

    transport=transport-tls
    media_encryption=sdes

`sdes` is the way of exchanging the key in SDP. Phones that do not
encrypt get no call any more. The trunk to the provider is not based on
`[phone]` and keeps using UDP.

The firewall does not know the new port yet:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/31/pjsip.conf /etc/asterisk/
sudo ufw allow from 192.168.1.0/24 to any port 5061 proto tcp comment 'SIP over TLS from the office'
sudo systemctl restart asterisk
```

If you added settings to your own `pjsip.conf`, for NAT or video, put them
into the new file as well.

## The phones

Copy `ca.crt` to your computer. It is not a secret:

    ssh pbx "cat /etc/asterisk/keys/ca.crt" > ca.crt

This fails if `budi` may not enter the directory. Then run
`sudo cp /etc/asterisk/keys/ca.crt /home/budi/` on the server first, and
copy it from there with `scp`.

On each phone:

1. Install `ca.crt` as a trusted certificate. Where this is depends on the
   phone: on a desk phone, in its web page under *security* or *trusted
   certificates*. Linphone on a computer uses the file named in its
   settings or the certificates of the operating system.
2. Transport: **TLS**, port 5061.
3. Media encryption: **SRTP**, and *mandatory* if there is such an option.

Check on the server:

```bash
sudo asterisk -rx "pjsip show contacts"
```

Output:

      Contact:  101/sip:ph101@192.168.1.101:48505;transport=TL e722db11f9 Avail        10.678

`transport=TLS` (cut off here) shows that the phone came through the
encrypted door.

When all phones use TLS, close the old door for them. The provider keeps
its own rule:

```bash
sudo ufw delete allow from 192.168.1.0/24 to any port 5060 proto udp
```

::: note
`transport=transport-tls` in the endpoint does not forbid a phone to
*register* over UDP. It would register, and calls to it would fail with the
contact shown as `Unavail`. The firewall rule is what really closes the
door.
:::

## Is it really encrypted?

Look at a call with `pjsip set logger on`. Asterisk prints the message
before it is encrypted, so you can read it:

    <--- Received SIP request (1080 bytes) from TLS:192.168.1.101:48505 --->
    ...
    m=audio 16274 RTP/SAVP 0 9 101
    a=crypto:1 AES_CM_128_HMAC_SHA1_80 inline:...

- `from TLS`: SIP is encrypted on the network.
- `RTP/SAVP` instead of `RTP/AVP`: the **S** stands for *secure*.
- `a=crypto` is the key for the sound.

Now look from the outside with `sudo sngrep`. It sees nothing of this call
any more, because it reads from the network.

::: try-this
Record a call with `tcpdump` (Chapter 15), once without and once with
encryption. Open both files in Wireshark and try *Telephony, VoIP Calls,
Play*. What do you hear?
:::

## What it does not protect

- Asterisk decrypts each leg. Whoever controls the server can hear
  everything. The call is encrypted between the phone and the server, not
  from person to person.
- The second leg may be unprotected. A call to a normal number goes through
  the provider, often without encryption, and always in the clear through
  the telephone network.
- Encryption does not replace a good password.

If your provider offers TLS, use it: `transport=transport-tls` and
`media_encryption=sdes` in its endpoint, `transport=transport-tls` in its
`type=registration` section, and `sip:address:5061\;transport=tls` in
`server_uri` and `contact`. The backslash is needed because a semicolon
starts a comment. Asterisk does not check the certificate of the provider
unless you add `verify_server=yes` and `ca_list_file` to the transport.

## When it does not work

| What you see | What to check |
|---|---|
| The phone does not connect, nothing in the log | Port 5061/tcp in the firewall. |
| The phone says that the certificate is not trusted | `ca.crt` on the phone, and whether the server address on the phone is the one in the certificate. |
| `Error loading certificate` when Asterisk starts | `asterisk.key` must be readable by the user `asterisk`. |
| Registered, and calls end with `488` | SRTP is off on the phone. |

## Homework

This chapter has no solutions page.

::: homework
### Problem 1 — What can they see?

Somebody records all traffic in the office Wi-Fi. What do they learn about
a call from 101 to a mobile number, with and without this chapter? What
about the part between your server and the provider?

### Problem 2 — An expired certificate

`sudo openssl x509 -in /etc/asterisk/keys/asterisk.crt -noout -enddate`
prints the last day. Write a line for `cron` that logs a warning 30 days
before. Look at the option `-checkend`.

### Challenge — One phone at a time

With twenty phones, you cannot change all of them in the same minute.
Create a second template `[phone-tls]` based on `[phone]`, so that
both kinds work side by side, and move phone 101 to it.
:::

Continue with [Chapter 32](32-fail2ban.html).
