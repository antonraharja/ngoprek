#!/usr/bin/env bash
# Chapter 15a: print one line for each message in a saved SIP log.
# Usage: bash ladder.sh call.txt
# It can also read full.log, if the call was made while the SIP log was on.

set -eu

log=$1

awk '
# "<--- Received SIP request (961 bytes) from UDP:192.168.1.101:5060 --->"
/<--- (Received|Transmitting) SIP / {
    arrow = /<--- Received/ ? "-->" : "<--"
    phone = $(NF - 1)
    sub(/^[A-Z]+:/, "", phone)      # UDP:
    sub(/:[0-9]+$/, "", phone)      # the port
    getline line
    sub(/\r$/, "", line)
    sub(/ SIP\/2\.0$/, "", line)    # at the end of a request
    sub(/^SIP\/2\.0 /, "", line)    # at the start of a response
    # "INVITE sip:5504@192.168.1.12:5060" becomes "INVITE 5504".
    if (!sub(/@.*/, "", line)) sub(/ sip:.*/, "", line)
    sub(/ sip:/, " ", line)
    waiting = 1
    next
}

# CSeq says to which request a response belongs.
waiting && /^CSeq:/ {
    sub(/\r$/, "")
    printf "%-15s %s server  %-27s %s %s\n", phone, arrow, line, $2, $3
    waiting = 0
}
' "$log"
