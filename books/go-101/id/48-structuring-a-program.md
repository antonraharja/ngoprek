# 48. Menyusun program yang lebih besar

Server catatan di akhir Bab 47 sudah berjalan, dan siap di-release. Server itu juga berupa satu `main.go` dengan lebih dari tiga
ratus baris, dalam satu package. Semuanya bisa melihat semuanya: fungsi mana pun bisa mengubah variabel tingkat package `store`
dan `pages`, dan test di Bab 45 harus mengganti variabel seperti itu sebelum setiap test. Program yang terus tumbuh seperti itu
menjadi sulit dibaca, sulit di-test, dan gampang rusak.

Bab 25 menunjukkan cara memecah kode menjadi beberapa package. Bab ini menunjukkan cara memecah program *sungguhan*: package apa
saja yang dibuat, apa yang ditaruh di mana, dan bagaimana bagian-bagiannya mendapat yang mereka butuhkan tanpa variabel tingkat
package. Bab ini memecah server catatan, dan tidak menambah fitur baru. Proyek akhir, Pencatat Pengeluaran, memakai susunan
yang persis seperti ini.

## Satu module, beberapa program

Satu module bisa berisi lebih dari satu program. Setiap program adalah `package main`, dan karena satu folder adalah satu
package, setiap program butuh folder sendiri. Menurut kebiasaan, folder-folder itu ada di dalam folder bernama `cmd`, dan
package yang dipakai bersama oleh program-program itu ada di dalam folder bernama `internal`. Ini `exercises/48/01-layout/`:

    01-layout/
        go.mod
        cmd/
            hello/
                main.go
            goodbye/
                main.go
        internal/
            greet/
                greet.go
                greet_test.go

`go.mod` memberi module ini nama `layout`. `internal/greet/greet.go` adalah package biasa:

```go
// Hello returns a greeting for name.
func Hello(name string) string {
	return "Hello, " + clean(name) + "!"
}

// Goodbye returns a farewell for name.
func Goodbye(name string) string {
	return "Goodbye, " + clean(name) + "."
}
```

`clean` adalah fungsi bantu privat yang memangkas nama, dan memakai `friend` kalau namanya kosong. `cmd/hello/main.go`
meng-import package itu dengan nama module, lalu folder-foldernya:

```go
import (
	"flag"
	"fmt"

	"layout/internal/greet"
)

func main() {
	name := flag.String("name", "", "who to greet")
	flag.Parse()

	fmt.Println(greet.Hello(*name))
}
```

`cmd/goodbye/main.go` sama, dengan `greet.Goodbye`. Import milikmu sendiri ditaruh di kelompok terpisah di bawah import dari
library standar, supaya gampang dikenali.

Setiap perintah dijalankan dari folder teratas module, folder yang berisi `go.mod`. Untuk menjalankan sebuah program, berikan
path foldernya ke `go run`, diawali `./`:

    cd exercises/48/01-layout
    go run ./cmd/hello -name Keiko
    Hello, Keiko!

    go run ./cmd/goodbye
    Goodbye, friend.

`./` itu penting. Tanpanya, `go run cmd/hello` mencari package bernama `cmd/hello` di library standar, lalu berhenti dengan
error yang berisi `is not in std`.

`./...` berarti "folder ini dan setiap folder di bawahnya", jadi satu perintah bisa mengetes, atau memeriksa, setiap package di
module ini:

    go test ./...
    ?   	layout/cmd/goodbye	[no test files]
    ?   	layout/cmd/hello	[no test files]
    ok  	layout/internal/greet	0.002s

    go vet ./...

Waktunya akan berbeda di komputermu. `go build` juga menerima folder programnya:

    go build -o hello.exe ./cmd/hello

Tanpa `-o`, `.exe`-nya diberi nama sesuai foldernya, `hello.exe`. Itu salah satu alasan untuk menaruh setiap program di
`cmd/<namanya>`: nama folder menjadi nama program. Kembali ke `go-work` dengan `cd ../../..` kalau sudah selesai.

## Arti internal

Bab 25 menunjukkan satu tembok: nama yang huruf pertamanya kecil tidak bisa dipakai di luar package-nya. `internal` adalah
tembok kedua, di sekeliling sekelompok package. **Package di dalam folder bernama `internal` hanya bisa di-import oleh kode di
folder yang berisi `internal`, dan folder-folder di bawahnya.** Di sini, itu berarti semua yang ada di `01-layout`. Kode di
module lain yang mencoba meng-import `layout/internal/greet` ditolak dengan
`use of internal package layout/internal/greet not allowed`.

Jadi kedua tembok itu punya tugas yang berbeda:

- **Huruf kapital** membuat package lain bisa memakai sebuah nama. `greet.Hello` harus diekspor, kalau tidak `cmd/hello`
  tidak bisa memanggilnya.
- **`internal`** mengatakan bahwa package-package itu adalah package lain *dari program ini*, bukan untuk seluruh dunia. Kamu
  bisa mengganti nama `Hello`, atau mengubah apa yang diterimanya, dan hanya kode di module-mu sendiri yang bisa terpengaruh,
  yang bisa kamu perbaiki dalam perubahan yang sama.

Taruh setiap package sebuah aplikasi di `internal`, kecuali kamu memang ingin membaginya dengan program orang lain.

::: try-this
Tambahkan program ketiga ke `exercises/48/01-layout`: `cmd/both/main.go`, yang mencetak sapaan sekaligus salam perpisahan.
Jalankan dengan `go run ./cmd/both`.
:::

## Memecah server catatan

`exercises/48/02-notes/` adalah server catatan dari Bab 47, yang sudah dipecah. Server ini melakukan hal yang sama, dengan
pengaturan yang sama, tetapi stylesheet-nya dihilangkan supaya tetap pendek. Module-nya bernama `notes`:

    02-notes/
        go.mod
        cmd/
            notes/
                main.go
                main_test.go
                settings.go
        internal/
            note/
                note.go
                note_test.go
            store/
                store.go
                store_test.go
            web/
                web.go
                web_test.go
                templates/
                    home.html

Setiap package punya satu tugas, dan tidak tahu apa-apa tentang tugas package lain:

| Package | Tugasnya | Meng-import |
|---------|----------|-------------|
| `internal/note` | Aturan: catatan yang sah itu seperti apa. | Tidak ada package milikmu. |
| `internal/store` | Menyimpan catatan di file JSON, dengan aman dari banyak request. | `note` |
| `internal/web` | Halaman dan daftar JSON. | `note` |
| `cmd/notes` | Pengaturan, logger, menjalankan dan menghentikan server. | Semuanya |

Kalau digambar, setiap panah berarti "meng-import":

```flowchart
N main action 0 1 cmd/notes
N web action 1 0 internal/web
N store action 1 2 internal/store
N note action 2 1 internal/note
E main web
E main store
E web note
E store note
```

Panahnya hanya mengarah ke bawah. `note` ada di paling bawah, dan tidak meng-import package milikmu sama sekali, jadi package
ini paling gampang di-test, dan bisa dipakai oleh program terminal tanpa perubahan, seperti package `guestbook` di proyek Buku
Tamu. `cmd/notes` ada di paling atas, dan merupakan satu-satunya package yang mengenal semua package lain. Tugasnya adalah
menghubungkan mereka.

Panah yang berputar membentuk lingkaran sama sekali tidak diizinkan. Kalau `store` meng-import `web` sementara `web`
meng-import `store`, Go akan berhenti dengan error yang diakhiri `import cycle not allowed`. Ketika dua package seolah saling
membutuhkan, bagian yang dipakai bersama biasanya tempatnya di package ketiga di bawah keduanya, seperti `note` di sini.

### Aturan: internal/note

Package ini berisi tipe `Note` dan pemeriksaan yang harus dilewati setiap catatan baru. Ini `internal/note/note.go`, tanpa
import-nya:

```go
// MaxLength is the most characters a note can have.
const MaxLength = 200

// Note is one note. The JSON tags give the names used in the file and by the
// API.
type Note struct {
	ID      int       `json:"id"`
	Text    string    `json:"text"`
	Created time.Time `json:"created"`
}

// New trims and checks the text, and returns a note without an ID. The store
// gives it an ID when it is added. The errors are meant for people to read.
func New(text string, created time.Time) (Note, error) {
	text = strings.TrimSpace(text)
	if text == "" {
		return Note{}, errors.New("the note is empty")
	}
	if utf8.RuneCountInString(text) > MaxLength {
		return Note{}, fmt.Errorf("the note can have at most %d characters", MaxLength)
	}
	return Note{Text: text, Created: created}, nil
}
```

`New` menerima waktu sebagai argumen, dan tidak memanggil `time.Now` sendiri. Itu membuatnya bisa ditebak, jadi `note_test.go`
bisa memeriksa hasilnya dengan `==`.

Nama package adalah bagian dari setiap nama di luarnya: `note.Note`, `note.New`, `note.MaxLength`. Jadi nama-nama di dalamnya
pendek, dan tidak mengulang nama package-nya. `note.NewNote` akan menyebut "note" dua kali.

### File: internal/store

`internal/store/store.go` adalah `noteStore` dari Bab 47, dengan nama baru:

```go
// File is a store saved to a JSON file. Make one with Open.
type File struct {
	mu       sync.Mutex // protects notes and the file
	filename string
	notes    []note.Note
}
```

Di luar package, namanya terbaca `store.File` dan `store.Open(filename)`. Tipe ini punya dua method, `All() []note.Note` dan
`Add(n note.Note) (note.Note, error)`, dengan isi yang sama seperti sebelumnya. Field-field-nya bernama huruf kecil, jadi
tidak ada package lain yang bisa menyentuh catatannya tanpa lewat method-method itu dan mutex-nya. Di Bab 44, itu aturan yang
harus kamu ingat sendiri. Sekarang Go yang memaksakannya.

### Web: internal/web

Di Bab 47, handler-handler memakai dua variabel tingkat package, `store` dan `pages`. Variabel tingkat package dipakai bersama
oleh seluruh program, dan hanya ada satu. Di test, kamu harus mengaturnya sebelum setiap test, dan harus ingat melakukannya. Dua
server dengan store yang berbeda dalam satu program jadi mustahil.

`internal/web` tidak punya variabel tingkat package, kecuali template yang di-embed, yang tidak pernah berubah. Semua yang
dibutuhkan handler ada di dalam sebuah struct, dan handler-handler itu adalah method-nya. Ini bagian atas
`internal/web/web.go`:

```go
// App holds what the handlers need. Make one with New.
type App struct {
	store   Store
	logger  *slog.Logger
	version string
	page    *template.Template
}

// New reads the embedded template and returns an App that uses this store and
// logger. The version is shown at the bottom of the page.
func New(store Store, logger *slog.Logger, version string) (*App, error) {
	page, err := template.ParseFS(templateFiles, "templates/home.html")
	if err != nil {
		return nil, err
	}
	return &App{store: store, logger: logger, version: version, page: page}, nil
}

// Handler returns every route, wrapped so that each request is logged.
func (a *App) Handler() http.Handler {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", a.handleHome)
	mux.HandleFunc("POST /notes", a.handleAdd)
	mux.HandleFunc("GET /api/notes", a.handleList)
	return a.logRequests(mux)
}
```

Ini disebut **memberikan dependency** (*passing dependencies*): apa pun yang dibutuhkan sebuah bagian, store-nya, logger-nya,
pengaturannya, diberikan kepadanya lewat `New`, dan tidak dicari di variabel global. Lihat apa yang diterima `New`, dan kamu
tahu semua yang dipakai sisi web. Tidak ada yang tersembunyi.

`a.handleHome` adalah method yang dipakai sebagai nilai. Ini fungsi yang sudah mengenal `a`-nya, jadi router bisa memanggilnya
seperti handler mana pun, dan di dalamnya, `a.store` dan `a.logger` sudah tersedia:

```go
func (a *App) handleAdd(w http.ResponseWriter, r *http.Request) {
	n, err := note.New(r.FormValue("text"), time.Now())
	if err != nil {
		a.showHome(w, http.StatusBadRequest, err.Error())
		return
	}

	added, err := a.store.Add(n)
	if err != nil {
		a.logger.Error("save failed", "err", err)
		http.Error(w, "The note could not be saved.", http.StatusInternalServerError)
		return
	}
	a.logger.Info("note added", "id", added.ID)

	http.Redirect(w, r, "/", http.StatusSeeOther)
}
```

`Handler` mengembalikan `http.Handler`, jadi `cmd/notes` bisa memasangnya di `http.Server`-nya, dan test bisa memanggilnya
dengan `httptest`, seperti di Bab 45.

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
dan memberikannya ke `serve`, yang berisi kode berhenti dengan rapi dari Bab 47. `envOr`, `parseLevel`, dan `newLogger` ada di
file kedua, `cmd/notes/settings.go`. Sebuah `package main` bisa punya beberapa file, seperti yang ditunjukkan Bab 25, dan
`package main` yang panjang sebaiknya begitu.

Karena `run` menerima argumen dan writer-nya, `cmd/notes/main_test.go` bisa mengetesnya:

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

    cd exercises/48/02-notes
    go vet ./...
    go test ./...
    ok  	notes/cmd/notes	0.015s
    ok  	notes/internal/note	0.004s
    ok  	notes/internal/store	0.006s
    ok  	notes/internal/web	0.011s

    go run ./cmd/notes
    time=2026-11-26T10:20:31.118+07:00 level=INFO msg="server starting" addr=localhost:8080 file=notes.json notes=0 version=dev

Untuk mengetes satu package saja, sebutkan foldernya: `go test ./internal/web`. Untuk membuat release-nya, build folder programnya,
dengan versi seperti di Bab 47:

    go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe ./cmd/notes

`-X main.version` tetap berfungsi: apa pun foldernya, package sebuah program selalu bernama `main`. Kembali ke `go-work` dengan
`cd ../../..` kalau sudah selesai.

::: try-this
Di `exercises/48/02-notes/internal/web/web.go`, ubah `http.StatusInternalServerError` di `handleAdd` menjadi
`http.StatusBadRequest`, lalu jalankan `go test ./...`. Hanya satu test yang gagal, dan hanya di satu package. Kembalikan
seperti semula.
:::

## Cara memecah programmu sendiri

Tidak ada satu susunan yang paling benar, tetapi kebiasaan-kebiasaan ini akan membawamu jauh:

- **Mulai dengan satu package.** Pecah ketika sebuah file menjadi panjang, atau ketika kamu ingin mengetes satu bagian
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
### Soal 1 — Alat kata

Folder: `exercises/48/homework/01-word-tools/`. `cmd/topwords/main.go` menghitung kata dan mencetak tiga teratas, semuanya di
`package main`. Pindahkan `countWords` dan `topWords` ke `internal/words`, sebagai `Count` dan `Top`, dan teksnya sebagai
`Sample`, supaya `main` hanya memanggilnya dan mencetak. Lalu tambahkan program kedua, `cmd/longest`, yang mencetak kata
terpanjang di teks yang sama, dengan fungsi baru `words.Longest`.

### Soal 2 — main yang tipis

Folder: `exercises/48/homework/02-thin-main/`. `cmd/convert/main.go` mengonversi suhu, dan mencetak error lalu keluar di tiga
tempat. Pindahkan pekerjaannya ke `run(args []string, out io.Writer) error`, dengan `flag.NewFlagSet`, supaya `main` hanya
memanggil `run`, lalu mencetak `convert: ` dan error-nya kalau ada. Kemudian tulis test untuk `run` di `main_test.go`: beberapa
yang mengonversi, dan beberapa yang harus memberikan error.

### Soal 3 — Berikan dari luar

Folder: `exercises/48/homework/03-pass-it-in/`. Jalankan `go test ./...` lebih dulu: satu test gagal, karena kedua test berbagi
satu jumlah pengunjung, sebuah variabel tingkat package di `internal/web/web.go`. Ganti variabel-variabel itu dengan field
sebuah struct `App`, yang dibuat oleh `New(logger, greeting)`, dan jadikan handler serta fungsi bantunya sebagai method. Ubah
test-nya dan `cmd/visits/main.go`, lalu tambahkan test yang menunjukkan bahwa dua `App` menghitung secara terpisah.

### Tantangan — Fake store

Folder: `exercises/48/homework/04-fake-store/`. `internal/web` menerima `*store.File`, jadi test-nya butuh file sungguhan, dan
tidak ada yang bisa mengetes apa yang terjadi ketika penyimpanan gagal. Deklarasikan interface `Store` di `internal/web` hanya
dengan method yang dipakainya, lalu buat `App` dan `New` menerimanya. Di test, ganti store file dengan store memori, dan
tambahkan test dengan store yang `Add`-nya selalu gagal: API harus menjawab 500 dengan sebuah error.
:::

Stuck atau sudah selesai? Buka [halaman solusi PR](48-structuring-a-program-solutions.html).
