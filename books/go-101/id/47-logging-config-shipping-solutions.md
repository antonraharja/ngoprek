# 47. Logging, konfigurasi, dan release — Solusi PR

Solusinya ada di `exercises/47/homework/solutions/`. Jalankan soal 1 sampai 3 dari `go-work`, seperti biasa. Tantangannya berupa
folder dengan `go.mod` sendiri. Di semua output-nya, waktunya akan sesuai milikmu.

## Soal 1 — Catat di log

**Soal.** Ganti `fmt.Println` dengan baris log di level yang tepat, dan biarkan dua flag memilih format dan apakah baris debug
ditampilkan.

**Cara berpikir.** Tiga keputusan yang terpisah. *Format* memilih handler: `NewJSONHandler` atau `NewTextHandler`. *Level*
masuk ke `HandlerOptions`. Level *setiap baris* datang dari method yang kamu panggil: `Info`, `Warn`, `Error`, atau `Debug`. Dua
yang pertama hanya bergantung pada flag, jadi satu fungsi kecil bisa membangun logger-nya sekali saja. Detail yang tadinya
ditempel ke teks, sensor dan suhunya, menjadi pasangan. Pesannya menjadi teks yang tetap, jadi `too hot` sama untuk setiap
sensor.

**Solusi yang dikerjakan.**

```go
func newLogger(asJSON, debug bool) *slog.Logger {
	options := &slog.HandlerOptions{Level: slog.LevelInfo}
	if debug {
		options.Level = slog.LevelDebug
	}
	if asJSON {
		return slog.New(slog.NewJSONHandler(os.Stderr, options))
	}
	return slog.New(slog.NewTextHandler(os.Stderr, options))
}
```

dan di `main`:

```go
asJSON := flag.Bool("json", false, "write the log as JSON")
debug := flag.Bool("debug", false, "show debug lines too")
flag.Parse()

logger := newLogger(*asJSON, *debug)

problems := 0
for _, r := range readings {
	logger.Debug("checking", "sensor", r.sensor)

	if r.celsius < -40 {
		logger.Error("broken sensor", "sensor", r.sensor, "celsius", r.celsius)
		problems++
	} else if r.celsius > 30 {
		logger.Warn("too hot", "sensor", r.sensor, "celsius", r.celsius)
		problems++
	} else {
		logger.Info("ok", "sensor", r.sensor, "celsius", r.celsius)
	}
}

fmt.Printf("%d readings, %d problems\n", len(readings), problems)
```

Tanpa flag:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg=ok sensor=kitchen celsius=24
    time=2026-11-26T10:15:04.512+07:00 level=WARN msg="too hot" sensor=attic celsius=35
    time=2026-11-26T10:15:04.512+07:00 level=ERROR msg="broken sensor" sensor=garden celsius=-99
    time=2026-11-26T10:15:04.512+07:00 level=INFO msg=ok sensor=garage celsius=18
    4 readings, 2 problems

`ok` tidak diberi tanda kutip, karena tidak berisi spasi. Dengan `-json -debug`, baris-baris pertamanya:

    {"time":"2026-11-26T10:15:04.5127316+07:00","level":"DEBUG","msg":"checking","sensor":"kitchen"}
    {"time":"2026-11-26T10:15:04.5127316+07:00","level":"INFO","msg":"ok","sensor":"kitchen","celsius":24}

Tambahkan `2> log.txt` ke perintahnya, dan hanya ringkasannya yang tetap ada di layar.

**Kesalahan umum.**

- Menulis `logger.Warn("too hot: " + r.sensor)`. Ini berhasil, tetapi sensornya sekarang menjadi bagian dari pesan, jadi kamu
  tidak bisa lagi mencari setiap `too hot`, atau setiap baris tentang attic.
- Membuat logger dengan `os.Stdout`. Log dan ringkasannya lalu bercampur di standard output, dan `2> log.txt` tidak menangkap
  apa-apa.
- Memberikan `nil` sebagai options ketika `-debug` diatur, atau membuat options tetapi tidak memberikannya ke handler. Levelnya
  tetap di info, dan baris `checking` tidak pernah muncul.

## Soal 2 — Pengaturan dari lingkungan

**Soal.** Dua pengaturan, masing-masing dari flag, environment variable, atau nilai bawaan, dengan urutan itu, beserta
pemeriksaannya.

**Cara berpikir.** Urutannya datang dari trik di bab tadi: environment variable, atau kalau tidak ada, nilai bawaan, menjadi
nilai default flag. `-name` berupa string, jadi `envOr` dari bab tadi sudah cukup. `-times` berupa angka, tetapi environment
variable selalu berupa teks, jadi `GREET_TIMES` harus lewat `strconv.Atoi`, dan itu bisa gagal. Fungsi kecil `envInt`
mengerjakannya, dan mengembalikan error. Fungsi ini berjalan sebelum flag dibuat, karena flag butuh hasilnya sebagai nilai
default. Pemeriksaan 1 sampai 10 berjalan paling akhir, setelah `flag.Parse`, supaya berlaku untuk nilai yang menang, dari mana
pun asalnya.

**Solusi yang dikerjakan.**

```go
// envInt is envOr for a whole number. A value that is not one is an error.
func envInt(name string, fallback int) (int, error) {
	value, ok := os.LookupEnv(name)
	if !ok {
		return fallback, nil
	}
	n, err := strconv.Atoi(value)
	if err != nil {
		return 0, fmt.Errorf("%s must be a whole number, not %q", name, value)
	}
	return n, nil
}

func loadConfig() (config, error) {
	times, err := envInt("GREET_TIMES", 1)
	if err != nil {
		return config{}, err
	}

	var cfg config
	flag.StringVar(&cfg.name, "name", envOr("GREET_NAME", "friend"),
		"who to greet (env GREET_NAME)")
	flag.IntVar(&cfg.times, "times", times,
		"how many times, from 1 to 10 (env GREET_TIMES)")
	flag.Parse()

	if cfg.times < 1 || cfg.times > 10 {
		return config{}, fmt.Errorf("times must be from 1 to 10, not %d", cfg.times)
	}
	return cfg, nil
}
```

`main` memanggil `loadConfig`, mencetak error ke standard error dengan `os.Exit(1)`, lalu menyapa. Beberapa kali jalan di satu
jendela PowerShell:

    go run exercises/47/homework/solutions/02-greeter-config.go
    Hello, friend!

    $env:GREET_NAME = "Arif"
    $env:GREET_TIMES = "2"
    go run exercises/47/homework/solutions/02-greeter-config.go
    Hello, Arif!
    Hello, Arif!

    go run exercises/47/homework/solutions/02-greeter-config.go -name Keiko -times 3
    Hello, Keiko!
    Hello, Keiko!
    Hello, Keiko!

    $env:GREET_TIMES = "two"
    go run exercises/47/homework/solutions/02-greeter-config.go
    Error: GREET_TIMES must be a whole number, not "two"
    exit status 1

    go run exercises/47/homework/solutions/02-greeter-config.go -times 11
    Error: GREET_TIMES must be a whole number, not "two"
    exit status 1

Jalan terakhir menunjukkan sebuah pilihan: `GREET_TIMES` yang rusak tetap error walaupun `-times` diberikan. Nilainya salah
bagaimanapun juga, dan mengatakannya lebih awal lebih baik daripada menyembunyikannya. Hapus kedua variabel dengan
`Remove-Item Env:GREET_NAME, Env:GREET_TIMES`, dan `-times 11` memberikan `Error: times must be from 1 to 10, not 11`.

**Kesalahan umum.**

- Memeriksa rentangnya sebelum `flag.Parse`. Hanya nilai dari lingkungan yang diperiksa, dan `-times 50` lolos.
- Mengabaikan error dari `strconv.Atoi` dan memakai 0. Salah ketik di variabelnya lalu berubah menjadi "tidak menyapa siapa
  pun", tanpa pesan apa pun.
- Memakai `os.Getenv` dan menganggap `""` sebagai "tidak diatur". Itu berjalan di PowerShell, yang menghapus variabel yang
  diisi `""`. Di Linux dan macOS sebuah variabel bisa ada tetapi kosong, dan `Getenv` tidak bisa membedakannya dari
  variabel yang tidak ada. `LookupEnv` membedakan keduanya, dan kamu yang memutuskan.

## Soal 3 — Berhenti dengan bersih

**Soal.** Beri server timeout, logger `slog`, dan cara berhenti yang bersih saat Ctrl+C.

**Cara berpikir.** Ini `exercises/47/05-graceful-shutdown.go` dengan route yang lain, jadi bangun dari potongan-potongan yang sama
dengan urutan yang sama: router, `http.Server` dengan keempat batas, context untuk Ctrl+C, `ListenAndServe` di goroutine,
`select`, `Shutdown` dengan batas sepuluh detik, dan pemeriksaan `http.ErrServerClosed`. Setiap masalah menjadi error yang
dikembalikan, dan `main` adalah satu-satunya tempat yang keluar dengan kode 1.

**Solusi yang dikerjakan.**

```go
func run(logger *slog.Logger) error {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", handleHome)
	mux.HandleFunc("GET /wait", handleWait)

	srv := &http.Server{
		Addr:              "localhost:8080",
		Handler:           mux,
		ReadHeaderTimeout: 5 * time.Second,
		ReadTimeout:       10 * time.Second,
		WriteTimeout:      10 * time.Second,
		IdleTimeout:       60 * time.Second,
	}

	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	defer stop()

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

	stop()
	logger.Info("shutting down")

	shutdownCtx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
	defer cancel()

	err := srv.Shutdown(shutdownCtx)
	if err != nil {
		return fmt.Errorf("shutdown: %w", err)
	}
	err = <-serverErr
	if !errors.Is(err, http.ErrServerClosed) {
		return err
	}
	logger.Info("server stopped")
	return nil
}

func main() {
	logger := slog.New(slog.NewTextHandler(os.Stderr, nil))

	err := run(logger)
	if err != nil {
		logger.Error("server failed", "err", err)
		os.Exit(1)
	}
}
```

Jalankan, jalankan `curl.exe http://localhost:8080/wait` di terminal kedua, lalu tekan Ctrl+C di terminal pertama selagi
menunggu:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="server starting" addr=localhost:8080
    time=2026-11-26T10:15:05.880+07:00 level=INFO msg="shutting down"
    time=2026-11-26T10:15:07.391+07:00 level=INFO msg="server stopped"

`curl.exe` mencetak `Finished waiting.`, dan program berakhir tanpa baris `exit status`, karena keluar dengan kode 0. Jalankan
dua kali, dan yang kedua mencatat `server failed` dengan error `bind:`, lalu `exit status 1`.

**Kesalahan umum.**

- Memanggil `srv.ListenAndServe()` tanpa goroutine. Fungsi itu tidak kembali selama server berjalan, jadi `select` tidak pernah
  tercapai, dan Ctrl+C tetap langsung mengakhiri program.
- Membuat `serverErr` tanpa buffer, `make(chan error)`. Kalau `run` kembali lebih awal, tidak ada yang menerima, dan
  goroutine-nya menunggu selamanya. Di program ini goroutine itu ikut berakhir bersama programnya, tetapi di dalam test, itu akan
  menjadi goroutine yang tidak pernah selesai.
- Mengembalikan error dari `<-serverErr` tanpa pemeriksaan `errors.Is`. Setiap kali berhenti dengan bersih, program lalu
  mencatat `server failed` dengan `http: Server closed`, dan keluar dengan kode 1.
- Memberikan `ctx` ke `Shutdown`. Context itu sudah dibatalkan, jadi `Shutdown` langsung menyerah, dan request `/wait` terpotong.
  Penantiannya butuh context yang baru.

## Tantangan — Kirimkan

**Soal.** Embed template-nya, ambil alamat dari pengaturan, tambahkan versi, dan build programnya untuk Windows dan Linux.

**Cara berpikir.** Empat perubahan kecil, masing-masing dari satu bagian bab tadi. Template yang di-embed mengganti
`template.ParseFiles` dengan `template.ParseFS`. Alamatnya adalah satu flag dengan `envOr`. Versinya adalah `var` yang bisa
diganti `-ldflags`, diberikan ke template menggantikan `"TODO"`. `-version` adalah flag bool, diperiksa langsung setelah
`flag.Parse`, sebelum hal lain terjadi. Server-nya juga mendapat router dan timeout sendiri, seperti seharusnya sekarang.

**Solusi yang dikerjakan.** Bagian-bagian baru di `main.go`:

```go
// version is replaced when building with -ldflags "-X main.version=...".
var version = "dev"

//go:embed templates
var files embed.FS
```

`handleHome` memberikan `version` ke template. `main` dimulai dengan:

```go
addr := flag.String("addr", envOr("HELLO_ADDR", "localhost:8080"),
	"address to listen on (env HELLO_ADDR)")
showVersion := flag.Bool("version", false, "print the version and stop")
flag.Parse()

if *showVersion {
	fmt.Println("hello", version)
	return
}

parsed, err := template.ParseFS(files, "templates/hello.html")
if err != nil {
	slog.Error("could not parse the template", "err", err)
	os.Exit(1)
}
pages = parsed
```

dan diakhiri dengan `http.Server` di `*addr`, dengan keempat batas, seperti di `exercises/47/04-server-timeouts.go`. Build ke
`go-work`:

    cd exercises/47/homework/solutions/04-ship-it
    go vet ./...
    go build -ldflags "-s -w -X main.version=1.0.0" -o ..\..\..\..\..\hello.exe .

Itu lima folder di atas folder solusi, dan empat dari starter milikmu sendiri. Lalu:

    cd ..\..\..\..\..
    .\hello.exe -version
    hello 1.0.0

    .\hello.exe
    2026/11/26 10:15:04 INFO server starting addr=localhost:8080 version=1.0.0

Halamannya bertuliskan `This is version 1.0.0.`, walaupun `go-work` tidak punya folder `templates`. Untuk Linux, kembali ke
folder module-nya:

    $env:GOOS = "linux"
    $env:GOARCH = "amd64"
    go build -ldflags "-s -w -X main.version=1.0.0" -o hello-linux .
    Remove-Item Env:GOOS, Env:GOARCH

**Kesalahan umum.**

- Menulis `// go:embed templates`, dengan spasi. Itu hanya komentar, jadi `files` kosong, dan `ParseFS` gagal dengan
  `pattern matches no files`.
- Menulis `//go:embed ../templates` atau path lengkap. Nama yang di-embed harus berada di dalam folder module, di bawah file
  `.go`, jadi `go build` menolaknya.
- Menulis `const version = "dev"`. `-X` tidak bisa mengubah konstanta, jadi programnya mengatakan `dev` tanpa peringatan apa
  pun.
- Meng-embed template tetapi masih memanggil `template.ParseFiles`. Dijalankan dari foldernya sendiri, program ini berhasil,
  karena file-nya ada di disk di sana. Dari `go-work`, program ini gagal. Selalu coba `.exe`-nya dari folder lain sebelum kamu
  menyerahkannya.

## Selesai?

Program-programmu sekarang bisa mencatat log, menerima pengaturan, berhenti dengan bersih, dan dikirim sebagai satu file untuk
Windows atau Linux. Bab berikutnya, [Bab 48 — Menyusun program yang lebih besar](48-structuring-a-program.html), memecah program
yang sudah tumbuh panjang menjadi beberapa package, masing-masing dengan satu tugas, siap untuk proyek akhir.
