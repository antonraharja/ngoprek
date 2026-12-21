# 48a. Interface dan main yang tipis

Bab 48 memecah server catatan menjadi `cmd/notes` dan tiga package di `internal`, dan memberikan apa yang dibutuhkan sisi web
lewat `web.New`. Halaman ini menyelesaikan pemecahan itu. Isinya: alasan `web` menerima interface untuk store-nya, dan cara test
lalu bisa memakai store palsu; cara menjaga `main` tetap tipis, supaya sisa programnya bisa di-test; dan cara menjalankan,
men-test, dan mem-build seluruh module. Halaman ini diakhiri dengan kebiasaan untuk memecah programmu sendiri.

## Interface di tempat pemakaiannya

Field `store` di `App` tidak bertipe `*store.File`. Field itu bertipe `Store`, sebuah interface yang dideklarasikan
`internal/web` untuk dirinya sendiri:

```go
// Store is what the web side needs from a store. store.File has these
// methods, and so does the memory store in the tests.
type Store interface {
	All() []note.Note
	Add(n note.Note) (note.Note, error)
}
```

Bab 29 menunjukkan bahwa sebuah tipe memenuhi interface hanya dengan punya method-method-nya. Tipe itu tidak perlu
menyatakannya. `store.File` punya `All` dan `Add`, jadi `*store.File` bisa diberikan ke `web.New`, meskipun `internal/store`
tidak pernah mendengar tentang `web.Store`. Itulah sebabnya `web` sama sekali tidak perlu meng-import `store`.

Interface itu dideklarasikan **di tempat pemakaiannya**, di package yang membutuhkan store, bukan di package yang punya store.
Interface itu hanya mendaftar method yang dipanggil `web`. Kalau nanti `store.File` mendapat method `Delete`, `web.Store` tidak
berubah, dan tidak ada yang perlu diubah di `web`. Interface yang kecil juga gampang dibuatkan fake-nya.

Itulah hasilnya. `internal/web/web_test.go` punya dua store sendiri, tanpa file sama sekali:

```go
// memoryStore keeps notes in a slice. It has the methods of Store, so the
// tests need no file. Each test makes its own, so it needs no mutex.
type memoryStore struct {
	notes []note.Note
}

func (m *memoryStore) All() []note.Note {
	return slices.Clone(m.notes)
}

func (m *memoryStore) Add(n note.Note) (note.Note, error) {
	n.ID = len(m.notes) + 1
	m.notes = append(m.notes, n)
	return n, nil
}

// brokenStore is a memoryStore whose Add always fails, like a full disk. It
// embeds memoryStore for All, and has its own Add.
type brokenStore struct {
	memoryStore
}

func (b *brokenStore) Add(n note.Note) (note.Note, error) {
	return note.Note{}, errors.New("disk full")
}
```

Store yang menggantikan store sungguhan di test disebut **fake**. `brokenStore` memakai embedding dari Bab 29: tipe ini
mendapat `All` dari `memoryStore`, dan `Add` miliknya sendiri menang atas `Add` yang di-embed. Dengannya, test bisa memeriksa
apa yang terjadi ketika penyimpanan gagal, yang sangat sulit diatur dengan disk sungguhan:

```go
func TestSaveFails(t *testing.T) {
	handler := newTestHandler(t, &brokenStore{})

	response := postNote(handler, "buy milk")
	if response.Code != http.StatusInternalServerError {
		t.Errorf("status = %d, want 500", response.Code)
	}
}
```

`newTestHandler` memanggil `New` dengan store yang diberikan dan logger yang menulis ke `io.Discard`, writer yang membuang
semuanya, supaya output test tetap bersih. `postNote` mengirim form dengan `httptest`. Setiap test membuat `App` sendiri,
jadi tidak ada test yang bisa mengubah apa yang dilihat test lain.

::: note
Package yang memakai interface tetap boleh meng-import package tipe sungguhannya untuk hal lain. Package `web` di Pencatat
Pengeluaran meng-import `store` untuk membandingkan error dengan `store.ErrNotFound`. Itu tidak masalah, asalkan panahnya
mengarah ke satu arah saja: `store` tidak pernah meng-import `web`.
:::

## main yang tipis

Package terakhir adalah `cmd/notes`. Tugasnya menghubungkan bagian-bagian, dan package ini melakukan sesedikit mungkin di
`main` sendiri:

```go
func main() {
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	err := run(ctx, os.Args[1:], os.Stdout)
	stop()

	if err != nil {
		fmt.Fprintln(os.Stderr, "notes:", err)
		os.Exit(1)
	}
}
```

`main` melakukan hal-hal yang hanya masuk akal di program sungguhan: membaca command line yang asli, menulis ke standard output
yang asli, menangkap Ctrl+C, dan keluar dengan sebuah kode. Sisanya ada di `run`, yang menerima hal-hal itu sebagai argumen:
sebuah context, argumen tanpa nama program, dan `io.Writer` untuk tempat mencetak. Test bisa memanggil `run` dengan nilainya
sendiri. `run` dimulai seperti ini:

```go
func run(ctx context.Context, args []string, out io.Writer) error {
	flags := flag.NewFlagSet("notes", flag.ExitOnError)
	addr := flags.String("addr", envOr("NOTES_ADDR", "localhost:8080"),
		"address to listen on (env NOTES_ADDR)")
	dataFile := flags.String("file", envOr("NOTES_FILE", "notes.json"),
		"file to keep the notes in (env NOTES_FILE)")
	logLevel := flags.String("log-level", envOr("NOTES_LOG_LEVEL", "info"),
		"debug, info, warn or error (env NOTES_LOG_LEVEL)")
	logFormat := flags.String("log-format", envOr("NOTES_LOG_FORMAT", "text"),
		"text or json (env NOTES_LOG_FORMAT)")
	showVersion := flags.Bool("version", false, "print the version and stop")
	flags.Parse(args)

	if *showVersion {
		fmt.Fprintln(out, "notes", version)
		return nil
	}
```

Flag-flagnya ada di `flag.NewFlagSet` dari Bab 32, di-parse dari `args`. `flag.String` dan `flag.Parse` memakai satu set milik
seluruh program, yang juga merupakan variabel tingkat package: test yang memanggil `run` dua kali akan mendefinisikan `-addr`
dua kali, dan program akan crash dengan pesan `flag redefined: addr`. Set sendiri untuk setiap panggilan menghindari masalah
itu.

Sisa `run` menghubungkan bagian-bagiannya, mengikuti urutan panah, dari bawah lebih dulu:

```go
logger, err := newLogger(*logFormat, *logLevel)
if err != nil {
	return err
}
notes, err := store.Open(*dataFile)
if err != nil {
	return fmt.Errorf("could not load the notes: %w", err)
}
app, err := web.New(notes, logger, version)
if err != nil {
	return fmt.Errorf("could not read the template: %w", err)
}
```

`web.New(notes, ...)` adalah tempat store sungguhan dimasukkan. Lalu `run` membuat `http.Server` dengan keempat timeout-nya,
dan memberikannya ke `serve`, yang berisi kode berhenti dengan rapi dari Bab 47a. `envOr`, `parseLevel`, dan `newLogger` ada di
file kedua, `cmd/notes/settings.go`. Sebuah `package main` bisa punya beberapa file, seperti yang ditunjukkan Bab 25, dan
`package main` yang panjang sebaiknya begitu.

Karena `run` menerima argumen dan writer-nya, `cmd/notes/main_test.go` bisa men-test-nya:

```go
func TestVersion(t *testing.T) {
	var out bytes.Buffer
	err := run(context.Background(), []string{"-version"}, &out)
	if err != nil {
		t.Fatalf("run gave error %v", err)
	}
	if out.String() != "notes dev\n" {
		t.Errorf("run printed %q, want \"notes dev\\n\"", out.String())
	}
}
```

`bytes.Buffer` adalah `io.Writer` yang menyimpan apa yang ditulis ke dalamnya, jadi test bisa membaca apa yang dicetak `run`.
Test kedua memeriksa bahwa `-log-format` yang buruk, `-log-level` yang buruk, dan file data yang rusak masing-masing membuat
`run` mengembalikan error.

## Menjalankannya

Semuanya dijalankan dari folder teratas module:

```bash
cd exercises/48/02-notes
go vet ./...
go test ./...
```

Output:

    ok  	notes/cmd/notes	0.015s
    ok  	notes/internal/note	0.004s
    ok  	notes/internal/store	0.006s
    ok  	notes/internal/web	0.011s

```bash
go run ./cmd/notes
```

Output:

    time=2026-11-26T10:20:31.118+07:00 level=INFO msg="server starting" addr=localhost:8080 file=notes.json notes=0 version=dev

Untuk men-test satu package saja, sebutkan foldernya: `go test ./internal/web`. Untuk membuat release-nya, build folder programnya,
dengan versi seperti di Bab 47b:

Windows:

```bash
go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe ./cmd/notes
```

Ubuntu:

```bash
go build -ldflags "-s -w -X main.version=1.0.0" -o notes ./cmd/notes
```

`-X main.version` tetap berfungsi: apa pun foldernya, package sebuah program selalu bernama `main`. Kembali ke folder `Go`-mu dengan
`cd ../../..` kalau sudah selesai.

::: try-this
Di `exercises/48/02-notes/internal/web/web.go`, ubah `http.StatusInternalServerError` di `handleAdd` menjadi
`http.StatusBadRequest`, lalu jalankan `go test ./...`. Hanya satu test yang gagal, dan hanya di satu package. Kembalikan
seperti semula.
:::

## Cara memecah programmu sendiri

Tidak ada satu susunan yang paling benar, tetapi kebiasaan-kebiasaan ini akan membawamu jauh:

- **Mulai dengan satu package.** Pecah ketika sebuah file menjadi panjang, atau ketika kamu ingin men-test satu bagian
  sendirian. Program dua puluh baris tidak butuh `internal`.
- **Pecah menurut tugas, bukan menurut jenis.** `note`, `store`, dan `web` masing-masing melakukan satu hal. Folder bernama
  `models`, `helpers`, atau `utils` mengumpulkan kode yang tidak saling berhubungan, dan tak lama kemudian semuanya meng-import
  folder itu.
- **Taruh aturan di paling bawah.** Package yang berisi aturan tidak meng-import package milikmu, dan tidak tahu apa-apa
  tentang file, web, atau command line.
- **Berikan dependency dari luar.** Jangan pakai variabel tingkat package untuk hal yang berubah, atau yang ingin diganti oleh
  test. Taruh di dalam struct yang dibuat oleh `New`.
- **Deklarasikan interface di tempat pemakaiannya**, hanya dengan method yang dipanggil.
- **Jaga `main` tetap tipis.** `main` membaca dunia nyata, memanggil `run`, lalu keluar. `run` bisa di-test.

Proyek akhir membangun Pencatat Pengeluaran dengan cara ini, dengan satu program, `cmd/expenses`, dan tiga package:
`internal/expense` untuk aturan, `internal/store` untuk file, dan `internal/web` untuk halaman dan API.

## PR

Setiap PR berupa folder dengan `go.mod` sendiri, di `exercises/48/homework/`. `cd` ke foldernya, lalu jalankan perintah dari
sana: `go run ./cmd/<nama>`, `go test ./...`, dan `go vet ./...`. Setiap starter bisa langsung dijalankan.

::: homework
### Soal 1 — main yang tipis

Folder: `exercises/48/homework/02-thin-main/`. `cmd/convert/main.go` mengonversi suhu, dan mencetak error lalu keluar di tiga
tempat. Pindahkan pekerjaannya ke `run(args []string, out io.Writer) error`, dengan `flag.NewFlagSet`, supaya `main` hanya
memanggil `run`, lalu mencetak `convert: ` dan error-nya kalau ada. Kemudian tulis test untuk `run` di `main_test.go`: beberapa
yang mengonversi, dan beberapa yang harus memberikan error.

### Soal 2 — Jam yang bisa diatur

Folder: `exercises/48/homework/05-fake-clock/`. `internal/greet` menyapa dengan `Good morning`, `Good afternoon`, atau `Good evening`,
dan membaca waktunya sendiri dengan `time.Now()`, jadi test-nya hanya bisa memeriksa bagian sapaan yang tidak bergantung pada
waktu. Deklarasikan interface `Clock` di `internal/greet`, dengan satu method, `Now() time.Time`, dan struct `Greeter`, dibuat
dengan `New(clock Clock)`, yang method `Greeting`-nya bertanya ke jamnya. Di `cmd/hello`, berikan jam sungguhan. Di test,
berikan jam palsu yang selalu menyebut waktu yang sama, dan periksa seluruh sapaannya pada pukul 08:00, 11:59, 12:00, 17:59,
dan 18:00.

### Tantangan — Fake store

Folder: `exercises/48/homework/04-fake-store/`. `internal/web` menerima `*store.File`, jadi test-nya butuh file sungguhan, dan
tidak ada yang bisa men-test apa yang terjadi ketika penyimpanan gagal. Deklarasikan interface `Store` di `internal/web` hanya
dengan method yang dipakainya, lalu buat `App` dan `New` menerimanya. Di test, ganti store file dengan store memori, dan
tambahkan test dengan store yang `Add`-nya selalu gagal: API harus menjawab 500 dengan sebuah error.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](48a-interfaces-and-a-thin-main-solutions.html).

Itulah akhir Bab 48. Berikutnya adalah [Proyek akhir: Pencatat Pengeluaran](project-09-expense-tracker.html).
