# 47. Logging dan pengaturan

Server dan client sejauh ini berjalan di komputermu sendiri, dimulai dengan `go run`, dan kamu awasi sendiri. Program yang kamu
serahkan ke orang lain, atau kamu biarkan berjalan berhari-hari, butuh beberapa hal lagi. Program itu sebaiknya menulis catatan
yang jelas tentang apa yang dilakukannya, dan menerima pengaturannya tanpa ada yang perlu mengubah kode.

Bab ini membahas kedua hal itu: logging dengan `log/slog`, dan pengaturan dari flag dan environment variable. Bab 47a membuat
server berhenti dengan bersih, dan Bab 47b merilis program sebagai satu file dan memasukkan semuanya ke server catatan dari
Bagian 9.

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
sana dengan `2>`. Di PowerShell di Windows, `2>` menambahkan baris-baris error milik PowerShell sendiri di sekitar log-nya dan
menulis file-nya dengan encoding teks yang lain, jadi di Windows perintahnya dijalankan lewat `cmd /c`, terminal Windows yang
lebih lama, yang menulis baris-barisnya apa adanya:

Windows:

```bash
cmd /c "go run exercises/47/01-slog-basics.go 2> log.txt"
```

Ubuntu:

```bash
go run exercises/47/01-slog-basics.go 2> log.txt
```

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
saat itu. Server catatan di Bab 47b melakukan itu.

::: try-this
Ubah level di `exercises/47/02-handlers.go` menjadi `slog.LevelWarn`. Baris mana yang hilang? Lalu tambahkan `options` ke
handler JSON juga.
:::

## Pengaturan dari flag dan environment variable

Server catatan butuh pengaturan: alamat untuk mendengarkan, file tempat menyimpan catatan, serta level dan format log. Bab 32
memberi program flag. Ada cara umum kedua untuk memberikan pengaturan: **environment variable**. Setiap
program dimulai dengan daftar nilai teks bernama dari terminal yang menjalankannya. `PATH`, yang memberi tahu sistem di mana
mencari program, adalah salah satunya.

Kamu mengatur satu variabel untuk jendela terminal yang sedang dipakai dengan `$env:` di PowerShell, atau dengan `export` di
bash di Ubuntu:

Windows:

```bash
$env:NOTES_ADDR = "localhost:9090"
```

Ubuntu:

```bash
export NOTES_ADDR=localhost:9090
```

Setiap program yang dijalankan dari jendela ini sekarang melihat `NOTES_ADDR`. Tutup jendelanya, dan variabel itu hilang. Untuk
menghapusnya lebih cepat:

Windows:

```bash
Remove-Item Env:NOTES_ADDR
```

Ubuntu:

```bash
unset NOTES_ADDR
```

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

Tiga kali jalan, di satu jendela terminal:

```bash
go run exercises/47/03-config.go
```

Output:

    addr:       localhost:8080
    file:       notes.json
    log level:  info
    log format: text

Windows:

```bash
$env:NOTES_ADDR = "localhost:9090"
go run exercises/47/03-config.go
```

Ubuntu:

```bash
export NOTES_ADDR=localhost:9090
go run exercises/47/03-config.go
```

Output:

    addr:       localhost:9090
    file:       notes.json
    log level:  info
    log format: text

```bash
go run exercises/47/03-config.go -addr localhost:7070 -log-level loud
```

Output:

    Error: log level must be debug, info, warn or error, not "loud"
    exit status 1

`-h` menampilkan daftar flag, dan setiap nilai default menunjukkan environment variable-nya kalau diatur. Teks bantuannya menyebut
nama variabel-variabelnya, supaya pengguna bisa menemukannya. Dengan `NOTES_ADDR` yang masih diatur dari atas, minta teks
bantuannya:

```bash
go run exercises/47/03-config.go -h
```

Sebagian dari yang dicetaknya:

Output:

      -addr string
        	address to listen on (env NOTES_ADDR) (default "localhost:9090")

Hapus `NOTES_ADDR` kalau sudah selesai, seperti di atas, atau contoh-contoh berikutnya akan mendengarkan di port 9090.

::: warn
Jangan pernah menaruh password atau secret key di dalam kode, atau di nilai default. Siapa pun yang punya file programnya bisa
menemukannya. Pengaturan seperti itu datang dari environment variable atau dari file yang hanya bisa dibaca oleh orang yang
berhak.
:::

## PR

Starter PR ada di `exercises/47/homework/`. Masing-masing bisa langsung dijalankan. Kedua soal berupa file tunggal, dijalankan
dari folder `Go`-mu.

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
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](47-logging-config-shipping-solutions.html).

Bab ini berlanjut di [47a. Server yang berhenti dengan bersih](47a-stopping-cleanly.html).
