#!/usr/bin/env bash
# Chapter 14a: print one line for each call in a full.log.
# Usage: sudo bash calls.sh /var/log/asterisk/full.log

set -eu

log=$1

awk '
# Lines without a call number do not belong to a call.
!match($0, /\[C-[0-9a-f]+/) { next }

{
    id = substr($0, RSTART + 1, RLENGTH - 1)
    time = substr($2, 1, 8)
    last[id] = time
}

# The first step of a call: who, and which number?
/Executing \[/ && !(id in first) {
    first[id] = time
    order[++n] = id
    number[id] = $0
    sub(/.*Executing \[/, "", number[id])
    sub(/@.*/, "", number[id])
    from[id] = $0
    sub(/.*\("PJSIP\//, "", from[id])
    sub(/-.*/, "", from[id])
    result[id] = "-"
}

# Each of these replaces the one before, so the last one stays.
/ is ringing/           { result[id] = "gave up while ringing" }
/ answered PJSIP/       { result[id] = "answered" }
/Nobody picked up/      { result[id] = "no answer" }
/Everyone is busy/      { result[id] = "failed " $NF }
/ may not dial /        { result[id] = "refused by the dialplan" }
/ does not exist in any/ { result[id] = "sound file missing" }

END {
    printf "%-8s  %-8s  %-10s  %-8s  %-13s  %s\n", \
        "start", "end", "call", "from", "number", "result"
    for (i = 1; i <= n; i++) {
        id = order[i]
        printf "%-8s  %-8s  %-10s  %-8s  %-13s  %s\n", \
            first[id], last[id], id, from[id], number[id], result[id]
    }
}
' "$log"
