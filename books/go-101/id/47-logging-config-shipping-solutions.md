# 47. Logging dan pengaturan — Solusi PR

Solusinya ada di `exercises/47/homework/solutions/`. Jalankan dari folder `Go`-mu, seperti biasa. Di semua output-nya, waktunya
akan sesuai milikmu.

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

```bash
go run exercises/47/homework/solutions/01-log-it.go
```

Output:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg=ok sensor=kitchen celsius=24
    time=2026-11-26T10:15:04.512+07:00 level=WARN msg="too hot" sensor=attic celsius=35
    time=2026-11-26T10:15:04.512+07:00 level=ERROR msg="broken sensor" sensor=garden celsius=-99
    time=2026-11-26T10:15:04.512+07:00 level=INFO msg=ok sensor=garage celsius=18
    4 readings, 2 problems

`ok` tidak diberi tanda kutip, karena tidak berisi spasi. Dengan `-json -debug`:

```bash
go run exercises/47/homework/solutions/01-log-it.go -json -debug
```

Dua baris pertamanya.

Output:

    {"time":"2026-11-26T10:15:04.5127316+07:00","level":"DEBUG","msg":"checking","sensor":"kitchen"}
    {"time":"2026-11-26T10:15:04.5127316+07:00","level":"INFO","msg":"ok","sensor":"kitchen","celsius":24}

Tambahkan `2> log.txt` ke perintahnya, lewat `cmd /c` di Windows seperti di bab tadi, dan hanya ringkasannya yang tetap ada di layar.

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
jendela terminal:

```bash
go run exercises/47/homework/solutions/02-greeter-config.go
```

Output:

    Hello, friend!

Windows:

```bash
$env:GREET_NAME = "Arif"
$env:GREET_TIMES = "2"
go run exercises/47/homework/solutions/02-greeter-config.go
```

Ubuntu:

```bash
export GREET_NAME=Arif
export GREET_TIMES=2
go run exercises/47/homework/solutions/02-greeter-config.go
```

Output:

    Hello, Arif!
    Hello, Arif!

```bash
go run exercises/47/homework/solutions/02-greeter-config.go -name Keiko -times 3
```

Output:

    Hello, Keiko!
    Hello, Keiko!
    Hello, Keiko!

Windows:

```bash
$env:GREET_TIMES = "two"
go run exercises/47/homework/solutions/02-greeter-config.go
```

Ubuntu:

```bash
export GREET_TIMES=two
go run exercises/47/homework/solutions/02-greeter-config.go
```

Output:

    Error: GREET_TIMES must be a whole number, not "two"
    exit status 1

```bash
go run exercises/47/homework/solutions/02-greeter-config.go -times 11
```

Output:

    Error: GREET_TIMES must be a whole number, not "two"
    exit status 1

Jalan terakhir menunjukkan sebuah pilihan: `GREET_TIMES` yang rusak tetap error walaupun `-times` diberikan. Nilainya salah
bagaimanapun juga, dan mengatakannya lebih awal lebih baik daripada menyembunyikannya. Hapus kedua variabel, dengan
`Remove-Item Env:GREET_NAME, Env:GREET_TIMES` di Windows atau `unset GREET_NAME GREET_TIMES` di Ubuntu, dan `-times 11` memberikan `Error: times must be from 1 to 10, not 11`.

**Kesalahan umum.**

- Memeriksa rentangnya sebelum `flag.Parse`. Hanya nilai dari lingkungan yang diperiksa, dan `-times 50` lolos.
- Mengabaikan error dari `strconv.Atoi` dan memakai 0. Salah ketik di variabelnya lalu berubah menjadi "tidak menyapa siapa
  pun", tanpa pesan apa pun.
- Memakai `os.Getenv` dan menganggap `""` sebagai "tidak diatur". Itu berjalan di PowerShell, yang menghapus variabel yang
  diisi `""`. Di Ubuntu sebuah variabel bisa ada tetapi kosong, dan `Getenv` tidak bisa membedakannya dari
  variabel yang tidak ada. `LookupEnv` membedakan keduanya, dan kamu yang memutuskan.

## Selesai?

Program-programmu sekarang bisa menulis log di level yang kamu pilih, sebagai teks atau JSON, dan menerima pengaturan dari flag
dan environment variable. Bab 47 berlanjut di [47a. Server yang berhenti dengan bersih](47a-stopping-cleanly.html), yang
melindungi server dari client yang lambat dan menghentikannya tanpa memotong request.
