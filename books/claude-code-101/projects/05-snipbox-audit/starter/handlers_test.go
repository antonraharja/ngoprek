package main

import (
	"io"
	"net/http"
	"net/http/cookiejar"
	"net/http/httptest"
	"net/url"
	"strings"
	"sync"
	"testing"
)

type testClient struct {
	t   *testing.T
	srv *httptest.Server
	c   *http.Client
}

func newTestServer(t *testing.T) (*app, *httptest.Server) {
	t.Helper()
	a, err := newApp(newTestStore(t), config{})
	if err != nil {
		t.Fatal(err)
	}
	srv := httptest.NewServer(a.routes())
	t.Cleanup(srv.Close)
	return a, srv
}

func newClient(t *testing.T, srv *httptest.Server) *testClient {
	jar, _ := cookiejar.New(nil)
	c := &http.Client{
		Jar: jar,
		CheckRedirect: func(*http.Request, []*http.Request) error {
			return http.ErrUseLastResponse
		},
	}
	return &testClient{t: t, srv: srv, c: c}
}

func (tc *testClient) get(path string) (int, string) {
	tc.t.Helper()
	res, err := tc.c.Get(tc.srv.URL + path)
	if err != nil {
		tc.t.Fatal(err)
	}
	defer res.Body.Close()
	b, _ := io.ReadAll(res.Body)
	return res.StatusCode, string(b)
}

func (tc *testClient) post(path string, form url.Values) (int, http.Header) {
	tc.t.Helper()
	res, err := tc.c.PostForm(tc.srv.URL+path, form)
	if err != nil {
		tc.t.Fatal(err)
	}
	defer res.Body.Close()
	io.Copy(io.Discard, res.Body)
	return res.StatusCode, res.Header
}

func (tc *testClient) register(name string) {
	tc.t.Helper()
	code, _ := tc.post("/register", url.Values{"name": {name}, "password": {"correct horse battery"}})
	if code != http.StatusSeeOther {
		tc.t.Fatalf("register %s: status %d", name, code)
	}
}

func (tc *testClient) create(title, body string, public bool) string {
	tc.t.Helper()
	form := url.Values{"title": {title}, "body": {body}}
	if public {
		form.Set("public", "on")
	}
	code, h := tc.post("/snippets", form)
	if code != http.StatusSeeOther {
		tc.t.Fatalf("create: status %d", code)
	}
	return h.Get("Location")
}

func TestHomeEmpty(t *testing.T) {
	_, srv := newTestServer(t)
	code, body := newClient(t, srv).get("/")
	if code != http.StatusOK || !strings.Contains(body, "No snippets.") {
		t.Fatalf("got %d %q", code, body)
	}
}

func TestCreateNeedsLogin(t *testing.T) {
	_, srv := newTestServer(t)
	code, h := newClient(t, srv).post("/snippets", url.Values{"title": {"t"}, "body": {"b"}})
	if code != http.StatusSeeOther || !strings.HasPrefix(h.Get("Location"), "/login") {
		t.Fatalf("got %d to %q, want 303 to /login", code, h.Get("Location"))
	}
}

func TestBodyIsEscaped(t *testing.T) {
	_, srv := newTestServer(t)
	ana := newClient(t, srv)
	ana.register("ana")
	loc := ana.create("xss", "<script>alert(1)</script>", true)
	_, body := ana.get(loc)
	if strings.Contains(body, "<script>alert(1)") {
		t.Fatal("snippet body was not escaped")
	}
}

func TestPrivateSnippetHiddenFromOthers(t *testing.T) {
	_, srv := newTestServer(t)
	ana := newClient(t, srv)
	ana.register("ana")
	loc := ana.create("secret", "only for ana", false)

	if code, _ := ana.get(loc); code != http.StatusOK {
		t.Fatalf("owner: got %d, want 200", code)
	}
	budi := newClient(t, srv)
	budi.register("budi")
	for _, path := range []string{loc} {
		if code, _ := budi.get(path); code != http.StatusNotFound {
			t.Errorf("other user %s: got %d, want 404", path, code)
		}
		if code, _ := newClient(t, srv).get(path); code != http.StatusNotFound {
			t.Errorf("visitor %s: got %d, want 404", path, code)
		}
	}
}

func TestViewCounter(t *testing.T) {
	_, srv := newTestServer(t)
	ana := newClient(t, srv)
	ana.register("ana")
	loc := ana.create("popular", "read me", true)

	var wg sync.WaitGroup
	for i := 0; i < 20; i++ {
		wg.Go(func() {
			res, err := http.Get(srv.URL + loc)
			if err != nil {
				t.Error(err)
				return
			}
			res.Body.Close()
		})
	}
	wg.Wait()
	if _, body := ana.get(loc); !strings.Contains(body, "views") {
		t.Fatal("view count missing")
	}
}
