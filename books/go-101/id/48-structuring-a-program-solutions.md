# 48. Menyusun program yang lebih besar — Solusi PR

Solusinya ada di `exercises/48/homework/solutions/`, masing-masing satu folder, dengan nama yang sama seperti starter-nya. `cd`
ke sebuah folder, lalu jalankan perintahnya dari sana. Sesudahnya, kembali ke `go-work` dengan `cd ../../../../..` dari folder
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

    go run ./cmd/topwords
    the   4
    cat   2
    on    2

    go run ./cmd/longest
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

## Soal 2 — main yang tipis

**Soal.** Pindahkan pekerjaan dari `main` ke `run(args, out) error`, lalu tulis test-nya.

**Cara berpikir.** Telusuri `main` yang lama baris demi baris dan tanyakan: apakah ini butuh dunia nyata? Membaca `os.Args`,
menulis ke `os.Stdout` dan `os.Stderr`, dan memanggil `os.Exit` butuh. Semua yang lain pindah ke `run`, dengan tiga perubahan.
Flag-flagnya berasal dari `flag.NewFlagSet`, di-parse dari `args`. `fmt.Printf` menjadi `fmt.Fprintf(out, ...)`. Setiap
pasangan `fmt.Fprintln(os.Stderr, ...)` dan `os.Exit(1)` menjadi satu `return` dengan error. Awalan `convert: ` pindah ke
`main`, jadi cukup ditulis sekali.

Untuk test, `bytes.Buffer` menjadi `out`-nya. Tabel berisi argumen dan output yang diharapkan mencakup kasus-kasus yang benar.
Daftar argumen yang harus gagal mencakup sisanya.

**Solusi yang dikerjakan.**

```go
func main() {
	err := run(os.Args[1:], os.Stdout)
	if err != nil {
		fmt.Fprintln(os.Stderr, "convert:", err)
		os.Exit(1)
	}
}

// run does the work. It writes the result to out, and returns every problem
// as an error for main to print.
func run(args []string, out io.Writer) error {
	flags := flag.NewFlagSet("convert", flag.ExitOnError)
	to := flags.String("to", "f", "convert to c (Celsius) or f (Fahrenheit)")
	flags.Parse(args)

	if flags.NArg() != 1 {
		return errors.New("give one temperature, like 21.5")
	}
	value, err := strconv.ParseFloat(flags.Arg(0), 64)
	if err != nil {
		return fmt.Errorf("%q is not a number", flags.Arg(0))
	}

	switch *to {
	case "f":
		fmt.Fprintf(out, "%.1f C is %.1f F\n", value, value*9/5+32)
	case "c":
		fmt.Fprintf(out, "%.1f F is %.1f C\n", value, (value-32)*5/9)
	default:
		return fmt.Errorf("-to must be c or f, not %q", *to)
	}
	return nil
}
```

`main_test.go`:

```go
func TestRun(t *testing.T) {
	tests := []struct {
		args []string
		want string
	}{
		{[]string{"100"}, "100.0 C is 212.0 F\n"},
		{[]string{"-to", "f", "0"}, "0.0 C is 32.0 F\n"},
		{[]string{"-to", "c", "212"}, "212.0 F is 100.0 C\n"},
		// "--" ends the flags, so that -40 is read as a number.
		{[]string{"--", "-40"}, "-40.0 C is -40.0 F\n"},
	}
	for _, tt := range tests {
		var out bytes.Buffer
		err := run(tt.args, &out)
		if err != nil {
			t.Errorf("run(%q) gave error %v", tt.args, err)
			continue
		}
		if out.String() != tt.want {
			t.Errorf("run(%q) wrote %q, want %q", tt.args, out.String(), tt.want)
		}
	}
}

func TestRunErrors(t *testing.T) {
	tests := [][]string{
		{},
		{"1", "2"},
		{"warm"},
		{"-to", "k", "5"},
	}
	for _, args := range tests {
		var out bytes.Buffer
		err := run(args, &out)
		if err == nil {
			t.Errorf("run(%q) gave no error", args)
		}
		if out.Len() != 0 {
			t.Errorf("run(%q) wrote %q after an error", args, out.String())
		}
	}
}
```

Programnya berjalan seperti sebelumnya:

    go run ./cmd/convert -to c 212
    212.0 F is 100.0 C

    go run ./cmd/convert warm
    convert: "warm" is not a number
    exit status 1

    go test ./...
    ok  	tempconv/cmd/convert	0.003s

Test ini tidak memeriksa flag yang buruk seperti `-x`. Dengan `flag.ExitOnError`, flag set memanggil `os.Exit` sendiri,
yang akan mengakhiri seluruh jalannya test. Itu pertukaran yang wajar untuk alat kecil: pesan dari package flag sendiri sudah
benar.

**Kesalahan umum.**

- Tetap memakai `flag.String` dan `flag.Parse`. Keduanya membaca `os.Args`, bukan `args`, jadi setiap test melihat command line
  milik program test itu sendiri. Dan panggilan kedua ke `run` crash dengan `flag redefined: to`.
- Kasus test `{"-to", "f", "-40"}`. Flag set membaca `-40` sebagai flag, mencetak `flag provided but not defined: -40`, lalu
  mengakhiri jalannya test. `--` mengakhiri flag, dan begitu jugalah cara pengguna mengetiknya:
  `go run ./cmd/convert -- -40`.
- Menyisakan `fmt.Println` di `run`. Test memberikan `out`, tetapi teksnya masuk ke layar, dan test melihat buffer yang kosong.
- Menulis `"convert: "` di pesan error sekaligus di `main`. Pesannya lalu menjadi `convert: convert: ...`.

## Soal 3 — Berikan dari luar

**Soal.** Ganti variabel tingkat package dengan struct yang dibuat oleh `New`, supaya setiap pemakai package punya hitungannya
sendiri.

**Cara berpikir.** Pertama, lihat masalahnya. Salah satu test di starter gagal:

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

    go test ./...
    ?   	visits/cmd/visits	[no test files]
    ok  	visits/internal/web	0.004s

**Kesalahan umum.**

- Menulis method dengan receiver nilai, `func (a App) nextVisit() int`. Setiap panggilan bekerja pada salinan, jadi hitungannya
  tidak pernah lewat dari 1, dan `go vet` melaporkan bahwa panggilan itu `passes lock by value`.
- Mempertahankan `var visits int` di bagian atas di samping field-nya. Method-method itu lalu bisa memakai yang salah tanpa
  error apa pun. Hapus variabel-variabel lama, dan biarkan Go menemukan setiap tempat yang masih memakainya.
- Lupa mengubah sebuah test, sehingga masih memanggil `Setup`. Go berhenti dengan `undefined: Setup`, dan memang itu yang kamu
  mau: compiler mendaftar setiap tempat yang masih harus diubah.

## Tantangan — Fake store

**Soal.** Buat `internal/web` menerima store apa pun yang punya method yang tepat, lalu tulis test dengan fake store, termasuk satu
yang gagal.

**Cara berpikir.** Lihat apa yang benar-benar dipanggil `web` pada store: `List` dan `Add`, tidak ada yang lain. Kedua method
itu, dengan signature yang sama seperti di `store.File`, membentuk interface-nya. Interface itu ditaruh di `web`, package yang
memakainya. Lalu ubah tipe field-nya dan tipe parameter `New` dari `*store.File` menjadi `Store`. Handler-nya sama sekali
tidak berubah, karena hanya memanggil kedua method itu. `main` juga tidak berubah: `*store.File` punya kedua method itu, jadi
tetap diterima.

`web` tidak perlu lagi meng-import `store`, jadi hapus import itu. Test kemudian bisa punya store memori dan store yang gagal,
seperti di bab tadi.

**Solusi yang dikerjakan.** Di `internal/web/web.go`:

```go
// Store is what this package needs from a store. store.File has these
// methods, and so do the fakes in the tests.
type Store interface {
	List() []score.Score
	Add(sc score.Score) error
}

// App holds what the handlers need. Make one with New.
type App struct {
	store  Store
	logger *slog.Logger
}

// New returns an App that uses this store and logger.
func New(s Store, logger *slog.Logger) *App {
	return &App{store: s, logger: logger}
}
```

Di `internal/web/web_test.go`:

```go
// memoryStore keeps scores in a slice. Each test makes its own, so it needs
// no mutex.
type memoryStore struct {
	scores []score.Score
}

func (m *memoryStore) List() []score.Score {
	return slices.Clone(m.scores)
}

func (m *memoryStore) Add(sc score.Score) error {
	m.scores = append(m.scores, sc)
	return nil
}

// failingStore is a store whose Add always fails, like a full disk.
type failingStore struct {
	memoryStore
}

func (f *failingStore) Add(sc score.Score) error {
	return errors.New("disk full")
}
```

dan test barunya:

```go
func TestSaveFails(t *testing.T) {
	handler := newTestHandler(&failingStore{})

	response := send(handler, "POST", "/api/scores", `{"player": "Keiko", "points": 40}`)
	if response.Code != http.StatusInternalServerError {
		t.Errorf("status %d, want 500", response.Code)
	}
	if !strings.Contains(response.Body.String(), "could not be saved") {
		t.Errorf("the body is %s", response.Body)
	}
}
```

`newTestHandler` membuat `App` dengan store yang diberikan dan logger ke `io.Discard`. `TestAddThenList` memakai
`&memoryStore{}` sebagai pengganti file, dan solusinya menambahkan `TestBadScore`, yang memeriksa bahwa pemain tanpa nama
mendapat 400 dan tidak disimpan.

    go test ./...
    ?   	scores/cmd/scores	[no test files]
    ?   	scores/internal/score	[no test files]
    ?   	scores/internal/store	[no test files]
    ok  	scores/internal/web	0.005s

**Kesalahan umum.**

- Mendeklarasikan interface di `internal/store`. Itu berjalan, tetapi `web` lalu meng-import `store` hanya demi interface-nya,
  dan setiap method baru di store menggodamu untuk menambahkannya ke sana. Package yang memakainyalah yang paling tahu apa yang
  dibutuhkannya.
- Memasukkan setiap method `store.File` ke interface, termasuk yang tidak pernah dipanggil `web`. Setiap fake store lalu harus
  menulis semuanya.
- Memberi fake store receiver nilai untuk `List` dan receiver pointer untuk `Add`, lalu memberikan `memoryStore{}` tanpa `&`.
  Go berhenti dengan error yang diakhiri `memoryStore does not implement Store (method Add has pointer receiver)`. Berikan
  `&memoryStore{}`.
- Menulis `Add` di fake store dengan signature lain, misalnya `Add(sc score.Score)` tanpa error. Fake store itu lalu tidak
  memenuhi `Store`, dan error-nya menyebutkan method mana yang salah.

## Selesai?

Sekarang kamu bisa menyusun program sebagai module dengan `cmd/` dan `internal/`, memberi setiap package satu tugas, memberikan
apa yang dibutuhkannya dari luar, dan mengetes setiap bagian dengan fake store. Itu semua yang dibutuhkan proyek akhir.
Lanjutkan ke [Proyek akhir: Pencatat Pengeluaran](project-09-expense-tracker.html), yang menyatukan seluruh Bagian 10.
