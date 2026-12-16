package clientip

import (
	"net/http/httptest"
	"net/netip"
	"testing"
)

func TestClientIP(t *testing.T) {
	loopback := []netip.Prefix{netip.MustParsePrefix("127.0.0.1/32")}
	tests := []struct {
		name    string
		remote  string
		xff     []string
		trusted []netip.Prefix
		want    string
	}{
		{"direct, no header", "198.51.100.7:5000", nil, loopback, "198.51.100.7"},
		{"direct client sends a fake header", "198.51.100.7:5000", []string{"203.0.113.9"}, loopback, "198.51.100.7"},
		{"through the proxy", "127.0.0.1:5000", []string{"203.0.113.9"}, loopback, "203.0.113.9"},
		{"through the proxy, a list", "127.0.0.1:5000", []string{"192.0.2.1, 203.0.113.9"}, loopback, "203.0.113.9"},
		{"through the proxy, two header lines", "127.0.0.1:5000", []string{"192.0.2.1", "203.0.113.9"}, loopback, "203.0.113.9"},
		{"through the proxy, no header", "127.0.0.1:5000", nil, loopback, "127.0.0.1"},
		{"through the proxy, garbage", "127.0.0.1:5000", []string{"not-an-ip"}, loopback, "127.0.0.1"},
		{"no trusted proxies", "127.0.0.1:5000", []string{"203.0.113.9"}, nil, "127.0.0.1"},
		{"IPv6 proxy", "[::1]:5000", []string{"2001:db8::5"}, []netip.Prefix{netip.MustParsePrefix("::1/128")}, "2001:db8::5"},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			r := httptest.NewRequest("GET", "/", nil)
			r.RemoteAddr = tt.remote
			for _, v := range tt.xff {
				r.Header.Add("X-Forwarded-For", v)
			}
			if got := ClientIP(r, tt.trusted); got != tt.want {
				t.Errorf("got %q, want %q", got, tt.want)
			}
		})
	}
}
