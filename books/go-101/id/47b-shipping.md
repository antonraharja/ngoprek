# 47b. Merilis program

Bab 47 dan 47a membuat server siap berjalan berhari-hari. Halaman ini membuat program siap diserahkan: satu file yang bisa kamu
salin ke mana saja, dengan template dan nomor versinya di dalamnya, diperiksa dengan `go vet`, dan di-build juga untuk sistem
yang lain. Bab 32 menjanjikan bagian ini: membangun dengan benar, dengan nomor versi, file yang lebih kecil, dan build untuk
sistem yang lain. Di akhir halaman, semua yang ada di ketiga halaman masuk ke server catatan dari Bagian 9.

## File di dalam program: embed

Bab 43 membaca template dari sebuah folder dengan `template.ParseFiles`, dan proyek-proyek Bagian 9 bilang "jalankan program ini
dari foldernya sendiri". Path `templates/home.html` itu relatif, jadi program yang dijalankan dari tempat lain tidak bisa
menemukan template-nya. Program yang kamu serahkan ke orang lain tidak boleh bergantung pada hal itu.

Package **`embed`** menaruh file *di dalam* program saat program dibangun. Ini `exercises/47/06-embed/main.go`, sebuah module
dengan folder `templates` dan folder `static` di sebelahnya:

```go
// files holds the folders templates and static, read when the program is
// built. The comment must sit right above the variable, with no space after //.
//
//go:embed templates static
var files embed.FS
```

Baris `//go:embed templates static` terlihat seperti komentar, tetapi sebenarnya **directive**: instruksi untuk `go build`.
Artinya "masukkan folder `templates` dan `static` ke variabel di bawah ini". Variabel itu bertipe `embed.FS`, sistem file kecil
yang hanya bisa dibaca dan tinggal di memori. Aturannya ketat:

- Directive-nya berada tepat di atas variabel tingkat package, dan ditulis `//go:embed`, tanpa spasi setelah `//`. Dengan spasi,
  baris itu hanya komentar, dan variabelnya tetap kosong.
- File-nya harus `import "embed"`.
- Nama-namanya relatif terhadap folder file `.go`, dan tidak bisa naik dengan `..`. Beberapa nama dipisahkan dengan spasi. Nama
  juga bisa berupa satu file, atau pola seperti `templates/*.html`.

Dua fungsi dari bab-bab sebelumnya punya bentuk yang membaca dari sistem file seperti itu:

```go
parsed, err := template.ParseFS(files, "templates/*.html")
```

```go
// The paths inside files start with static/, the same as the URLs.
mux.Handle("GET /static/", http.FileServerFS(files))
```

- **`template.ParseFS`** adalah `template.ParseFiles` untuk `embed.FS`, dan menerima pola seperti `templates/*.html`.
- **`http.FileServerFS`** membuat handler yang menyajikan file dari situ. Request untuk `/static/style.css` mendapat file
  `static/style.css` di dalam `files`.

Jalankan dari foldernya:

```bash
cd exercises/47/06-embed
go run .
```

Halaman di `http://localhost:8080` berwarna hijau: stylesheet-nya datang dari dalam program. Sekarang build ke folder `Go`-mu, yang
tiga folder di atasnya, lalu jalankan dari sana:

Windows:

```bash
go build -o ..\..\..\embeddemo.exe .
cd ..\..\..
.\embeddemo.exe
```

Ubuntu:

```bash
go build -o ../../../embeddemo .
cd ../../..
./embeddemo
```

Halamannya sama, walaupun tidak ada folder `templates` di folder `Go`-mu. File-file itu dibaca satu kali, saat program dibangun. Itu
juga satu hal yang perlu diingat: setelah kamu mengubah template, build lagi. `go run .` membangun setiap kali, jadi selalu
menampilkan file terbaru.

::: try-this
Ubah teks di `exercises/47/06-embed/templates/home.html`. Jalankan program `embeddemo` yang lama lagi, dan halamannya tidak berubah.
Build lagi, dan halamannya berubah.
:::

## Memeriksa dengan go vet

Sebagian kesalahan bisa dikompilasi dan dijalankan, tetapi tetap salah. Ini `exercises/47/07-vet-finds.go`, di dalam `main`:

```go
count := 3
fmt.Printf("Saved %d notes to %s\n", count)
slog.Info("saved", "count", count, "file")
```

Output:

    Saved 3 notes to %!s(MISSING)
    2026/11/26 10:15:04 INFO saved count=3 !BADKEY=file

`%s` tidak punya nilai untuk mengisinya, dan `"file"` adalah key tanpa value, jadi `slog` menandainya `!BADKEY`. Keduanya tidak
menghentikan program. Di log yang tidak dibaca siapa pun sampai ada yang rusak, kesalahan seperti ini tersembunyi berbulan-bulan.

**`go vet`** mencari kesalahan semacam ini tanpa menjalankan program:

```bash
go vet exercises/47/07-vet-finds.go
```

Perintah ini melaporkan keduanya, dengan baris dan kolom masing-masing.

Output:

    exercises\47\07-vet-finds.go:15:32: fmt.Printf format %s reads arg #2, but call has 1 arg
    exercises\47\07-vet-finds.go:16:2: call to slog.Info missing a final value

Di Ubuntu, path-nya memakai `/`, seperti `exercises/47/07-vet-finds.go:15:32:`.

Di dalam module, jalankan `go vet ./...` dari folder teratas, seperti di Bab 25. Perintah ini memeriksa setiap package, dan
tidak mencetak apa-apa kalau tidak menemukan apa-apa. Jadikan kebiasaan sebelum setiap build yang kamu serahkan ke orang lain.

## Membangun untuk dikirim

Bab 32 membangun file program dengan `go build -o`. Tiga hal lagi membuatnya siap diserahkan.

### Nomor versi

Ketika seseorang melaporkan masalah, pertanyaan pertama adalah "versi berapa yang kamu punya?". Program sebaiknya bisa
menjawabnya. Beri `package main` sebuah variabel:

```go
// version is replaced when building with -ldflags "-X main.version=...".
var version = "dev"
```

lalu atur nilainya saat membangun:

Windows:

```bash
go build -ldflags "-X main.version=1.0.0" -o notes.exe .
```

Ubuntu:

```bash
go build -ldflags "-X main.version=1.0.0" -o notes .
```

`-ldflags` memberikan pengaturan ke **linker**, langkah terakhir `go build`, yang menggabungkan semuanya menjadi satu file.
`-X main.version=1.0.0` menyuruhnya menaruh `"1.0.0"` di variabel `version` milik package `main`. `go run` atau `go build` biasa
membiarkannya bernilai `"dev"`, jadi salinan yang dibangun sendiri tidak pernah tertukar dengan release sungguhan.

`-X` hanya bekerja pada variabel `string` tingkat package, bukan pada konstanta. Kalau namanya salah, misalnya `main.Version`
dengan huruf kapital, tidak ada yang diganti dan tidak ada yang dilaporkan: programnya hanya mengatakan `dev`. Periksa hasilnya.

### File yang lebih kecil

Linker juga memasukkan tabel nama dan informasi tambahan untuk debugger, alat yang menjalankan program langkah demi langkah
selagi kamu memburu bug. Program yang kamu kirim tidak membutuhkannya. `-s` membuang tabelnya, dan `-w` membuang informasi
debugger-nya. Sejak Go 1.22, `-s` membuang keduanya, jadi `-w` tidak mengubah apa-apa, tetapi `-s -w` adalah bentuk yang paling
sering kamu lihat. Beberapa pengaturan linker masuk ke satu `-ldflags`,
dipisahkan dengan spasi:

Windows:

```bash
go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe .
```

Ubuntu:

```bash
go build -ldflags "-s -w -X main.version=1.0.0" -o notes .
```

File-nya jelas lebih kecil, sering kali seperempat atau lebih. Kalau programnya crash, pesannya tetap menyebut nama
fungsi-fungsinya, jadi kamu tidak kehilangan apa pun yang akan kamu pakai.

### Membangun untuk sistem yang lain

Banyak server menjalankan Linux, dan orang yang kamu beri program bisa saja memakai Windows. Go bisa membangun program untuk
sistem lain dari komputermu sendiri. Ini
disebut **cross-compiling**. Dua pengaturan memilih targetnya: **`GOOS`**, sistem operasinya, dan **`GOARCH`**, jenis
prosesornya. `go env` menunjukkan nilainya sekarang:

```bash
go env GOOS GOARCH
```

Di Windows, perintah ini mencetak yang berikut. Di Ubuntu, baris pertamanya `linux`.

Output:

    windows
    amd64

Keduanya environment variable. Di Windows, atur keduanya dengan `$env:`, build program Linux, lalu hapus lagi. Di Ubuntu, tulis
keduanya di depan perintah, yang mengaturnya untuk satu perintah itu saja, dan build program Windows:

Windows:

```bash
$env:GOOS = "linux"
$env:GOARCH = "amd64"
go build -ldflags "-s -w -X main.version=1.0.0" -o notes-linux .
Remove-Item Env:GOOS, Env:GOARCH
```

Ubuntu:

```bash
GOOS=windows GOARCH=amd64 go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe .
```

`notes-linux` adalah program Linux. Namanya tidak berakhiran `.exe`, karena Linux tidak memakainya, dan program ini tidak bisa
berjalan di Windows. `notes.exe` adalah program Windows, dan tidak berjalan di Ubuntu. Berikan ke setiap orang file untuk
sistemnya: `notes.exe` ke orang yang memakai Windows, dan file Linux (`notes-linux`, atau `notes` yang dibangun di Ubuntu) ke
orang yang memakai Ubuntu atau server Linux. Program itu berjalan di sana tanpa Go terpasang. Target yang umum:

| `GOOS` | `GOARCH` | Untuk |
|--------|----------|-------|
| `windows` | `amd64` | Kebanyakan PC Windows. |
| `linux` | `amd64` | Kebanyakan server Linux. |
| `linux` | `arm64` | Raspberry Pi dengan sistem 64-bit, dan sebagian server. |
| `darwin` | `arm64` | Mac dengan chip Apple. |

::: warn
Di Windows, jangan lupa `Remove-Item`. Selama `GOOS` bernilai `linux`, setiap `go build` di jendela itu membuat program Linux,
dan `go run` gagal karena Windows tidak bisa menjalankannya. Di Ubuntu, `GOOS=windows` di depan satu perintah tidak tetap
berlaku.
:::

Cross-compiling langsung berhasil karena program-program di buku ini murni Go, hanya memakai library standar. File yang
di-embed juga ikut terbawa.

## Menyatukan semuanya: server catatan

`exercises/47/08-notes-server/` adalah server catatan dari Bab 44 dengan daftar JSON dari Bab 45a, ditambah semua yang ada di Bab 47,
Bab 47a, dan halaman ini. Isinya satu `main.go` yang panjang, dibagi menjadi beberapa bagian:

- **Pengaturan**: `loadConfig` dari Bab 47, ditambah flag `-version`, dan `newLogger`, yang membuat logger teks atau JSON
  dengan level yang dipilih.
- **Catatan dan file tempat tinggalnya**: `noteStore` dengan mutex-nya.
- **Web**: handler-handler, dan `logRequests`, pembungkus dari "Membungkus handler" di Bab 47a, yang mencatat setiap request di level debug.
  Pembungkus ini tidak punya `statusRecorder`, jadi baris-barisnya tidak menyebut status.
- **Memulai dan menghentikan**: `run`, dengan timeout dan cara berhenti yang bersih dari Bab 47a.

Template dan stylesheet-nya di-embed. `main` pendek saja:

```go
func main() {
	cfg, err := loadConfig()
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	if cfg.showVersion {
		fmt.Println("notes", version)
		return
	}

	logger, err := newLogger(cfg)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	slog.SetDefault(logger)

	err = run(cfg)
	if err != nil {
		slog.Error("server failed", "err", err)
		os.Exit(1)
	}
}
```

Error di pengaturan dicetak dengan `fmt`, karena logger-nya belum ada. Sejak itu, semuanya lewat `slog`. Periksa, build, lalu
jalankan:

Windows:

```bash
cd exercises/47/08-notes-server
go vet ./...
go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe .
.\notes.exe -version
```

Ubuntu:

```bash
cd exercises/47/08-notes-server
go vet ./...
go build -ldflags "-s -w -X main.version=1.0.0" -o notes .
./notes -version
```

Output:

    notes 1.0.0

Windows:

```bash
.\notes.exe -log-level debug
```

Ubuntu:

```bash
./notes -log-level debug
```

Output:

    time=2026-11-26T10:20:31.118+07:00 level=INFO msg="server starting" addr=localhost:8080 file=notes.json notes=0 version=1.0.0

Buka `http://localhost:8080` dan tambahkan catatan. Dengan level debug, setiap request mendapat satu baris, termasuk stylesheet
dan request browser untuk ikon. Menambah catatan memberi baris-baris seperti ini.

Output:

    time=2026-11-26T10:20:44.902+07:00 level=INFO msg="note added" id=1
    time=2026-11-26T10:20:44.903+07:00 level=DEBUG msg=request method=POST path=/notes took=1.2073ms
    time=2026-11-26T10:20:44.910+07:00 level=DEBUG msg=request method=GET path=/ took=503.1µs

Tekan Ctrl+C, dan server mencatat `shutting down` dan `server stopped`. File programnya (`notes.exe` atau `notes`) adalah satu-satunya
file yang dibutuhkan: salin ke folder mana pun dan jalankan di sana, dan `notes.json` muncul di folder itu. Kembali ke folder
`Go`-mu dengan `cd ../../..`
kalau sudah selesai.

Seluruh `main.go` tinggal di satu package, `main`, dan mulai panjang. Bab berikutnya memecah program seperti ini menjadi
beberapa package, masing-masing dengan satu tugas.

::: try-this
Jalankan program notes dengan `-log-format json`. Lalu atur `NOTES_LOG_LEVEL` ke `warn` (`$env:NOTES_LOG_LEVEL = "warn"` di
Windows, `export NOTES_LOG_LEVEL=warn` di Ubuntu) dan jalankan lagi: baris awalnya
hilang, karena baris itu ada di level info. Hapus variabelnya setelah itu.
:::

## PR

Starter PR ada di `exercises/47/homework/`. Masing-masing bisa langsung dijalankan. Soal 1 dan 2 berupa file tunggal,
dijalankan dari folder `Go`-mu. Tantangannya berupa folder dengan `go.mod` sendiri, jadi `cd` ke foldernya dan pakai `go run .`.

::: homework
### Soal 1 — Embed aturannya

Buka `exercises/47/homework/06-rules.go`. Program ini mencetak aturan sebuah permainan dari `06-rules.txt`, yang dibacanya dengan
`os.ReadFile` saat mulai, jadi program ini hanya berhasil kalau dijalankan dari folder `Go`-mu. Embed file itu ke variabel
bertipe `string`, lalu cetak aturannya, kemudian jumlah barisnya, misalnya `(5 lines)`: `strings.Count(rules, "\n")` menghitung
newline di dalam teksnya. Variabel `string` tidak butuh `embed.FS`, jadi kodenya tidak pernah menulis `embed.`, tetapi file-nya
tetap harus meng-import `embed`: tulis import-nya sebagai `_ "embed"`, dengan blank identifier di depannya, yang mempertahankan
import yang namanya tidak dipakai kode. Build programnya ke folder `Go`-mu, lalu jalankan dari folder lain untuk menunjukkan
bahwa program itu tidak lagi butuh file teksnya.

### Soal 2 — Tanya go vet

Buka `exercises/47/homework/07-vet-these.go`. Program ini bisa dikompilasi dan dijalankan, tetapi tiga barisnya salah, dan
output-nya menunjukkan itu. Jangan cari sendiri: jalankan `go vet` pada file itu, baca setiap pesannya, dan perbaiki baris yang
disebutnya. Selesai artinya `go vet` tidak mencetak apa pun, dan programnya mencetak `Order 17 for Keiko: 3 items`,
`Total: 4500`, dan baris log yang diakhiri `id=17 total=4500`.

### Tantangan — Kirimkan

Buka folder `exercises/47/homework/04-ship-it`. Server-nya membaca template dari disk, dan alamatnya tetap. Embed template-nya,
ambil alamat dari `-addr`, atau `HELLO_ADDR`, atau `localhost:8080`, tampilkan versi di halaman, dan buat `-version` mencetak
`hello <version>`. Lalu build programnya dengan versi `1.0.0` ke folder `Go`-mu dan jalankan dari sana, dan build versi untuk sistem yang
lain juga.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](47b-shipping-solutions.html).

Itulah akhir Bab 47. Bab berikutnya adalah [Bab 48 — Menyusun program yang lebih besar](48-structuring-a-program.html).
