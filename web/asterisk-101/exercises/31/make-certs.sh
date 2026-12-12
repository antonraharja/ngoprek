#!/bin/bash
# Chapter 31: create a private certificate authority (CA) and a server certificate.
# Usage: sudo bash make-certs.sh 192.168.1.12
#
# Makes these files in /etc/asterisk/keys:
#   ca.key        the CA's private key. Keep it secret, back it up offline.
#   ca.crt        the CA certificate. Install this one on every phone.
#   asterisk.key  the server's private key.
#   asterisk.crt  the server's certificate, signed by the CA.

set -eu

[ $# -eq 1 ] || { echo "usage: $0 <server address>" >&2; exit 1; }
ADDRESS="$1"
KEYS=/etc/asterisk/keys

# A certificate names an IP address as IP:..., a host name as DNS:...
if [[ "$ADDRESS" =~ ^[0-9.]+$ ]]; then SAN="IP:$ADDRESS"; else SAN="DNS:$ADDRESS"; fi

# The phones trust ca.crt. Without its key, a new CA would lock all of them out.
if [ -e "$KEYS/ca.crt" ] && [ ! -e "$KEYS/ca.key" ]; then
	echo "$KEYS/ca.crt exists without ca.key. Copy ca.key back first." >&2
	exit 1
fi
install -d -o asterisk -g asterisk -m 750 "$KEYS"
cd "$KEYS"
umask 077

# 1. The CA: a key and a self-signed certificate, valid for ten years.
#    If there is one already, keep it and only renew the server's certificate.
if [ ! -e ca.key ]; then
	openssl req -x509 -newkey rsa:3072 -nodes -days 3650 \
		-keyout ca.key -out ca.crt -subj "/CN=Office Phone CA"
fi

# 2. The server: a key and a request, then the CA signs the request.
openssl req -newkey rsa:3072 -nodes \
	-keyout asterisk.key -out asterisk.csr -subj "/CN=$ADDRESS"
openssl x509 -req -in asterisk.csr -CA ca.crt -CAkey ca.key -CAcreateserial \
	-days 825 -out asterisk.crt \
	-extfile <(printf 'subjectAltName=%s\nextendedKeyUsage=serverAuth\n' "$SAN")

rm asterisk.csr
chown asterisk:asterisk asterisk.key asterisk.crt ca.crt
chmod 640 asterisk.key
chmod 644 asterisk.crt ca.crt
ls -l "$KEYS"
