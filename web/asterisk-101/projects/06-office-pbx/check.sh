#!/bin/bash
# Final project: check a phone server before you hand it over.
# Usage: sudo bash check.sh

set -u

FAILED=0
ok()   { echo "ok    $1"; }
fail() { echo "FAIL  $1"; FAILED=$((FAILED + 1)); }
check() { # check "description" command...
	local text="$1"
	shift
	if "$@" > /dev/null 2>&1; then ok "$text"; else fail "$text"; fi
}
ast() { asterisk -rx "$1" 2> /dev/null; }

[ "$(id -u)" -eq 0 ] || { echo "run this script with sudo" >&2; exit 1; }

echo "--- Services"
check "asterisk is running" systemctl is-active asterisk
check "asterisk starts after a reboot" systemctl is-enabled asterisk
check "fail2ban is running" systemctl is-active fail2ban
check "the asterisk jail is on" fail2ban-client status asterisk
check "the firewall is on" bash -c 'ufw status | grep -q "^Status: active"'

echo "--- Configuration"
# Comment lines start with ; and do not count.
if grep -rqsE '^[^;]*CHANGE-ME' /etc/asterisk; then
	fail "no CHANGE-ME is left in /etc/asterisk"
	grep -rlE '^[^;]*CHANGE-ME' /etc/asterisk | sed 's/^/        /'
else
	ok "no CHANGE-ME is left in /etc/asterisk"
fi
if [ -n "$(find /etc/asterisk -type f -perm -o=r -name '*.conf' ! -name README.conf)" ]; then
	fail "configuration files are not readable by everyone"
else
	ok "configuration files are not readable by everyone"
fi
check "the security log is being written" test -s /var/log/asterisk/security.log

echo "--- Network"
PORTS="$(ss -lntuH | awk '{print $1, $5}')"
for p in "tcp 0.0.0.0:5061" "udp 0.0.0.0:5060"; do
	if grep -qxF "$p" <<< "$PORTS"; then ok "listening: $p"; else fail "listening: $p"; fi
done
for p in 4569 2727 4520 5000; do
	if grep -q ":$p\$" <<< "$PORTS"; then fail "port $p is closed"; else ok "port $p is closed"; fi
done

echo "--- Phones and trunks"
CONTACTS="$(ast 'pjsip show contacts')"
# The provider has a contact too, but it is not a phone.
COUNT="$(grep ' Avail ' <<< "$CONTACTS" | grep -vc ' provider/')"
if [ "$COUNT" -gt 0 ]; then ok "$COUNT phones can be reached"; else fail "no phone can be reached"; fi
if ast 'pjsip show registrations' | grep -q ' Registered '; then
	ok "registered with the provider"
else
	fail "registered with the provider"
fi

echo
if [ "$FAILED" -eq 0 ]; then
	echo "All checks passed."
else
	echo "$FAILED checks failed."
	exit 1
fi
