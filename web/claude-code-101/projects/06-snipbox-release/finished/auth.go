package main

import (
	"context"
	"crypto/rand"
	"crypto/sha256"
	"encoding/base64"
	"errors"
	"net/http"
	"regexp"
	"strings"
	"time"

	"golang.org/x/crypto/bcrypt"
)

const (
	sessionCookie   = "snipbox_session"
	sessionLifetime = 7 * 24 * time.Hour
	loginWindow     = time.Minute
	minPassword     = 10
	maxPassword     = 72 // bcrypt uses at most 72 bytes
)

var validName = regexp.MustCompile(`^[a-z0-9_-]{3,32}$`)

// dummyHash is compared against when a user name does not exist, so a
// failed login takes the same time whether or not the name is taken.
var dummyHash, _ = bcrypt.GenerateFromPassword([]byte("snipbox-dummy-password"), bcrypt.DefaultCost)

type ctxKey struct{}

// currentUser returns the logged-in user, or nil.
func currentUser(r *http.Request) *User {
	u, _ := r.Context().Value(ctxKey{}).(*User)
	return u
}

func hashToken(token string) []byte {
	sum := sha256.Sum256([]byte(token))
	return sum[:]
}

// loadSession puts the session's user, if any, into the request context.
func (a *app) loadSession(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		c, err := r.Cookie(sessionCookie)
		if err != nil || c.Value == "" {
			next.ServeHTTP(w, r)
			return
		}
		u, err := a.store.SessionUser(hashToken(c.Value))
		if errors.Is(err, ErrNotFound) {
			a.clearSessionCookie(w)
			next.ServeHTTP(w, r)
			return
		}
		if err != nil {
			a.serverError(w, r, err)
			return
		}
		next.ServeHTTP(w, r.WithContext(context.WithValue(r.Context(), ctxKey{}, &u)))
	})
}

// requireLogin sends visitors who are not logged in to the login page.
func (a *app) requireLogin(next http.HandlerFunc) http.HandlerFunc {
	return func(w http.ResponseWriter, r *http.Request) {
		if currentUser(r) == nil {
			http.Redirect(w, r, "/login", http.StatusSeeOther)
			return
		}
		next(w, r)
	}
}

func (a *app) startSession(w http.ResponseWriter, userID int64) error {
	b := make([]byte, 32)
	if _, err := rand.Read(b); err != nil {
		return err
	}
	token := base64.RawURLEncoding.EncodeToString(b)
	expires := time.Now().Add(sessionLifetime)
	if err := a.store.CreateSession(hashToken(token), userID, expires); err != nil {
		return err
	}
	http.SetCookie(w, &http.Cookie{
		Name:     sessionCookie,
		Value:    token,
		Path:     "/",
		Expires:  expires,
		HttpOnly: true,
		Secure:   a.secureCookies,
		SameSite: http.SameSiteLaxMode,
	})
	return nil
}

func (a *app) clearSessionCookie(w http.ResponseWriter) {
	http.SetCookie(w, &http.Cookie{
		Name:     sessionCookie,
		Value:    "",
		Path:     "/",
		MaxAge:   -1,
		HttpOnly: true,
		Secure:   a.secureCookies,
		SameSite: http.SameSiteLaxMode,
	})
}

func (a *app) registerForm(w http.ResponseWriter, r *http.Request) {
	a.render(w, r, http.StatusOK, "register.html", nil)
}

func (a *app) register(w http.ResponseWriter, r *http.Request) {
	r.Body = http.MaxBytesReader(w, r.Body, 4096)
	if err := r.ParseForm(); err != nil {
		http.Error(w, "Bad Request", http.StatusBadRequest)
		return
	}
	name := strings.TrimSpace(r.PostForm.Get("name"))
	password := r.PostForm.Get("password")

	var problems []string
	if !validName.MatchString(name) {
		problems = append(problems, "Name must be 3 to 32 characters: a-z, 0-9, _ or -.")
	}
	if len(password) < minPassword || len(password) > maxPassword {
		problems = append(problems, "Password must be 10 to 72 bytes long.")
	}
	if len(problems) > 0 {
		a.render(w, r, http.StatusUnprocessableEntity, "register.html",
			map[string]any{"Problems": problems, "Name": name})
		return
	}

	hash, err := bcrypt.GenerateFromPassword([]byte(password), bcrypt.DefaultCost)
	if err != nil {
		a.serverError(w, r, err)
		return
	}
	id, err := a.store.CreateUser(name, hash)
	if errors.Is(err, ErrDuplicate) {
		a.render(w, r, http.StatusUnprocessableEntity, "register.html",
			map[string]any{"Problems": []string{"That name is taken."}, "Name": name})
		return
	}
	if err != nil {
		a.serverError(w, r, err)
		return
	}
	a.logger.Info("security", "event", "register", "user", name, "ip", clientIP(r))
	if err := a.startSession(w, id); err != nil {
		a.serverError(w, r, err)
		return
	}
	http.Redirect(w, r, "/", http.StatusSeeOther)
}

func (a *app) loginForm(w http.ResponseWriter, r *http.Request) {
	a.render(w, r, http.StatusOK, "login.html", nil)
}

func (a *app) login(w http.ResponseWriter, r *http.Request) {
	ip := clientIP(r)
	if !a.loginLimit.allow(ip) {
		a.logger.Warn("security", "event", "login_rate_limited", "ip", ip)
		w.Header().Set("Retry-After", "60")
		http.Error(w, "Too Many Requests", http.StatusTooManyRequests)
		return
	}
	r.Body = http.MaxBytesReader(w, r.Body, 4096)
	if err := r.ParseForm(); err != nil {
		http.Error(w, "Bad Request", http.StatusBadRequest)
		return
	}
	name := strings.TrimSpace(r.PostForm.Get("name"))
	password := r.PostForm.Get("password")

	u, err := a.store.UserByName(name)
	if err != nil && !errors.Is(err, ErrNotFound) {
		a.serverError(w, r, err)
		return
	}
	hash := u.PasswordHash
	if errors.Is(err, ErrNotFound) {
		hash = dummyHash
	}
	if bcrypt.CompareHashAndPassword(hash, []byte(password)) != nil || errors.Is(err, ErrNotFound) {
		a.logger.Warn("security", "event", "login_failed", "user", name, "ip", ip)
		a.render(w, r, http.StatusUnauthorized, "login.html",
			map[string]any{"Problems": []string{"Wrong name or password."}, "Name": name})
		return
	}
	if err := a.startSession(w, u.ID); err != nil {
		a.serverError(w, r, err)
		return
	}
	a.loginLimit.reset(ip)
	a.logger.Info("security", "event", "login", "user", u.Name, "ip", ip)
	http.Redirect(w, r, "/", http.StatusSeeOther)
}

func (a *app) logout(w http.ResponseWriter, r *http.Request) {
	if c, err := r.Cookie(sessionCookie); err == nil && c.Value != "" {
		if err := a.store.DeleteSession(hashToken(c.Value)); err != nil {
			a.serverError(w, r, err)
			return
		}
	}
	if u := currentUser(r); u != nil {
		a.logger.Info("security", "event", "logout", "user", u.Name, "ip", clientIP(r))
	}
	a.clearSessionCookie(w)
	http.Redirect(w, r, "/", http.StatusSeeOther)
}
