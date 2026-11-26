# 47. Logging, konfigurasi, dan release

Server dan client sejauh ini berjalan di komputermu sendiri, dimulai dengan `go run`, dan kamu awasi sendiri. Program yang kamu
serahkan ke orang lain, atau kamu biarkan berjalan berhari-hari, butuh beberapa hal lagi. Program itu sebaiknya menulis catatan
yang jelas tentang apa yang dilakukannya. Program itu sebaiknya menerima pengaturannya tanpa ada yang perlu mengubah kode.
Program itu sebaiknya melindungi diri dari client yang lambat, dan berhenti tanpa memotong pengunjung di tengah request. Dan
program itu sebaiknya berupa satu file yang bisa kamu salin ke mana saja, dengan nomor versi di dalamnya.

Bab ini menambahkan hal-hal itu satu per satu, lalu memasukkan semuanya ke server catatan dari Bagian 9. Bab 32 menjanjikan
bagian terakhirnya: membangun dengan benar, dengan nomor versi, file yang lebih kecil, dan build untuk Linux.

## Logging dengan log/slog

Sejauh ini, server melaporkan apa yang terjadi dengan `fmt.Println`. Itu berhasil selama kamu mengawasinya. Begitu tidak ada
yang mengawasi, pesan-pesan itu menjadi **log**: catatan yang dibaca seseorang nanti, sering kali sambil mencari satu masalah di
antara ribuan baris. Baris log yang berguna mengatakan *kapan* sesuatu terjadi, *seberapa serius*, dan detailnya sebagai
pasangan yang jelas. Package standar **`log/slog`** menulis baris seperti itu. Ini `exercises/47/01-slog-basics.go`, di dalam
`main`:

```go
slog.Info("server starting", "addr", "localhost:8080")
slog.Warn("notes file is large", "file", "notes.json", "notes", 950)
slog.Error("could not save", "err", errors.New("disk full"))
slog.Debug("this line is hidden", "reason", "the level is too low")
```

Output:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080
    2026/11/26 10:15:04 WARN notes file is large file=notes.json notes=950
    2026/11/26 10:15:04 ERROR could not save err="disk full"

Tanggal dan jamnya akan sesuai milikmu. Setiap panggilan punya tiga bagian:

- **Level**, dari nama fungsinya. Ada empat: `Debug` untuk detail yang hanya membantu saat memburu bug, `Info` untuk kejadian
  biasa, `Warn` untuk sesuatu yang aneh tetapi berhasil dilewati program, dan `Error` untuk sesuatu yang gagal.
- **Pesan**, teks pendek yang tetap. Pesan mengatakan *apa* yang terjadi, dan selalu sama setiap kali, supaya kamu bisa
  mencarinya.
- **Pasangan key-value**, yang mengatakan *yang mana* dan *berapa banyak*. `"addr", "localhost:8080"` menjadi
  `addr=localhost:8080`. Key-nya berupa string, dan value-nya bisa apa saja: angka, string, error. Value yang berisi spasi
  diberi tanda kutip, seperti `err="disk full"`.

Baris `Debug` tidak muncul. Logger punya **level**, dan membuang setiap baris di bawahnya. Levelnya dimulai dari `Info`, jadi
baris debug tetap tersembunyi sampai kamu memintanya.

Log masuk ke **standard error**, bukan standard output. Bab 32 menjelaskan kenapa keduanya dipisahkan: hasil program masuk ke
stdout, dan pesan tentang program itu masuk ke stderr. Untuk menyimpan log satu kali jalan ke sebuah file, arahkan stderr ke
sana dengan `2>`:

    go run exercises/47/01-slog-basics.go 2> log.txt

Tidak ada yang muncul di layar, dan `log.txt` berisi tiga baris itu.

## Teks, JSON, dan level pilihanmu sendiri

`slog.Info` dan kawan-kawannya memakai logger bawaan yang sudah jadi. Untuk memilih format dan level sendiri, buat logger
dengan `slog.New` dan sebuah **handler**. Handler menentukan bagaimana setiap baris ditulis, dan ke mana. Ini
`exercises/47/02-handlers.go`, di dalam `main`:

```go
// key=value text, one line per entry.
text := slog.New(slog.NewTextHandler(os.Stderr, nil))
text.Info("note added", "id", 3, "length", 12)

// The same entry as JSON, for programs that read logs.
asJSON := slog.New(slog.NewJSONHandler(os.Stderr, nil))
asJSON.Info("note added", "id", 3, "length", 12)

// Debug entries appear only when the level is set to Debug.
options := &slog.HandlerOptions{Level: slog.LevelDebug}
debug := slog.New(slog.NewTextHandler(os.Stderr, options))
debug.Debug("config loaded", "file", "notes.json")

// With returns a logger that adds the same pairs to every entry.
request := text.With("method", "POST", "path", "/notes")
request.Info("request started")
request.Warn("the note is empty")
```

Output:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="note added" id=3 length=12
    {"time":"2026-11-26T10:15:04.5127316+07:00","level":"INFO","msg":"note added","id":3,"length":12}
    time=2026-11-26T10:15:04.512+07:00 level=DEBUG msg="config loaded" file=notes.json
    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="request started" method=POST path=/notes
    time=2026-11-26T10:15:04.512+07:00 level=WARN msg="the note is empty" method=POST path=/notes

Waktu dan zona waktu di ujungnya akan sesuai milikmu.

- **`slog.NewTextHandler(os.Stderr, nil)`** menulis teks `key=value` ke standard error. Bahkan waktu, level, dan pesannya
  sekarang berupa pasangan, sehingga setiap bagian mudah dicari.
- **`slog.NewJSONHandler`** menulis setiap entri sebagai satu objek JSON. Manusia lebih mudah membaca teks, tetapi banyak layanan
  hosting mengumpulkan log dan mencarinya berdasarkan field, dan layanan itu membaca JSON. Panggilan yang sama memberikan format
  mana pun: hanya handler-nya yang berubah.
- **`slog.HandlerOptions`** menyimpan pengaturan handler. `nil` berarti nilai bawaan. `Level: slog.LevelDebug` meloloskan baris
  debug. Keempat levelnya adalah `slog.LevelDebug`, `slog.LevelInfo`, `slog.LevelWarn`, dan `slog.LevelError`.
- **`With`** mengembalikan logger baru yang menambahkan pasangan yang sama ke setiap baris. Handler bisa membuatnya di awal
  request, dan setiap baris yang dicatatnya setelah itu mengatakan request mana pemiliknya.

`slog.SetDefault(logger)` menjadikan logger-mu sebagai logger bawaan, supaya `slog.Info` dan kawan-kawannya memakainya sejak
saat itu. Server catatan di akhir bab ini melakukan itu.

::: try-this
Ubah level di `exercises/47/02-handlers.go` menjadi `slog.LevelWarn`. Baris mana yang hilang? Lalu tambahkan `options` ke
handler JSON juga.
:::

## Pengaturan dari flag dan environment variable

Server catatan butuh pengaturan: alamat untuk mendengarkan, file tempat menyimpan catatan, serta level dan format log. Bab 32
memberi program flag. Ada cara umum kedua untuk memberikan pengaturan: **environment variable**. Setiap
program dimulai dengan daftar nilai teks bernama dari terminal yang menjalankannya. `PATH`, yang memberi tahu Windows di mana
mencari program, adalah salah satunya.

Di PowerShell, kamu mengatur satu variabel untuk jendela yang sedang dipakai dengan `$env:`:

    $env:NOTES_ADDR = "localhost:9090"

Setiap program yang dijalankan dari jendela ini sekarang melihat `NOTES_ADDR`. Tutup jendelanya, dan variabel itu hilang. Untuk
menghapusnya lebih cepat:

    Remove-Item Env:NOTES_ADDR

Layanan hosting dan alat yang menjalankan server sering memberikan pengaturan dengan cara ini, karena tidak perlu mengubah
perintah yang menjalankan program. Flag lebih praktis kalau kamu mengetik perintahnya sendiri. Program yang baik menerima
keduanya, dengan urutan yang jelas: **flag mengalahkan environment variable, dan environment variable mengalahkan nilai bawaan.**
Ini `exercises/47/03-config.go`:

```go
// config holds every setting the program reads at the start.
type config struct {
	addr      string
	dataFile  string
	logLevel  string
	logFormat string
}

// envOr returns the environment variable called name, or fallback when it is
// not set.
func envOr(name, fallback string) string {
	value, ok := os.LookupEnv(name)
	if !ok {
		return fallback
	}
	return value
}
```

`os.LookupEnv` mengembalikan nilainya dan sebuah bool yang mengatakan apakah variabel itu diatur, seperti `hp, ok :=
stats["hp"]` untuk map di Bab 23. Ada juga `os.Getenv`, yang hanya mengembalikan nilainya, dan `""` kalau variabelnya tidak
diatur. Fungsi itu tidak bisa membedakan "tidak diatur" dari "diatur menjadi kosong", jadi `LookupEnv` pilihan yang lebih baik di
sini.

`loadConfig` memberi setiap flag environment variable-nya, atau kalau tidak ada, nilai bawaan, sebagai nilai default-nya:

```go
func loadConfig() (config, error) {
	var cfg config
	flag.StringVar(&cfg.addr, "addr", envOr("NOTES_ADDR", "localhost:8080"),
		"address to listen on (env NOTES_ADDR)")
	flag.StringVar(&cfg.dataFile, "file", envOr("NOTES_FILE", "notes.json"),
		"file to keep the notes in (env NOTES_FILE)")
	flag.StringVar(&cfg.logLevel, "log-level", envOr("NOTES_LOG_LEVEL", "info"),
		"debug, info, warn or error (env NOTES_LOG_LEVEL)")
	flag.StringVar(&cfg.logFormat, "log-format", envOr("NOTES_LOG_FORMAT", "text"),
		"text or json (env NOTES_LOG_FORMAT)")
	flag.Parse()

	_, err := parseLevel(cfg.logLevel)
	if err != nil {
		return config{}, err
	}
	if cfg.logFormat != "text" && cfg.logFormat != "json" {
		return config{}, fmt.Errorf("log format must be text or json, not %q", cfg.logFormat)
	}
	if cfg.addr == "" {
		return config{}, fmt.Errorf("the address is empty")
	}
	return cfg, nil
}
```

Satu trik itu memberikan urutan yang benar. Tanpa flag, flag tetap memakai nilai default-nya, yang sudah berisi environment
variable kalau ada. Dengan flag, nilai yang diketik menggantikannya.

`flag.StringVar` adalah bentuk `flag.String` yang belum pernah kamu lihat. Alih-alih mengembalikan pointer, fungsi ini menerima
alamat variabel yang akan diisi, di sini sebuah field milik `cfg`. Semua pengaturan lalu berakhir di satu struct, yang mudah
dioper ke mana-mana.

`parseLevel` mengubah `"debug"`, `"info"`, `"warn"`, atau `"error"` menjadi `slog.Level`, dengan `switch`, dan mengembalikan
error untuk nilai lainnya. Setiap pengaturan diperiksa di sini, di awal, sebelum program melakukan apa pun. Salah ketik
menghentikan program saat itu juga dengan pesan yang jelas, bukan sejam kemudian di tengah malam.

Tiga kali jalan, di satu jendela PowerShell:

    go run exercises/47/03-config.go
    addr:       localhost:8080
    file:       notes.json
    log level:  info
    log format: text

    $env:NOTES_ADDR = "localhost:9090"
    go run exercises/47/03-config.go
    addr:       localhost:9090
    file:       notes.json
    log level:  info
    log format: text

    go run exercises/47/03-config.go -addr localhost:7070 -log-level loud
    Error: log level must be debug, info, warn or error, not "loud"
    exit status 1

`-h` menampilkan daftar flag, dan setiap nilai default menunjukkan environment variable-nya kalau diatur. Teks bantuannya menyebut
nama variabel-variabelnya, supaya pengguna bisa menemukannya:

      -addr string
        	address to listen on (env NOTES_ADDR) (default "localhost:9090")

Jalankan `Remove-Item Env:NOTES_ADDR` kalau sudah selesai, atau contoh-contoh berikutnya akan mendengarkan di port 9090.

::: warn
Jangan pernah menaruh password atau secret key di dalam kode, atau di nilai default. Siapa pun yang punya `.exe`-nya bisa
menemukannya. Pengaturan seperti itu datang dari environment variable atau dari file yang hanya bisa dibaca oleh orang yang
berhak.
:::

## Timeout untuk server

`http.ListenAndServe` dari Bab 40 menunggu setiap client selama yang client mau. Client yang membuka koneksi lalu mengirim satu
byte per menit membuat koneksi itu terbuka berjam-jam. Beberapa ratus client seperti itu, dan server tidak punya ruang lagi untuk
pengunjung sungguhan. Untuk server yang bisa dijangkau orang lain, buat `http.Server` milikmu sendiri, dengan timeout. Ini
`exercises/47/04-server-timeouts.go`, di dalam `main`:

```go
mux := http.NewServeMux()
mux.HandleFunc("GET /{$}", handleHome)

srv := &http.Server{
	Addr:              "localhost:8080",
	Handler:           mux,
	ReadHeaderTimeout: 5 * time.Second,
	ReadTimeout:       10 * time.Second,
	WriteTimeout:      10 * time.Second,
	IdleTimeout:       60 * time.Second,
}

slog.Info("server starting", "addr", srv.Addr)
err := srv.ListenAndServe()
slog.Error("server stopped", "err", err)
os.Exit(1)
```

`http.Server` adalah struct, dan `http.ListenAndServe` diam-diam membuat satu tanpa batas apa pun. Di sini kamu mengisi
field-nya sendiri. `Handler` adalah router-nya, dibuat dengan `http.NewServeMux` seperti di Bab 45. Batas-batasnya berupa nilai
`time.Duration` dari Bab 35:

| Field | Berapa lama waktu yang didapat client |
|-------|--------------------------------------|
| `ReadHeaderTimeout` | Untuk mengirim baris pertama dan header sebuah request. |
| `ReadTimeout` | Untuk mengirim seluruh request, termasuk body. |
| `WriteTimeout` | Untuk server membaca request, menjalankan handler, dan mengirim jawaban. |
| `IdleTimeout` | Untuk mengirim request berikutnya di koneksi yang tetap dibuka. |

Angka-angka di atas cocok untuk aplikasi kecil dengan form dan API JSON. Handler yang butuh lebih dari sepuluh detik akan
dipotong oleh `WriteTimeout`, jadi server yang mengunggah file besar butuh angka yang lebih besar. `srv.ListenAndServe()`
menjalankannya, dan seperti fungsi dengan nama yang sama, method ini baru kembali kalau ada yang salah.

Jalankan, lalu buka `http://localhost:8080`:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080

Kalau port-nya sudah dipakai, error-nya dicatat dan program keluar dengan kode 1:

    2026/11/26 10:15:04 ERROR server stopped err="listen tcp 127.0.0.1:8080: bind: address already in use"
    exit status 1

Di Windows, bagian akhir pesan setelah `bind:` ditulis dengan kata-kata yang berbeda, seperti di Bab 40.

## Berhenti dengan bersih

Tekan Ctrl+C, dan server di atas langsung mati. Pengunjung yang request-nya sedang berjalan tidak mendapat jawaban, dan
penyimpanan yang baru setengah jalan terpotong. Berhenti dengan bersih, yang sering disebut **graceful shutdown**, punya tiga
langkah: berhenti menerima request baru, biarkan request yang sedang berjalan selesai, lalu keluar. `http.Server` punya method
untuk itu, `Shutdown`, dan Bab 39 sudah menunjukkan cara mendeteksi Ctrl+C dengan `signal.NotifyContext`. Ini
`exercises/47/05-graceful-shutdown.go`. Program ini punya handler yang butuh lima detik:

```go
// handleSlow pretends to do 5 seconds of work.
func handleSlow(w http.ResponseWriter, r *http.Request) {
	time.Sleep(5 * time.Second)
	fmt.Fprintln(w, "Done, after 5 seconds.")
}
```

Pekerjaannya ada di `run`, yang mengembalikan error. Setelah membuat router dan server, seperti di atas, fungsi ini melakukan
ini:

```go
ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
defer stop()

// ListenAndServe runs in its own goroutine, so that this one can wait.
serverErr := make(chan error, 1)
go func() {
	serverErr <- srv.ListenAndServe()
}()
logger.Info("server starting", "addr", srv.Addr)

select {
case err := <-serverErr:
	return err
case <-ctx.Done():
}

// A second Ctrl+C now ends the program at once.
stop()
logger.Info("shutting down", "wait", "up to 10s")

shutdownCtx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
defer cancel()

err := srv.Shutdown(shutdownCtx)
if err != nil {
	return fmt.Errorf("shutdown: %w", err)
}

// After Shutdown, ListenAndServe returns http.ErrServerClosed. That is the
// normal way for it to end.
err = <-serverErr
if !errors.Is(err, http.ErrServerClosed) {
	return err
}
logger.Info("server stopped")
return nil
```

Langkah demi langkah:

- **`ListenAndServe` berjalan di goroutine**, seperti di Bab 36, karena fungsi ini tidak kembali selama server berjalan.
  Hasilnya masuk ke channel `serverErr`. Channel itu punya ruang untuk satu nilai, jadi goroutine-nya tidak pernah menunggu ada
  yang menerimanya.
- **`select`** dari Bab 39 menunggu mana pun yang datang lebih dulu. Kalau server gagal dimulai, misalnya karena port-nya sudah
  dipakai, error-nya tiba di `serverErr`, dan `run` mengembalikannya. Kalau Ctrl+C ditekan, `ctx` dibatalkan, dan kodenya
  berlanjut.
- **`stop()`** berhenti menangkap Ctrl+C, supaya tekanan kedua langsung mengakhiri program, untuk orang yang tidak mau
  menunggu.
- **`srv.Shutdown(shutdownCtx)`** menutup pintu: server berhenti mendengarkan, jadi tidak ada koneksi baru yang masuk. Lalu
  method ini menunggu sampai setiap request yang sedang berjalan mendapat jawabannya. Context dari `context.WithTimeout`
  membatasi penantian itu sampai sepuluh detik. Kalau saat itu masih ada request yang berjalan, `Shutdown` menyerah dan
  mengembalikan error.
- **`<-serverErr`** mengambil hasil `ListenAndServe`. Begitu `Shutdown` dipanggil, fungsi itu mengembalikan
  `http.ErrServerClosed`. Error itu berarti "berhenti seperti yang diminta", jadi `run` memeriksanya dengan `errors.Is` dari Bab
  33, dan tidak melaporkannya sebagai kegagalan.

`main` membuat logger teks, memanggil `run`, dan keluar dengan kode 1 kalau mendapat error.

Untuk melihatnya bekerja, jalankan server, lalu di terminal kedua minta halaman yang lambat:

    curl.exe http://localhost:8080/slow

Selagi `curl.exe` menunggu, tekan Ctrl+C di terminal server. Server mencatat:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="server starting" addr=localhost:8080
    time=2026-11-26T10:15:09.031+07:00 level=INFO msg="shutting down" wait="up to 10s"
    time=2026-11-26T10:15:12.640+07:00 level=INFO msg="server stopped"

dan `curl.exe` tetap mendapat jawabannya:

    Done, after 5 seconds.

`server stopped` muncul beberapa detik setelah `shutting down`: itulah server yang menunggu request yang lambat. Coba hal yang
sama dengan `exercises/47/04-server-timeouts.go`, yang tidak punya `/slow`, tetapi akan memotong request apa pun yang sedang
berjalan: `curl.exe` tidak mendapat jawaban, dan malah mencetak error.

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

    cd exercises/47/06-embed
    go run .

Halaman di `http://localhost:8080` berwarna hijau: stylesheet-nya datang dari dalam program. Sekarang build ke `go-work`, yang
tiga folder di atasnya, lalu jalankan dari sana:

    go build -o ..\..\..\embeddemo.exe .
    cd ..\..\..
    .\embeddemo.exe

Halamannya sama, walaupun tidak ada folder `templates` di `go-work`. File-file itu dibaca satu kali, saat program dibangun. Itu
juga satu hal yang perlu diingat: setelah kamu mengubah template, build lagi. `go run .` membangun setiap kali, jadi selalu
menampilkan file terbaru.

::: try-this
Ubah teks di `exercises/47/06-embed/templates/home.html`. Jalankan `embeddemo.exe` yang lama lagi, dan halamannya tidak berubah.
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

    go vet exercises/47/07-vet-finds.go

Setelah satu atau dua baris yang diawali `#`, yang menyebut nama package-nya, perintah ini melaporkan keduanya:

    exercises\47\07-vet-finds.go:15:2: fmt.Printf format %s reads arg #2, but call has 1 arg
    exercises\47\07-vet-finds.go:16:2: call to slog.Info missing a final value

Di dalam module, jalankan `go vet ./...` dari folder teratas, seperti di Bab 25. Perintah ini memeriksa setiap package, dan
tidak mencetak apa-apa kalau tidak menemukan apa-apa. Jadikan kebiasaan sebelum setiap build yang kamu serahkan ke orang lain.

## Membangun untuk dikirim

Bab 32 membangun `.exe` dengan `go build -o`. Tiga hal lagi membuatnya siap diserahkan.

### Nomor versi

Ketika seseorang melaporkan masalah, pertanyaan pertama adalah "versi berapa yang kamu punya?". Program sebaiknya bisa
menjawabnya. Beri `package main` sebuah variabel:

```go
// version is replaced when building with -ldflags "-X main.version=...".
var version = "dev"
```

lalu atur nilainya saat membangun:

    go build -ldflags "-X main.version=1.0.0" -o notes.exe .

`-ldflags` memberikan pengaturan ke **linker**, langkah terakhir `go build`, yang menggabungkan semuanya menjadi satu file.
`-X main.version=1.0.0` menyuruhnya menaruh `"1.0.0"` di variabel `version` milik package `main`. `go run` atau `go build` biasa
membiarkannya bernilai `"dev"`, jadi salinan yang dibangun sendiri tidak pernah tertukar dengan release sungguhan.

`-X` hanya bekerja pada variabel `string` tingkat package, bukan pada konstanta. Kalau namanya salah, misalnya `main.Version`
dengan huruf kapital, tidak ada yang diganti dan tidak ada yang dilaporkan: programnya hanya mengatakan `dev`. Periksa hasilnya.

### File yang lebih kecil

Linker juga memasukkan tabel nama dan informasi tambahan untuk debugger. Program yang kamu kirim tidak membutuhkannya. `-s`
meninggalkan tabelnya, dan `-w` meninggalkan informasi debugger-nya. Beberapa pengaturan linker masuk ke satu `-ldflags`,
dipisahkan dengan spasi:

    go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe .

`.exe`-nya jelas lebih kecil, sering kali seperempat atau lebih. Kalau programnya crash, pesannya tetap menyebut nama
fungsi-fungsinya, jadi kamu tidak kehilangan apa pun yang akan kamu pakai.

### Membangun untuk Linux

Banyak server menjalankan Linux, bukan Windows. Go bisa membangun program untuk sistem lain dari komputermu sendiri. Ini
disebut **cross-compiling**. Dua pengaturan memilih targetnya: **`GOOS`**, sistem operasinya, dan **`GOARCH`**, jenis
prosesornya. `go env` menunjukkan nilainya sekarang:

    go env GOOS GOARCH
    windows
    amd64

Keduanya environment variable, jadi kamu mengaturnya dengan `$env:`, membangun, lalu menghapusnya lagi:

    $env:GOOS = "linux"
    $env:GOARCH = "amd64"
    go build -ldflags "-s -w -X main.version=1.0.0" -o notes-linux .
    Remove-Item Env:GOOS, Env:GOARCH

`notes-linux` adalah program Linux. Namanya tidak berakhiran `.exe`, karena Linux tidak memakainya, dan program ini tidak bisa
berjalan di Windows. Salin ke komputer Linux, dan program ini berjalan di sana tanpa Go terpasang. Target yang umum:

| `GOOS` | `GOARCH` | Untuk |
|--------|----------|-------|
| `windows` | `amd64` | Kebanyakan PC Windows. |
| `linux` | `amd64` | Kebanyakan server Linux. |
| `linux` | `arm64` | Raspberry Pi dengan sistem 64-bit, dan sebagian server. |
| `darwin` | `arm64` | Mac dengan chip Apple. |

::: warn
Jangan lupa `Remove-Item`. Selama `GOOS` bernilai `linux`, setiap `go build` di jendela itu membuat program Linux, dan `go run`
gagal karena Windows tidak bisa menjalankannya.
:::

Cross-compiling langsung berhasil karena program-program di buku ini murni Go, hanya memakai library standar. File yang
di-embed juga ikut terbawa.

## Menyatukan semuanya: server catatan

`exercises/47/08-notes-server/` adalah server catatan dari Bab 44 dengan daftar JSON dari Bab 45, ditambah semua yang ada di bab
ini. Isinya satu `main.go` yang panjang, dibagi menjadi beberapa bagian:

- **Pengaturan**: `loadConfig` seperti di atas, ditambah flag `-version`, dan `newLogger`, yang membuat logger teks atau JSON
  dengan level yang dipilih.
- **Catatan dan file tempat tinggalnya**: `noteStore` dengan mutex-nya.
- **Web**: handler-handler, dan `logRequests`, yang mencatat setiap request di level debug.
- **Memulai dan menghentikan**: `run`, dengan timeout dan cara berhenti yang bersih.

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

    cd exercises/47/08-notes-server
    go vet ./...
    go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe .
    .\notes.exe -version
    notes 1.0.0

    .\notes.exe -log-level debug
    time=2026-11-26T10:20:31.118+07:00 level=INFO msg="server starting" addr=localhost:8080 file=notes.json notes=0 version=1.0.0

Buka `http://localhost:8080` dan tambahkan catatan. Dengan level debug, setiap request mendapat satu baris, termasuk stylesheet
dan request browser untuk ikon:

    time=2026-11-26T10:20:44.902+07:00 level=INFO msg="note added" id=1
    time=2026-11-26T10:20:44.903+07:00 level=DEBUG msg=request method=POST path=/notes took=1.2073ms
    time=2026-11-26T10:20:44.910+07:00 level=DEBUG msg=request method=GET path=/ took=503.1µs

Tekan Ctrl+C, dan server mencatat `shutting down` dan `server stopped`. `notes.exe` adalah satu-satunya file yang dibutuhkan:
salin ke folder mana pun dan jalankan di sana, dan `notes.json` muncul di folder itu. Kembali ke `go-work` dengan `cd ../../..`
kalau sudah selesai.

Seluruh `main.go` tinggal di satu package, `main`, dan mulai panjang. Bab berikutnya memecah program seperti ini menjadi
beberapa package, masing-masing dengan satu tugas.

::: try-this
Jalankan `notes.exe` dengan `-log-format json`. Lalu atur `$env:NOTES_LOG_LEVEL = "warn"` dan jalankan lagi: baris awalnya
hilang, karena baris itu ada di level info. Hapus variabelnya setelah itu.
:::

## PR

Starter PR ada di `exercises/47/homework/`. Masing-masing bisa langsung dijalankan. Soal 1 sampai 3 berupa file tunggal,
dijalankan dari `go-work`. Tantangannya berupa folder dengan `go.mod` sendiri, jadi `cd` ke foldernya dan pakai `go run .`.

::: homework
### Soal 1 — Catat di log

Buka `exercises/47/homework/01-log-it.go`. Program ini memeriksa pembacaan suhu dan melapor dengan `fmt.Println`. Ubah supaya
memakai `log/slog`: pembacaan normal di level info, pembacaan di atas 30 di level warn, dan pembacaan di bawah -40, sensor yang
rusak, di level error, masing-masing dengan `sensor` dan `celsius`. Catat `checking` di level debug sebelum setiap pemeriksaan.
Flag `-json` memilih handler JSON, dan flag `-debug` menampilkan baris debug. Baris ringkasannya tetap di standard output.

### Soal 2 — Pengaturan dari lingkungan

Buka `exercises/47/homework/02-greeter-config.go`. Beri program ini dua pengaturan, masing-masing dengan flag, environment
variable, dan nilai bawaan: `-name` (`GREET_NAME`, bawaan `friend`) dan `-times` (`GREET_TIMES`, bawaan 1, dari 1 sampai 10).
`GREET_TIMES` yang bukan bilangan bulat, atau `-times` di luar 1 sampai 10, adalah error: cetak ke standard error dan keluar
dengan kode 1.

### Soal 3 — Berhenti dengan bersih

Buka `exercises/47/homework/03-clean-stop.go`. Beri server `ServeMux` sendiri dan `http.Server` dengan keempat timeout,
catat log dengan `slog` alih-alih `fmt.Println`, dan buat Ctrl+C membiarkan request `/wait` yang sedang berjalan selesai.
Kerjakan semuanya di `run(logger) error`, dan keluar dengan kode 1 dari `main` kalau `run` mengembalikan error.

### Tantangan — Kirimkan

Buka folder `exercises/47/homework/04-ship-it`. Server-nya membaca template dari disk, dan alamatnya tetap. Embed template-nya,
ambil alamat dari `-addr`, atau `HELLO_ADDR`, atau `localhost:8080`, tampilkan versi di halaman, dan buat `-version` mencetak
`hello <version>`. Lalu build `hello.exe` dengan versi `1.0.0` ke `go-work` dan jalankan dari sana, dan build versi Linux juga.
:::

Stuck atau sudah selesai? Buka [halaman solusi PR](47-logging-config-shipping-solutions.html).
