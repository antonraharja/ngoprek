# Proyek akhir: Pencatat Pengeluaran

Ini proyek terakhir di buku ini. Isinya satu program yang mencatat apa saja yang kamu belanjakan. Program ini berjalan sebagai server web dengan halaman untuk
manusia dan API JSON untuk program lain, dan file program yang sama juga menjadi client command-line yang berbicara dengan API itu. Hampir tidak ada yang baru di dalamnya:
hanya tiga fungsi library kecil, dan Petunjuk di bawah menunjukkan masing-masing.
Proyek ini memakai aturan di dalam tipe dari Bab 30, file dari Bab 31, subcommand dan flag dari Bab 32, error yang dibungkus dari Bab 33, testing dari Bab 34,
tanggal dari Bab 35, mutex dari Bab 38, Ctrl+C dari Bab 39a, form dan template dari Bab 42 dan 43, penyimpanan dari Bab 44, dan seluruh Bagian 10: API dari
Bab 45a, client dari Bab 46a, logging dan pengaturan dari Bab 47, server yang berhenti dengan bersih dari Bab 47a,
rilis dari Bab 47b, serta susunan folder dari Bab 48 dan 48a.

## Apa yang harus dibuat

Satu program, `expenses`, dengan enam perintah:

| Perintah | Yang dilakukan |
|----------|----------------|
| `expenses serve` | Menjalankan server web: halaman dan API JSON. |
| `expenses add` | Menambah pengeluaran lewat API. |
| `expenses list` | Menampilkan daftar pengeluaran lewat API. |
| `expenses report` | Menampilkan total lewat API. |
| `expenses delete` | Menghapus pengeluaran lewat API. |
| `expenses version` | Mencetak versi. |

Server punya route berikut:

| Route | Yang dilakukan |
|------|----------------|
| `GET /` | Halaman: pengeluaran, total, dan form. `?month=2026-11` menampilkan satu bulan. |
| `POST /expenses` | Menambah pengeluaran dari form, lalu melakukan redirect ke `/`. |
| `POST /expenses/{id}/delete` | Menghapus pengeluaran dari tombolnya, lalu melakukan redirect ke `/`. |
| `GET /api/expenses` | Pengeluaran dalam bentuk JSON. `?month=2026-11` memberikan satu bulan. |
| `POST /api/expenses` | Menambah pengeluaran yang dikirim sebagai JSON. Membalas 201 dengan pengeluaran baru. |
| `GET /api/expenses/{id}` | Satu pengeluaran dalam bentuk JSON. |
| `DELETE /api/expenses/{id}` | Menghapus pengeluaran. Membalas 204 tanpa body. |
| `GET /api/report` | Total dalam bentuk JSON. `?month=2026-11` memberikan satu bulan. |

Aturannya:

- Sebuah pengeluaran punya tanggal, kategori, catatan yang boleh kosong, dan jumlah.
- Tanggalnya hari yang benar-benar ada, ditulis seperti `2026-11-25`. Kategorinya tidak kosong, paling banyak 30 karakter, dan disimpan dalam huruf kecil.
  Catatannya paling banyak 100 karakter. Spasi di sekitar ketiganya dipangkas.
- Jumlahnya diketik seperti `12`, `12.5` atau `12.50`, dan disimpan sebagai sen bulat (`1250`), supaya penjumlahan tidak pernah menghasilkan
  `0.30000000000000004`. Nilainya lebih dari 0 dan paling banyak `1000000.00`.
- Server memberi setiap pengeluaran sebuah ID. Satu ID tidak pernah dipakai dua kali, bahkan setelah server dimulai ulang.
- Pengeluaran disimpan ke `expenses.json`, dan masih ada setelah server dimulai ulang.
- Kesalahan pada apa yang dikirim pengguna mendapat status 400, ID yang tidak dikenal mendapat 404, dan penyimpanan yang gagal mendapat 500. API selalu
  membalas error dengan `{"error": "..."}`.

Dari jalan yang sebenarnya, dengan server berjalan di satu terminal, inilah terminal yang lain. Programnya (`expenses.exe` di
Windows, `expenses` di Ubuntu) dibuat seperti di Membuat release, di bawah. Dengan `go run`, ketik `go run ./cmd/expenses`
sebagai ganti `.\expenses.exe` atau `./expenses`.

Windows:

```bash
.\expenses.exe add -date 2026-11-03 -category food -note lunch 12.50
```

Ubuntu:

```bash
./expenses add -date 2026-11-03 -category food -note lunch 12.50
```

Output:

    Added expense 1: 2026-11-03 food 12.50 lunch

Windows:

```bash
.\expenses.exe add -date 2026-11-04 -category transport 5
```

Ubuntu:

```bash
./expenses add -date 2026-11-04 -category transport 5
```

Output:

    Added expense 2: 2026-11-04 transport 5.00

Windows:

```bash
.\expenses.exe add -date 2026-10-30 -category Food 8
```

Ubuntu:

```bash
./expenses add -date 2026-10-30 -category Food 8
```

Output:

    Added expense 3: 2026-10-30 food 8.00

Windows:

```bash
.\expenses.exe add -date 2026-11-10 -category rent -note "November rent" 500
```

Ubuntu:

```bash
./expenses add -date 2026-11-10 -category rent -note "November rent" 500
```

Output:

    Added expense 4: 2026-11-10 rent 500.00 November rent

`list` menampilkannya menurut tanggal, yang terlama lebih dulu:

Windows:

```bash
.\expenses.exe list
```

Ubuntu:

```bash
./expenses list
```

Output:

      ID  DATE        CATEGORY          AMOUNT  NOTE
       3  2026-10-30  food                8.00
       1  2026-11-03  food               12.50  lunch
       2  2026-11-04  transport           5.00
       4  2026-11-10  rent              500.00  November rent

`report` menjumlahkannya. Kategori yang terbesar lebih dulu, dan bulan yang terlama lebih dulu:

Windows:

```bash
.\expenses.exe report
```

Ubuntu:

```bash
./expenses report
```

Output:

    4 expenses in total

    By category
      rent              500.00
      food               20.50
      transport           5.00

    By month
      2026-10             8.00
      2026-11           517.50

      Total             525.50

Dengan `-month`, `list` maupun `report` hanya melihat satu bulan:

Windows:

```bash
.\expenses.exe report -month 2026-11
```

Ubuntu:

```bash
./expenses report -month 2026-11
```

Output:

    3 expenses in 2026-11

    By category
      rent              500.00
      food               12.50
      transport           5.00

    By month
      2026-11           517.50

      Total             517.50

Menghapus, dan error-error. Setiap error ditulis ke stderr, diawali `expenses:`, dan mengakhiri program dengan exit code 1:

Windows:

```bash
.\expenses.exe delete 2
```

Ubuntu:

```bash
./expenses delete 2
```

Output:

    Deleted expense 2.

Windows:

```bash
.\expenses.exe delete 2
```

Ubuntu:

```bash
./expenses delete 2
```

Output:

    expenses: delete expense 2: the server replied 404: no expense has the id 2

Windows:

```bash
.\expenses.exe add -category food lots
```

Ubuntu:

```bash
./expenses add -category food lots
```

Output:

    expenses: the amount "lots" must be a number like 12.50

Windows:

```bash
.\expenses.exe list -month november
```

Ubuntu:

```bash
./expenses list -month november
```

Output:

    expenses: list expenses: the server replied 400: the month "november" must be written like 2026-11

Data yang sama dari API, dengan curl:

Windows:

```bash
curl.exe http://localhost:8080/api/expenses/1
```

Ubuntu:

```bash
curl http://localhost:8080/api/expenses/1
```

Output:

    {
      "id": 1,
      "date": "2026-11-03",
      "category": "food",
      "note": "lunch",
      "cents": 1250
    }

Windows:

```bash
curl.exe -i http://localhost:8080/api/expenses/99
```

Ubuntu:

```bash
curl -i http://localhost:8080/api/expenses/99
```

Output:

    HTTP/1.1 404 Not Found
    Content-Type: application/json

    {
      "error": "no expense has the id 99"
    }

`curl -i` juga mencetak header `Date` dan `Content-Length`, yang tidak ditampilkan di sini. Buka `http://localhost:8080` di browser untuk melihat
pengeluaran yang sama sebagai halaman, dengan form untuk menambah, tombol **Delete** di setiap baris, dan versinya di bagian bawah.

## Susunan file

Proyek ini berupa module bernama `expenses`, disusun seperti di Bab 48. Kedua versi ada di `projects/09-expense-tracker/`, dengan file yang sama:

    starter/
        go.mod
        cmd/
            expenses/
                main.go
                main_test.go
                commands.go
                client.go
                serve.go
        internal/
            expense/
                expense.go
                expense_test.go
            store/
                store.go
                store_test.go
            web/
                web.go
                api.go
                pages.go
                web_test.go
                templates/
                    home.html
    finished/
        (file yang sama)

`cmd/expenses` adalah programnya, package `main`. Tiga package di bawah `internal/` hanya bisa di-import oleh kode di dalam module ini, dan untuk itulah Bab 48
memakai `internal`.

Untuk mengerjakan starter, masuk ke foldernya. Programnya ada di `./cmd/expenses`, jadi itulah yang diberikan ke `go run`. `go test ./...` menjalankan test
setiap package di module ini:

```bash
cd projects/09-expense-tracker/starter
go run ./cmd/expenses serve
go test ./...
```

Untuk menjalankan versi yang sudah selesai dan test-nya:

```bash
cd projects/09-expense-tracker/finished
go test ./...
go run ./cmd/expenses serve
```

Untuk kembali ke folder `Go`-mu sesudahnya:

```bash
cd ../../..
```

Di folder versi yang sudah selesai, `go test ./...` lulus. Waktunya akan berbeda di komputermu.

Output:

    ok  	expenses/cmd/expenses	0.041s
    ok  	expenses/internal/expense	0.003s
    ok  	expenses/internal/store	0.009s
    ok  	expenses/internal/web	0.014s

Starter bisa langsung dijalankan. `go run ./cmd/expenses serve` menjalankan server, dan halamannya menampilkan `No expenses yet.` Mengirim form mendapat
status 400, dengan baris `TODO: ParseAmount is not written yet` di halaman. Dari terminal kedua, `go run ./cmd/expenses list` mencetak `No expenses.`, dan
`add` berhenti dengan `expenses: TODO: ParseAmount is not written yet`.

File yang sudah selesai di starter: `main.go`, `serve.go`, `web.go`, `pages.go`, template-nya, dan semua file test. TODO-nya ada di file lainnya, masing-masing
dengan komentar yang mengatakan apa yang harus dikerjakan. Di starter, sebagian besar test gagal, dan setiap kegagalan menunjuk ke fungsi yang belum ditulis.
Tugasmu adalah membuat `go test ./...` mengatakan `ok` empat kali.

## Bahan untuk membuatnya

Setiap package punya satu tugas, dan tidak tahu apa-apa tentang tugas package lain:

| Package | Tugasnya | Mengetahui tentang |
|---------|----------|--------------------|
| `internal/expense` | Aturan: pengeluaran yang sah, jumlah, total. | Tidak ada yang lain. |
| `internal/store` | Menyimpan pengeluaran di file JSON, dengan aman dari banyak request. | `expense` |
| `internal/web` | Halaman dan API JSON. | `expense`, dan store lewat sebuah interface |
| `cmd/expenses` | Perintah, flag, client, menjalankan server. | Semuanya |

Arahnya hanya satu. `expense` bisa dipakai oleh aplikasi ponsel, dan `store` oleh program yang sama sekali tidak memakai web.

### Aturan: `internal/expense`

Pengeluaran adalah struct dengan tag JSON, seperti di Bab 45:

```go
type Expense struct {
	ID       int    `json:"id,omitempty"`
	Date     string `json:"date"`
	Category string `json:"category"`
	Note     string `json:"note"`
	Cents    int64  `json:"cents"`
}
```

Tanggalnya tetap string. Tanggal seperti `2026-11-03` terurut dengan benar sebagai teks, dan tujuh karakter pertamanya adalah bulannya, dan hanya itu yang
dibutuhkan program ini.

Di starter, `FormatCents`, `CheckMonth`, `allDigits`, dan tiga fungsi bantu pengurutan sudah ditulis. TODO-nya:

- `New(date, category, note, cents)` memangkas dan memeriksa nilai-nilainya, lalu mengembalikan `Expense` tanpa ID, atau error yang mengatakan apa yang salah.
  Server maupun perintah `add` memanggilnya.
- `ParseAmount(text)` mengubah `"12.5"` menjadi `1250`. Fungsi ini menolak `""`, `"-3"`, `"12."`, `".5"`, `"1,50"` dan `"1.234"`.
- `InMonth(list, month)` menyimpan pengeluaran satu bulan, atau semuanya untuk `""`.
- `Summarize(list)` mengembalikan `Report` dengan jumlah pengeluaran, totalnya, serta total per kategori dan per bulan, yang sudah diurutkan.

Jalankan `go test ./internal/expense` sampai mengatakan `ok`.

### File: `internal/store`

`File` adalah store catatan dari Bab 48, yang sedikit lebih besar. Dia menyimpan `next_id` di file, di sebelah pengeluarannya, dan begitulah satu ID tidak pernah
dipakai dua kali. `Open`, `List` dan `save` sudah ditulis. TODO-nya `Get`, `Add` dan `Delete`. Masing-masing mengunci mutex lebih dulu, seperti `List`. `Add` dan
`Delete` membuat data baru, menyimpannya, dan mempertahankannya hanya kalau penyimpanan berhasil, seperti di Bab 44. ID yang tidak dikenal mengembalikan
`ErrNotFound`, sebuah sentinel error seperti di Bab 33.

Jalankan `go test ./internal/store`.

### Web: `internal/web`

`web` tidak meng-import tipe dari `store`. Dia menyebutkan apa yang dia butuhkan dari sebuah store dengan interface, seperti di Bab 48a:

```go
type Store interface {
	List() []expense.Expense
	Get(id int) (expense.Expense, error)
	Add(e expense.Expense) (expense.Expense, error)
	Delete(id int) error
}
```

`*store.File` punya keempat method ini, jadi `serve.go` bisa memberikannya. Test di `web_test.go` memberikan `memoryStore` sebagai gantinya, sebuah slice
dengan empat method yang sama, jadi test-nya tidak butuh file. Tidak ada variabel di tingkat package: `New` menerima store, logger, dan versi, lalu
menyimpannya di sebuah `App`. Method `Handler` miliknya mengembalikan semua route:

```go
	// Pages for people.
	mux.HandleFunc("GET /{$}", a.handleHome)
	mux.HandleFunc("POST /expenses", a.handleAddForm)
	mux.HandleFunc("POST /expenses/{id}/delete", a.handleDeleteForm)

	// The JSON API for programs.
	mux.HandleFunc("GET /api/expenses", a.handleList)
	mux.HandleFunc("POST /api/expenses", a.handleCreate)
	mux.HandleFunc("GET /api/expenses/{id}", a.handleGet)
	mux.HandleFunc("DELETE /api/expenses/{id}", a.handleDelete)
	mux.HandleFunc("GET /api/report", a.handleReport)

	return a.logRequests(mux)
```

`logRequests` adalah pembungkus dari "Membungkus handler" di Bab 47a, yang ditulis sebagai method supaya bisa memakai
`a.logger`, dengan `statusRecorder` yang sama untuk mencatat status.

`web.go` punya fungsi bantu dari Bab 45a: `writeJSON`, `writeError`, `readJSON` (satu objek JSON, tanpa field yang tidak dikenal, paling banyak 4096 byte) dan
`readID`. Template-nya di-embed, seperti di Bab 47b, jadi file programnya tidak butuh file lain. `pages.go`, sisi halaman, sudah selesai. Di `api.go`, `handleList` dan
`handleGet` sudah ditulis. TODO-nya `handleCreate`, `handleDelete` dan `handleReport`.

Jalankan `go test ./internal/web`.

### Program: `cmd/expenses`

`main` menyiapkan Ctrl+C, seperti di Bab 39a, lalu memanggil `run`. `run` memilih perintahnya, dan mengembalikan setiap error alih-alih mencetaknya, jadi `main`
adalah satu-satunya tempat yang mencetak error dan keluar:

```go
func run(ctx context.Context, args []string, out io.Writer) error {
	if len(args) == 0 {
		return fmt.Errorf("no command given\n%s", usage)
	}

	command := args[0]
	rest := args[1:]
	switch command {
	case "serve":
		return runServe(ctx, rest)
	case "add":
		return runAdd(ctx, rest, out)
	case "list":
		return runList(ctx, rest, out)
	case "report":
		return runReport(ctx, rest, out)
	case "delete":
		return runDelete(ctx, rest, out)
	case "version":
		fmt.Fprintln(out, "expenses", version)
		return nil
	case "help", "-h", "-help", "--help":
		fmt.Fprintln(out, usage)
		return nil
	default:
		return fmt.Errorf("unknown command %q\n%s", command, usage)
	}
}
```

Karena `run` menerima argumennya dan sebuah `io.Writer`, `main_test.go` bisa memanggilnya seperti pengguna, terhadap server sungguhan yang dijalankan dengan
`httptest.NewServer`, lalu membaca apa yang dicetaknya.

Setiap perintah punya `flag.FlagSet` sendiri, seperti di Bab 32, jadi `list` punya `-month` dan `add` punya `-category`. `serve.go` adalah server dari Bab 47 dan 47a:
`slog`, flag dengan environment variable sebagai nilai bawaannya, timeout, dan berhenti dengan rapi saat Ctrl+C. File ini sudah selesai. `client.go` adalah client
dari Bab 46a, dengan `do` dan `List` sudah ditulis. TODO-nya `Add`, `Delete` dan `Report` di `client.go`, serta `runReport` dan `runDelete` di `commands.go`.
`runAdd` dan `runList` sudah selesai, jadi tiru bentuknya.

Jalankan `go test ./...` sekali lagi. Ketika keempat barisnya mengatakan `ok`, programnya selesai.

## Petunjuk

- Kerjakan dari dalam ke luar: `expense`, lalu `store`, lalu `web`, lalu `cmd/expenses`. Setiap package punya test-nya sendiri, dan masing-masing hanya
  butuh package sebelumnya.
- `go test -run TestParseAmount ./internal/expense` menjalankan satu test. Tambahkan `-v` untuk melihat setiap kasusnya.
- Jumlah uang tidak pernah melewati `float64`. `ParseAmount` bekerja pada teksnya, dan `FormatCents` memakai `/ 100` dan `% 100` pada bilangan bulat. Bab 13
  menunjukkan kenapa `0.1 + 0.2` bukan `0.3`.
- `time.Parse(DateLayout, "2026-11-31")` adalah error, karena November punya 30 hari. Satu baris itu memeriksa seluruh tanggal.
- Urutkan dengan `slices.SortFunc` dan fungsi bernama, seperti di Bab 28. Map tidak punya urutan, jadi tanpa pengurutan, laporannya akan keluar dengan urutan
  berbeda di setiap jalan, dan test-nya sesekali gagal.
- `InMonth` dan `toSums` dimulai dari slice kosong, `[]Expense{}`, bukan `nil`. Saat di-encode ke JSON, slice kosong menjadi `[]` dan slice nil menjadi `null`,
  dan client tidak seharusnya menangani keduanya.
- Di `handleCreate`, temukan body yang terlalu besar dengan `errors.As`, seperti di Bab 45a. Itu satu-satunya error dari `readJSON` yang bukan JSON buruk dari client.
- Client memeriksa pengeluaran dengan `expense.New` sebelum mengirimnya, jadi salah ketik langsung mendapat jawaban bahkan tanpa server. Server memeriksa lagi,
  karena program apa pun bisa memanggil API-nya.
- `Expense` punya `omitempty` pada ID-nya. Pengeluaran baru punya ID 0, jadi client tidak mengirim field `id`, dan decoding ketat di server tidak menolaknya.

### Tiga fungsi library yang belum pernah kamu pakai

Komentar TODO menyebut tiga fungsi yang belum dipakai di bab mana pun. Masing-masing kecil.

**`strings.Cut(text, sep)`** memotong `text` di `sep` yang pertama, dan mengembalikan tiga hasil: bagian sebelumnya, bagian
sesudahnya, dan apakah `sep` ditemukan sama sekali. `ParseAmount` memakainya untuk memotong jumlah di titiknya:

```go
before, after, found := strings.Cut("12.5", ".")
fmt.Printf("%q %q %v\n", before, after, found)

before, after, found = strings.Cut("12", ".")
fmt.Printf("%q %q %v\n", before, after, found)
```

Output:

    "12" "5" true
    "12" "" false

**`strconv.ParseInt(text, base, bitSize)`** adalah `strconv.Atoi` untuk `int64`. Base-nya 10 untuk angka desimal biasa, dan
bit size 64 berarti hasilnya harus muat di `int64`:

```go
n, err := strconv.ParseInt("1250", 10, 64)
fmt.Println(n, err)

n, err = strconv.ParseInt("12a", 10, 64)
fmt.Println(n, err)
```

Output:

    1250 <nil>
    0 strconv.ParseInt: parsing "12a": invalid syntax

**`slices.IndexFunc(list, f)`** memanggil `f` pada setiap elemen secara berurutan, dan mengembalikan index elemen pertama yang
membuat `f` mengembalikan `true`, atau -1 kalau tidak ada. `Delete` di store memakainya untuk menemukan pengeluaran dengan
sebuah ID. `f` sering berupa fungsi tanpa nama, seperti di Bab 36:

```go
words := []string{"rice", "tea", "soap"}
i := slices.IndexFunc(words, func(w string) bool {
	return strings.HasPrefix(w, "t")
})
fmt.Println(i)

i = slices.IndexFunc(words, func(w string) bool {
	return strings.HasPrefix(w, "x")
})
fmt.Println(i)
```

Output:

    1
    -1

## Membuat release

Build programnya dengan nomor versi, seperti di Bab 47b. Dari folder `finished` (atau starter-mu, begitu sudah lulus):

Windows:

```bash
go build -ldflags "-X main.version=1.0.0" -o expenses.exe ./cmd/expenses
.\expenses.exe version
```

Ubuntu:

```bash
go build -ldflags "-X main.version=1.0.0" -o expenses ./cmd/expenses
./expenses version
```

Output:

    expenses 1.0.0

Tanpa `-ldflags`, versinya `dev`, yang juga ditampilkan oleh `go run`. Template-nya ada di dalam program, jadi `expenses.exe` (atau `expenses` di Ubuntu) adalah
satu-satunya file yang dibutuhkan siapa pun. Salin ke folder kosong, misalnya `C:\Workspace\expenses` di Windows atau
`~/Workspace/expenses` di Ubuntu, lalu jalankan server di sana:

Windows:

```bash
.\expenses.exe serve
```

Ubuntu:

```bash
./expenses serve
```

Output:

    time=2026-11-25T09:30:12.418+07:00 level=INFO msg="server starting" addr=localhost:8080 file=expenses.json expenses=0 version=1.0.0

Waktu dan zonanya akan mengikuti komputermu. `expenses.json` muncul di folder itu saat pengeluaran pertama disimpan. Biarkan terminal ini terbuka, buka terminal
kedua di folder yang sama, dan pakai client-nya:

Windows:

```bash
.\expenses.exe add -category food -note coffee 3.20
```

Ubuntu:

```bash
./expenses add -category food -note coffee 3.20
```

Output:

    Added expense 1: 2026-11-25 food 3.20 coffee

Tanpa `-date`, `add` memakai tanggal hari ini. Terminal server mencatat setiap perubahan.

Output:

    time=2026-11-25T09:31:40.102+07:00 level=INFO msg="expense added" id=1 category=food cents=320

Tekan Ctrl+C di terminal server. Dia menyelesaikan request yang sedang berjalan, lalu berhenti.

Output:

    time=2026-11-25T09:35:03.771+07:00 level=INFO msg="shutting down"
    time=2026-11-25T09:35:03.772+07:00 level=INFO msg="server stopped"

Sekarang jalankan `list` lagi:

Windows:

```bash
.\expenses.exe list
```

Ubuntu:

```bash
./expenses list
```

Karena tidak ada yang mendengarkan, client-nya mengatakan begitu.

Output:

    expenses: list expenses: could not reach the server (is "expenses serve" running?): Get "http://localhost:8080/api/expenses": dial tcp [::1]:8080: connectex: No connection could be made because the target machine actively refused it.

Itu susunan kata di Windows. Di Ubuntu, akhir barisnya berbeda.

Output:

    expenses: list expenses: could not reach the server (is "expenses serve" running?): Get "http://localhost:8080/api/expenses": dial tcp 127.0.0.1:8080: connect: connection refused

Pengaturannya berasal dari flag, kalau tidak ada dari environment variable, kalau tidak ada juga dari nilai bawaan. `serve -h` menampilkan
daftarnya. Untuk memakai port lain dan log JSON di satu jendela terminal:

Windows:

```bash
$env:EXPENSES_ADDR = "localhost:9090"
.\expenses.exe serve -log-format json -log-level debug
```

Ubuntu:

```bash
export EXPENSES_ADDR=localhost:9090
./expenses serve -log-format json -log-level debug
```

Client juga membaca `EXPENSES_ADDR`, jadi di jendela tempat variabel itu diatur, `add`, `list` dan `report` menemukan server di port 9090 tanpa `-addr`. Dengan
`-log-level debug`, server juga mencatat satu baris untuk setiap request, dengan status dan berapa lama prosesnya.

## Tantangan lebih besar (opsional)

- **Ubah.** Tambahkan `PUT /api/expenses/{id}`, method `Update` di store, dan perintah `expenses edit`. Tulis test-nya lebih dulu.
- **Anggaran.** Biarkan `report` menerima `-budget 400`, lalu cetak berapa yang tersisa bulan ini, atau berapa kelebihan belanjanya.
- **CSV.** Tambahkan `expenses export -month 2026-11`, yang mencetak bulan itu sebagai CSV dengan `encoding/csv`, siap dibuka di spreadsheet.
- **Pencarian.** Tambahkan `?category=food` ke `GET /api/expenses`, dan flag `-category` ke `list`.
- **Halamannya.** Tambahkan tautan di setiap kategori pada tabel total yang hanya menampilkan kategori itu, dan pertahankan bulan yang dipilih saat form
  dikirim.

Tidak ada yang wajib supaya proyek ini selesai.

## Selesai?

Ketika `go test ./...` mengatakan `ok` empat kali, `expenses version` mencetak versi yang kamu pakai saat build, dan pengeluaran yang ditambahkan dari
terminal kedua muncul di halaman dan bertahan setelah server dimulai ulang, Pencatat Pengeluaran selesai. Begitu juga buku ini.

## Ke mana selanjutnya

Lihat lagi apa yang sekarang bisa kamu lakukan. Kamu bisa merencanakan program di atas kertas, membaginya menjadi package yang masing-masing punya satu tugas,
memeriksa input-nya, menyimpan datanya di file, men-test-nya, membuatnya mengerjakan beberapa hal sekaligus, menaruhnya di web dengan halaman dan API, memanggil
API lain, dan memberikannya kepada orang lain sebagai satu file program. Itu cukup untuk membuat sebagian besar alat kecil yang benar-benar dipakai orang.

Langkah terbaik berikutnya adalah program buatanmu sendiri. Pilih sesuatu yang akan kamu atau orang di dekatmu pakai setiap minggu: catatan bacaan, alat yang
merapikan folder foto, papan skor untuk sebuah klub, API kecil untuk aplikasi ponsel. Rencanakan di atas kertas seperti di Bagian 1, mulai dari aturan dan
test-nya, lalu tambahkan web atau command line paling akhir. Kamu akan tersangkut, dan pesan error serta bab-bab di buku ini akan membantumu keluar.

Kalau kamu ingin membaca lebih banyak:

- [A Tour of Go](https://go.dev/tour/) dan [Effective Go](https://go.dev/doc/effective_go) membahas bahasanya sekali lagi, lebih cepat, dengan hal-hal yang
  dilewatkan buku ini, seperti generics.
- [Dokumentasi standard library](https://pkg.go.dev/std) adalah tempat setiap package di buku ini dijelaskan lengkap. Membaca halaman package yang sudah kamu
  pakai, seperti `strings` atau `net/http`, selalu memberikan sesuatu yang berguna.
- [Go by Example](https://gobyexample.com/) punya contoh pendek yang bisa dijalankan untuk hampir setiap tugas.
- Database adalah langkah biasa sesudah file JSON. `database/sql` dengan SQLite atau PostgreSQL butuh driver, package pertamamu dari luar
  standard library, tetapi bentuknya tetap sama dengan proyek ini: ganti `internal/store`, dan pertahankan interface `Store`.

Terima kasih sudah membaca, dan selamat membuat program.
