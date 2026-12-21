# 47a. Server yang berhenti dengan bersih — Solusi PR

Solusinya ada di `exercises/47/homework/solutions/`. Jalankan dari folder `Go`-mu, seperti biasa, dan hentikan setiap server
dengan Ctrl+C sebelum menjalankan yang berikutnya. Di semua output-nya, waktunya akan sesuai milikmu.

## Soal 1 — Berhenti dengan bersih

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

Jalankan, jalankan `curl.exe http://localhost:8080/wait` (`curl` di Ubuntu) di terminal kedua, lalu tekan Ctrl+C di terminal pertama selagi
menunggu. Server mencatat tiga baris.

Output:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="server starting" addr=localhost:8080
    time=2026-11-26T10:15:05.880+07:00 level=INFO msg="shutting down"
    time=2026-11-26T10:15:07.391+07:00 level=INFO msg="server stopped"

curl mencetak `Finished waiting.`, dan program berakhir tanpa baris `exit status`, karena keluar dengan kode 0. Jalankan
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

## Soal 2 — Tutup untuk perawatan

**Soal.** Tulis pembungkus yang, kalau dinyalakan, menjawab setiap request dengan 503 alih-alih meneruskannya.

**Cara berpikir.** Pembungkus menerima handler dan mengembalikan handler, seperti `logRequests`. Langkah barunya: pembungkus tidak
harus memanggil `next`. Selama toko tutup, pembungkus menjawab sendiri dengan `http.Error`, dan tidak ada handler router yang
berjalan. Selama toko buka, tidak ada yang perlu ditambahkan, jadi `maintenance` bisa mengembalikan `next` itu sendiri.

Urutan pembungkus menentukan siapa melihat apa. Yang paling luar berjalan lebih dulu. Supaya log menampilkan jawaban 503,
`logRequests` harus berada di luar: `logRequests(maintenance(mux, *closed))`.

**Solusi yang dikerjakan.**

```go
// maintenance returns a handler that answers every request with 503 while on
// is true, and passes every request on to next while it is false.
func maintenance(next http.Handler, on bool) http.Handler {
	if !on {
		return next
	}
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		http.Error(w, "Closed for maintenance. Back soon.", http.StatusServiceUnavailable)
	})
}
```

Di `main`:

```go
closed := flag.Bool("maintenance", false, "answer every request with 503")
flag.Parse()

mux := http.NewServeMux()
mux.HandleFunc("GET /{$}", handleHome)

// logRequests is on the outside, so it also logs the 503 answers.
slog.Info("server starting", "addr", "localhost:8080", "maintenance", *closed)
err := http.ListenAndServe("localhost:8080", logRequests(maintenance(mux, *closed)))
```

Jalankan dalam keadaan tutup:

```bash
go run exercises/47/homework/solutions/05-maintenance.go -maintenance
```

Di terminal kedua:

Windows:

```bash
curl.exe http://localhost:8080/
```

Ubuntu:

```bash
curl http://localhost:8080/
```

Output:

    Closed for maintenance. Back soon.

Server mencatat request itu beserta status-nya.

Output:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080 maintenance=true
    2026/11/26 10:15:06 INFO request method=GET path=/ status=503 took=7.727µs

Hentikan dengan Ctrl+C dan jalankan tanpa `-maintenance`: curl mencetak `Welcome to the shop.`, dan log-nya menyebut
`status=200`.

**Kesalahan umum.**

- Membungkus dengan urutan terbalik, `maintenance(logRequests(mux), *closed)`. Selama toko tutup, tidak ada request yang sampai
  ke `logRequests`, jadi tidak ada yang dicatat sama sekali.
- Menulis jawaban dengan `fmt.Fprintln(w, ...)` lebih dulu dan memanggil `w.WriteHeader(http.StatusServiceUnavailable)`
  sesudahnya. Tulisan pertama sudah mengirim status, 200, jadi `WriteHeader` yang belakangan sudah terlambat. curl mendapat
  teksnya dengan status 200, server mencatat `http: superfluous response.WriteHeader call`, dan baris request-nya menyebut
  `status=503`, padahal bukan itu yang dikirim. `http.Error` mengatur status lebih dulu, baru menulis teksnya.
- Memanggil `next.ServeHTTP(w, r)` sesudah `http.Error`, tanpa `return` di antaranya. Jawabannya lalu berisi kedua teks.

## Selesai?

Server-servermu sekarang punya timeout, berhenti dengan bersih saat Ctrl+C, dan mencatat setiap request dari satu pembungkus.
Bab 47 berlanjut di [47b. Merilis program](47b-shipping.html), yang mengubah program menjadi satu file untuk diserahkan.
