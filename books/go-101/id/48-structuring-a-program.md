# 48. Menyusun program yang lebih besar

Server catatan di akhir Bab 47b sudah berjalan, dan siap di-release. Server itu juga berupa satu `main.go` dengan lebih dari tiga
ratus baris, dalam satu package. Semuanya bisa melihat semuanya: fungsi mana pun bisa mengubah variabel tingkat package `store`
dan `pages`, dan test di Bab 45b harus mengganti variabel seperti itu sebelum setiap test. Program yang terus tumbuh seperti itu
menjadi sulit dibaca, sulit di-test, dan gampang rusak.

Bab 25 menunjukkan cara memecah kode menjadi beberapa package. Bab ini menunjukkan cara memecah program *sungguhan*: package apa
saja yang dibuat, apa yang ditaruh di mana, dan bagaimana bagian-bagiannya mendapat yang mereka butuhkan tanpa variabel tingkat
package. Bab ini memecah server catatan, dan tidak menambah fitur baru. Bab 48a
menyelesaikannya, dengan interface, `main` yang bisa di-test, dan test-nya. Proyek akhir, Pencatat Pengeluaran, memakai susunan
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

```bash
cd exercises/48/01-layout
go run ./cmd/hello -name Keiko
```

Output:

    Hello, Keiko!

```bash
go run ./cmd/goodbye
```

Output:

    Goodbye, friend.

`./` itu penting. Tanpanya, `go run cmd/hello` mencari package bernama `cmd/hello` di library standar, lalu berhenti dengan
error yang berisi `is not in std`.

`./...` berarti "folder ini dan setiap folder di bawahnya", jadi satu perintah bisa men-test, atau memeriksa, setiap package di
module ini:

```bash
go test ./...
```

Output:

    ?   	layout/cmd/goodbye	[no test files]
    ?   	layout/cmd/hello	[no test files]
    ok  	layout/internal/greet	0.002s

```bash
go vet ./...
```

Waktu test-nya akan berbeda di komputermu. `go vet` tidak mencetak apa-apa kalau tidak menemukan masalah.
`go build` juga menerima folder programnya:

Windows:

```bash
go build -o hello.exe ./cmd/hello
```

Ubuntu:

```bash
go build -o hello ./cmd/hello
```

Tanpa `-o`, programnya diberi nama sesuai foldernya: `hello.exe` di Windows, `hello` di Ubuntu. Itu salah satu alasan untuk
menaruh setiap program di `cmd/<namanya>`: nama folder menjadi nama program. Kembali ke folder `Go`-mu dengan `cd ../../..`
kalau sudah selesai.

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

`exercises/48/02-notes/` adalah server catatan dari Bab 47b, yang sudah dipecah. Server ini melakukan hal yang sama, dengan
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
| `cmd/notes` | Pengaturan, logger, menjalankan dan menghentikan server. | `store` dan `web` |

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

`internal/store/store.go` adalah `noteStore` dari Bab 47b, dengan nama baru:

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

Di Bab 47b, handler-handler memakai dua variabel tingkat package, `store` dan `pages`. Variabel tingkat package dipakai bersama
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
dengan `httptest`, seperti di Bab 45b. `a.logRequests(mux)` adalah pembungkus dari "Membungkus handler" di Bab 47a, yang ditulis
sebagai method supaya bisa memakai `a.logger`.

Masih ada satu hal tentang `App` yang perlu dijelaskan. Field `store`-nya tidak bertipe `*store.File`, tetapi `Store`. Bab 48a
menunjukkan alasannya, dan menyelesaikan pemecahan ini dengan `main` yang tipis dan test-nya.

## PR

Setiap PR berupa folder dengan `go.mod` sendiri, di `exercises/48/homework/`. `cd` ke foldernya, lalu jalankan perintah dari
sana: `go run ./cmd/<nama>`, `go test ./...`, dan `go vet ./...`. Setiap starter bisa langsung dijalankan.

::: homework
### Soal 1 — Alat kata

Folder: `exercises/48/homework/01-word-tools/`. `cmd/topwords/main.go` menghitung kata dan mencetak tiga teratas, semuanya di
`package main`. Pindahkan `countWords` dan `topWords` ke `internal/words`, sebagai `Count` dan `Top`, dan teksnya sebagai
`Sample`, supaya `main` hanya memanggilnya dan mencetak. Lalu tambahkan program kedua, `cmd/longest`, yang mencetak kata
terpanjang di teks yang sama, dengan fungsi baru `words.Longest`.

### Soal 2 — Berikan dari luar

Folder: `exercises/48/homework/03-pass-it-in/`. Jalankan `go test ./...` lebih dulu: satu test gagal, karena kedua test berbagi
satu jumlah pengunjung, sebuah variabel tingkat package di `internal/web/web.go`. Ganti variabel-variabel itu dengan field
sebuah struct `App`, yang dibuat oleh `New(logger, greeting)`, dan jadikan handler serta fungsi bantunya sebagai method. Ubah
test-nya dan `cmd/visits/main.go`, lalu tambahkan test yang menunjukkan bahwa dua `App` menghitung secara terpisah.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](48-structuring-a-program-solutions.html).

Bab ini berlanjut di [48a. Interface dan main yang tipis](48a-interfaces-and-a-thin-main.html).
