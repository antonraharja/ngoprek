# 48. Menyusun program yang lebih besar — Solusi PR

Solusinya ada di `exercises/48/homework/solutions/`, masing-masing satu folder, dengan nama yang sama seperti starter-nya. `cd`
ke sebuah folder, lalu jalankan perintahnya dari sana. Sesudahnya, kembali ke folder `Go`-mu dengan `cd ../../../../..` dari folder
solusi, atau `cd ../../../..` dari folder starter.

## Soal 1 — Alat kata

**Soal.** Pindahkan fungsi-fungsi kata keluar dari `package main` ke package tersendiri, lalu tambahkan program kedua yang
memakai package yang sama.

**Cara berpikir.** Tiga langkah. Pertama, pindahkan kodenya: kedua fungsi dan teksnya masuk ke `internal/words/words.go`,
dengan huruf kapital, karena `cmd/topwords` sekarang adalah package lain. Package-nya bernama `words`, jadi nama-nama di
dalamnya bisa pendek: `words.Count` lebih enak dibaca daripada `words.CountWords`. Kedua, `main` meng-import
`wordtools/internal/words`, nama module lalu folder-foldernya, dan memanggil fungsi-fungsi itu. Jalankan, dan output-nya tidak
boleh berubah. Ketiga, program baru mendapat folder sendiri di bawah `cmd`, karena satu folder adalah satu package dan hanya
bisa berisi satu `main`.

**Solusi yang dikerjakan.** `internal/words/words.go` berisi dua fungsi lama dengan nama baru, dan ini:

```go
// Sample is the text that both programs use.
const Sample = "the quick cat sat on the mat and the dog sat on the cat"
```

```go
// Longest returns the longest word in text. When two are equally long, the
// first one wins. A text with no words gives "".
func Longest(text string) string {
	longest := ""
	for _, word := range strings.Fields(text) {
		if len(word) > len(longest) {
			longest = word
		}
	}
	return longest
}
```

`cmd/topwords/main.go` sekarang hanya berisi ini:

```go
import (
	"fmt"

	"wordtools/internal/words"
)

func main() {
	counts := words.Count(words.Sample)
	for _, word := range words.Top(counts, 3) {
		fmt.Printf("%-5s %d\n", word, counts[word])
	}
}
```

dan `cmd/longest/main.go`, dengan import yang sama:

```go
func main() {
	word := words.Longest(words.Sample)
	fmt.Printf("Longest word: %s (%d letters)\n", word, len(word))
}
```

Kedua program:

```bash
go run ./cmd/topwords
```

Output:

    the   4
    cat   2
    on    2

```bash
go run ./cmd/longest
```

Output:

    Longest word: quick (5 letters)

`cat`, `on`, dan `sat` sama-sama muncul dua kali. `Top` mengurutkan jumlah yang sama dari A sampai Z, jadi `sat` yang tidak
ikut.

**Kesalahan umum.**

- Mempertahankan nama berhuruf kecil di package baru. `main` lalu berhenti dengan `undefined: words.countWords`, karena nama
  berhuruf kecil bersifat privat untuk package-nya.
- Memberi nama `words` pada sebuah variabel di `main`, seperti `words := words.Top(counts, 3)`. Variabel itu menutupi package
  untuk sisa fungsi, dan panggilan `words.` berikutnya gagal. Pilih nama lain, misalnya `word` atau `top`.
- Menaruh `longest.go`, dengan `func main` kedua, di sebelah `main.go` di `cmd/topwords`. Go berhenti dengan
  `main redeclared in this block`. Setiap program butuh folder sendiri.
- Menjalankan `go run cmd/longest` tanpa `./`. Go mencari di library standar, dan error-nya berisi `is not in std`.

## Soal 2 — Berikan dari luar

**Soal.** Ganti variabel tingkat package dengan struct yang dibuat oleh `New`, supaya setiap pemakai package punya hitungannya
sendiri.

**Cara berpikir.** Pertama, lihat masalahnya. Jalankan `go test ./...` di starter, dan salah satu test-nya gagal.

Output:

    --- FAIL: TestSecondVisit (0.00s)
        web_test.go:45: got "Hi! You are visitor number 3.\n", want "Hi! You are visitor number 2.\n"

`TestFirstVisit` sudah menghitung satu kunjungan, dan hitungannya adalah satu variabel untuk seluruh program, jadi test kedua
dimulai dari 1, bukan 0. Setiap test harus me-reset-nya, dan harus ingat melakukannya.

Perbaikannya mengikuti server catatan. Setiap variabel tingkat package menjadi field `App`. `Setup` menjadi `New`, yang
mengembalikan `App` baru. Setiap fungsi yang memakai variabel-variabel itu menjadi method dengan receiver `a *App`, dan menulis
`a.visits` dan `a.logger`. Handler-nya didaftarkan sebagai `a.handleHome`. Receiver-nya harus pointer: `App` berisi mutex,
yang tidak boleh disalin, dan hitungannya harus berubah di satu-satunya `App` yang asli.

**Solusi yang dikerjakan.**

```go
// App holds what the handlers need. Make one with New.
type App struct {
	mu       sync.Mutex // protects visits
	visits   int
	logger   *slog.Logger
	greeting string
}

// New returns an App that logs to logger, and starts every reply with
// greeting.
func New(logger *slog.Logger, greeting string) *App {
	return &App{logger: logger, greeting: greeting}
}

// Handler returns the routes.
func (a *App) Handler() http.Handler {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", a.handleHome)
	return mux
}

func (a *App) handleHome(w http.ResponseWriter, r *http.Request) {
	n := a.nextVisit()
	a.logger.Info("visit", "number", n)
	fmt.Fprintf(w, "%s You are visitor number %d.\n", a.greeting, n)
}

// nextVisit adds one to the count and returns it.
func (a *App) nextVisit() int {
	a.mu.Lock()
	defer a.mu.Unlock()

	a.visits++
	return a.visits
}
```

`visits` dimulai dari 0 dan mutex dimulai dalam keadaan belum di-lock, jadi `New` hanya mengisi dua field lainnya. Di
`main.go`, `web.Setup(logger, *greeting)` menjadi `app := web.New(logger, *greeting)`, dan `Handler` milik server adalah
`app.Handler()`. Di test, masing-masing membuat miliknya sendiri:

```go
func TestTwoApps(t *testing.T) {
	first := New(quietLogger(), "A").Handler()
	second := New(quietLogger(), "B").Handler()

	visit(first)
	visit(first)
	got := visit(second)
	want := "B You are visitor number 1.\n"
	if got != want {
		t.Errorf("got %q, want %q", got, want)
	}
}
```

Sekarang ketiga test lulus, dalam urutan apa pun:

```bash
go test ./...
```

Output:

    ?   	visits/cmd/visits	[no test files]
    ok  	visits/internal/web	0.004s

**Kesalahan umum.**

- Menulis method dengan receiver nilai, `func (a App) nextVisit() int`. Setiap panggilan bekerja pada salinan, jadi hitungannya
  tidak pernah lewat dari 1, dan `go vet` melaporkan bahwa panggilan itu `passes lock by value`.
- Mempertahankan `var visits int` di bagian atas di samping field-nya. Method-method itu lalu bisa memakai yang salah tanpa
  error apa pun. Hapus variabel-variabel lama, dan biarkan Go menemukan setiap tempat yang masih memakainya.
- Lupa mengubah sebuah test, sehingga masih memanggil `Setup`. Go berhenti dengan `undefined: Setup`, dan memang itu yang kamu
  mau: compiler mendaftar setiap tempat yang masih harus diubah.

## Selesai?

Sekarang kamu bisa menyusun program sebagai module dengan `cmd/` dan `internal/`, memberi setiap package satu tugas, dan
memberikan apa yang dibutuhkannya dari luar alih-alih memakai variabel tingkat package. Bab 48 berlanjut di
[48a. Interface dan main yang tipis](48a-interfaces-and-a-thin-main.html), yang men-test setiap bagian dengan fake dan menjaga
`main` tetap tipis.
