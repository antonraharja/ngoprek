// Package clientip finds the address of the client that sent a request.
package clientip

import (
	"net"
	"net/http"
	"net/netip"
	"strings"
)

// ClientIP returns the client address of r. trusted lists the networks
// of reverse proxies whose X-Forwarded-For header may be believed.
//
// The header is used only when the connection itself comes from a
// trusted proxy. Then the last address in the header is taken: the one
// the proxy added. Earlier entries were sent by the client and can be
// anything.
func ClientIP(r *http.Request, trusted []netip.Prefix) string {
	host, _, err := net.SplitHostPort(r.RemoteAddr)
	if err != nil {
		return r.RemoteAddr
	}
	remote, err := netip.ParseAddr(host)
	if err != nil || !isTrusted(remote, trusted) {
		return host
	}

	values := r.Header.Values("X-Forwarded-For")
	if len(values) == 0 {
		return host
	}
	parts := strings.Split(values[len(values)-1], ",")
	last := strings.TrimSpace(parts[len(parts)-1])
	addr, err := netip.ParseAddr(last)
	if err != nil {
		return host
	}
	return addr.String()
}

func isTrusted(addr netip.Addr, trusted []netip.Prefix) bool {
	addr = addr.Unmap()
	for _, p := range trusted {
		if p.Contains(addr) {
			return true
		}
	}
	return false
}
