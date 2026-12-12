#!/bin/bash
# Chapter 30: firewall rules for the phone server.
# Run once with: sudo bash firewall.sh
#
# LAN is the office network, PROVIDER is the address of the SIP provider.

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
