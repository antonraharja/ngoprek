# 48a. Interface dan main yang tipis — Solusi PR

Solusinya ada di `exercises/48/homework/solutions/`, masing-masing satu folder, dengan nama yang sama seperti starter-nya. `cd`
ke sebuah folder, lalu jalankan perintahnya dari sana. Sesudahnya, kembali ke folder `Go`-mu dengan `cd ../../../../..` dari folder
solusi, atau `cd ../../../..` dari folder starter.

## Soal 1 — main yang tipis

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

```bash
go run ./cmd/convert -to c 212
```

Output:

    212.0 F is 100.0 C

```bash
go run ./cmd/convert warm
```

Output:

    convert: "warm" is not a number
    exit status 1

```bash
go test ./...
```

Output:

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

## Soal 2 — Jam yang bisa diatur

**Soal.** Biarkan test memilih waktu yang dilihat `greet`.

**Cara berpikir.** Ini store dari Bab 48a, dalam ukuran kecil. `greet` butuh satu hal dari jam, yaitu waktu sekarang, jadi
interface-nya punya satu method, dan dideklarasikan di `greet`, package yang memakainya. `Greeting` bertanya ke `g.clock`
alih-alih memanggil `time.Now()`. Jam sungguhan adalah tipe kecil di `cmd/hello` yang `Now`-nya mengembalikan `time.Now()`. Jam
palsunya berupa struct dengan field `time.Time` yang dikembalikan oleh `Now`-nya, jadi setiap baris test membuat jamnya sendiri,
dengan `time.Date` dari Bab 35. Waktu-waktu di tabel berada di batas, 11:59 dan 12:00, 17:59 dan 18:00, tempat `<` yang
tertulis `<=` akan ketahuan.

**Solusi yang dikerjakan.** Di `internal/greet/greet.go`:

```go
// Clock is what a Greeter needs from a clock: the time now.
type Clock interface {
	Now() time.Time
}

// Greeter makes greetings with the time from its clock. Make one with New.
type Greeter struct {
	clock Clock
}

// New returns a Greeter that asks this clock for the time.
func New(clock Clock) *Greeter {
	return &Greeter{clock: clock}
}

// Greeting returns "Good morning, <name>." before 12:00, "Good afternoon,
// <name>." before 18:00, and "Good evening, <name>." from 18:00.
func (g *Greeter) Greeting(name string) string {
	hour := g.clock.Now().Hour()
	switch {
	case hour < 12:
		return "Good morning, " + name + "."
	case hour < 18:
		return "Good afternoon, " + name + "."
	default:
		return "Good evening, " + name + "."
	}
}
```

Di `cmd/hello/main.go`:

```go
	g := greet.New(systemClock{})
	fmt.Println(g.Greeting(*name))
}

// systemClock is the real clock: it satisfies greet.Clock.
type systemClock struct{}

func (c systemClock) Now() time.Time {
	return time.Now()
}
```

Di `internal/greet/greet_test.go`:

```go
// fakeClock is a clock that always says the same time.
type fakeClock struct {
	now time.Time
}

func (c fakeClock) Now() time.Time {
	return c.now
}

func TestGreeting(t *testing.T) {
	tests := []struct {
		hour, minute int
		want         string
	}{
		{8, 0, "Good morning, Keiko."},
		{11, 59, "Good morning, Keiko."},
		{12, 0, "Good afternoon, Keiko."},
		{17, 59, "Good afternoon, Keiko."},
		{18, 0, "Good evening, Keiko."},
	}
	for _, tt := range tests {
		clock := fakeClock{now: time.Date(2026, 11, 26, tt.hour, tt.minute, 0, 0, time.UTC)}
		got := New(clock).Greeting("Keiko")
		if got != tt.want {
			t.Errorf("at %02d:%02d, Greeting = %q, want %q", tt.hour, tt.minute, got, tt.want)
		}
	}
}
```

```bash
go test ./...
go run ./cmd/hello -name Keiko
```

Output:

    ?   	hello/cmd/hello	[no test files]
    ok  	hello/internal/greet	0.003s
    Good afternoon, Keiko.

Sapaannya sesuai dengan waktu saat kamu menjalankannya. Test-nya memberi hasil yang sama pada jam berapa pun.

**Kesalahan umum.**

- Memberi jam palsu pointer receiver, `func (c *fakeClock) Now()`, lalu memberikan `fakeClock{...}` tanpa `&`. Go berhenti
  dengan error yang diakhiri `fakeClock does not implement Clock (method Now has pointer receiver)`. Pakai value receiver, atau
  berikan `&fakeClock{...}`.
- Menambahkan jam tetapi masih memanggil `time.Now()` di dalam `Greeting`. Test-nya lalu lulus pada jam tertentu dan gagal pada
  jam lain, tergantung kapan kamu menjalankannya. Test yang bergantung pada jam sungguhan adalah masalah yang dihilangkan latihan
  ini.

## Tantangan — Fake store

**Soal.** Buat `internal/web` menerima store apa pun yang punya method yang tepat, lalu tulis test dengan fake store, termasuk satu
yang gagal.

**Cara berpikir.** Lihat apa yang benar-benar dipanggil `web` pada store: `List` dan `Add`, tidak ada yang lain. Kedua method
itu, dengan signature yang sama seperti di `store.File`, membentuk interface-nya. Interface itu ditaruh di `web`, package yang
memakainya. Lalu ubah tipe field-nya dan tipe parameter `New` dari `*store.File` menjadi `Store`. Handler-nya sama sekali
tidak berubah, karena hanya memanggil kedua method itu. `main` juga tidak berubah: `*store.File` punya kedua method itu, jadi
tetap diterima.

`web` tidak perlu lagi meng-import `store`, jadi hapus import itu. Test kemudian bisa punya store memori dan store yang gagal,
seperti di Bab 48a.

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

```bash
go test ./...
```

Output:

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
apa yang dibutuhkannya dari luar, dan men-test setiap bagian dengan fake store. Itu semua yang dibutuhkan proyek akhir.
Lanjutkan ke [Proyek akhir: Pencatat Pengeluaran](project-09-expense-tracker.html), yang menyatukan seluruh Bagian 10.
