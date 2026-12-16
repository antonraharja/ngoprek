// Package clientip finds the address of the client that sent a request.
package clientip

import (
	"net"
	"net/http"
	"net/netip"
)

// ClientIP returns the client address of r. trusted lists the networks
// of reverse proxies whose X-Forwarded-For header may be believed.
//
// This version is the one Snipbox 1.0.0 uses: it ignores trusted and
// returns the address of the connection, which behind a proxy is the
// proxy. Fix it so the tests in clientip_test.go pass.
func ClientIP(r *http.Request, trusted []netip.Prefix) string {
	host, _, err := net.SplitHostPort(r.RemoteAddr)
	if err != nil {
		return r.RemoteAddr
	}
	return host
}
