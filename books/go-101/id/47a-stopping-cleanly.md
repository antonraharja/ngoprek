# 47a. Server yang berhenti dengan bersih

Bab 47 memberi program log dan pengaturan. Halaman ini melanjutkan dengan server-nya sendiri. Server yang bisa dijangkau orang
lain harus melindungi diri dari client yang lambat, dan berhenti tanpa memotong pengunjung di tengah request. Di akhir halaman,
satu pembungkus mencatat setiap request, apa pun route-nya.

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
field-nya sendiri. `Handler` adalah router-nya, dibuat dengan `http.NewServeMux` seperti di Bab 45a. Batas-batasnya berupa nilai
`time.Duration` dari Bab 35:

| Field | Apa yang dibatasinya |
|-------|--------------------------------------|
| `ReadHeaderTimeout` | Waktu bagi client untuk mengirim baris pertama dan header sebuah request. |
| `ReadTimeout` | Waktu bagi client untuk mengirim seluruh request, termasuk body. |
| `WriteTimeout` | Waktu bagi server untuk membaca request, menjalankan handler, dan mengirim jawaban. |
| `IdleTimeout` | Berapa lama koneksi yang terbuka boleh menunggu request berikutnya dari client. Browser membiarkan satu koneksi tetap terbuka dan mengirim beberapa request lewat koneksi itu. |

Angka-angka di atas cocok untuk aplikasi kecil dengan form dan API JSON. Handler yang butuh lebih dari sepuluh detik akan
dipotong oleh `WriteTimeout`, jadi server yang menerima upload besar, atau mengirim file besar, butuh angka yang lebih besar. `srv.ListenAndServe()`
menjalankannya, dan seperti fungsi dengan nama yang sama, method ini baru kembali kalau ada yang salah.

Jalankan, lalu buka `http://localhost:8080`:

```bash
go run exercises/47/04-server-timeouts.go
```

Output:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080

Kalau port-nya sudah dipakai, error-nya dicatat dan program keluar dengan kode 1. Di Windows:

Output:

    2026/11/26 10:15:04 ERROR server stopped err="listen tcp 127.0.0.1:8080: bind: Only one usage of each socket address (protocol/network address/port) is normally permitted."
    exit status 1

Di Ubuntu, bagian akhir pesan setelah `bind:` berbeda, seperti di Bab 40:

Output:

    2026/11/26 10:15:04 ERROR server stopped err="listen tcp 127.0.0.1:8080: bind: address already in use"
    exit status 1

## Berhenti dengan bersih

Tekan Ctrl+C, dan server di atas langsung mati. Pengunjung yang request-nya sedang berjalan tidak mendapat jawaban, dan
penyimpanan yang baru setengah jalan terpotong. Berhenti dengan bersih, yang sering disebut **graceful shutdown**, punya tiga
langkah: berhenti menerima request baru, biarkan request yang sedang berjalan selesai, lalu keluar. `http.Server` punya method
untuk itu, `Shutdown`, dan Bab 39a sudah menunjukkan cara mendeteksi Ctrl+C dengan `signal.NotifyContext`. Ini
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

Windows:

```bash
curl.exe http://localhost:8080/slow
```

Ubuntu:

```bash
curl http://localhost:8080/slow
```

Selagi curl menunggu, tekan Ctrl+C di terminal server. Server mencatat tiga baris.

Output:

    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="server starting" addr=localhost:8080
    time=2026-11-26T10:15:09.031+07:00 level=INFO msg="shutting down" wait="up to 10s"
    time=2026-11-26T10:15:12.640+07:00 level=INFO msg="server stopped"

curl tetap mendapat jawabannya.

Output:

    Done, after 5 seconds.

`server stopped` muncul beberapa detik setelah `shutting down`: itulah server yang menunggu request yang lambat. `exercises/47/04-server-timeouts.go` tidak
punya penghentian yang bersih: tekan Ctrl+C di sana, dan program langsung berakhir, tanpa baris `shutting down`, dan request yang
masih berjalan tidak mendapat jawaban.

::: try-this
Jalankan lagi `exercises/47/05-graceful-shutdown.go` dan minta `/slow`. Kali ini, tekan Ctrl+C dua kali dengan cepat. Tekanan
kedua langsung mengakhiri program, tanpa baris `server stopped`, dan curl tidak mendapat jawaban. Itulah kerja panggilan
`stop()`.
:::

## Membungkus handler

Server catatan di Bab 47b mencatat satu baris untuk setiap request, apa pun route-nya. Menulis baris itu di setiap handler berarti
mengulanginya, dan suatu saat lupa di salah satunya. Sebagai gantinya, satu handler membungkus semua handler lain. Untuk melihat
caranya, mulai dari apa itu handler.

**`http.Handler`** adalah interface dari `net/http`, seperti yang ada di Bab 29. Interface ini punya satu method:

```go
type Handler interface {
	ServeHTTP(w http.ResponseWriter, r *http.Request)
}
```

Apa pun yang punya method itu adalah handler. Router dari `http.NewServeMux` adalah salah satunya: router punya `ServeHTTP`, yang
memilih route dan memanggil fungsinya. Itu sebabnya Bab 45b bisa memanggil `routes().ServeHTTP` di test, dan sebabnya
`http.ListenAndServe` menerima router. Fungsi biasa bukan handler, karena fungsi tidak punya method. **`http.HandlerFunc(f)`**
mengubah fungsi `f` dengan parameter yang tepat menjadi handler: `ServeHTTP`-nya hanya memanggil `f`.

Pembungkus adalah fungsi yang menerima sebuah handler dan mengembalikan handler baru. Handler baru itu melakukan sesuatu,
memanggil handler lama, lalu melakukan sesuatu lagi sesudahnya. Ini `exercises/47/09-wrap-handler.go`:

```go
// logRequests returns a handler that runs next, then logs one line about the
// request: its method, path, status, and how long it took.
func logRequests(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		start := time.Now()
		recorder := &statusRecorder{ResponseWriter: w, status: http.StatusOK}

		next.ServeHTTP(recorder, r)

		slog.Info("request", "method", r.Method, "path", r.URL.Path,
			"status", recorder.status, "took", time.Since(start))
	})
}
```

`main` memberikan `logRequests(mux)` ke `http.ListenAndServe`, jadi setiap request lewat pembungkus itu lebih dulu. Pembungkus
seperti ini sering disebut **middleware**.

Baris log itu seharusnya menyebut status, tetapi status ditulis oleh handler di dalamnya, ke `w`. Jadi pembungkus memberi
handler di dalamnya `ResponseWriter` miliknya sendiri yang mengingat status itu:

```go
// statusRecorder is a ResponseWriter that remembers the status code. It
// embeds the real ResponseWriter, so every other method still works.
type statusRecorder struct {
	http.ResponseWriter
	status int
}

// WriteHeader notes the status, then passes it on to the real ResponseWriter.
func (r *statusRecorder) WriteHeader(status int) {
	r.status = status
	r.ResponseWriter.WriteHeader(status)
}
```

Ini embedding dari Bab 29, dengan sebuah interface di dalam struct. `statusRecorder` mendapat `Header` dan `Write` dari
`ResponseWriter` yang asli, dan `WriteHeader` miliknya sendiri menang atas yang di-embed. `status` dimulai dari 200, karena
handler yang tidak pernah memanggil `WriteHeader` mengirim 200.

Jalankan, dan di terminal kedua minta `/` dan `/nothing`:

```bash
go run exercises/47/09-wrap-handler.go
```

Windows:

```bash
curl.exe http://localhost:8080/
curl.exe http://localhost:8080/nothing
```

Ubuntu:

```bash
curl http://localhost:8080/
curl http://localhost:8080/nothing
```

Terminal server menunjukkan satu baris per request. Waktunya akan berbeda di komputermu.

Output:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080
    2026/11/26 10:15:06 INFO request method=GET path=/ status=200 took=7.462µs
    2026/11/26 10:15:08 INFO request method=GET path=/nothing status=404 took=9.538µs

404 itu datang dari router, bukan dari kodemu, dan pembungkusnya tetap melihatnya.

## PR

Starter PR ada di `exercises/47/homework/`. Masing-masing bisa langsung dijalankan, dari folder `Go`-mu. Keduanya server di
port 8080: hentikan yang satu dengan Ctrl+C sebelum menjalankan yang lain.

::: homework
### Soal 1 — Berhenti dengan bersih

Buka `exercises/47/homework/03-clean-stop.go`. Beri server `ServeMux` sendiri dan `http.Server` dengan keempat timeout,
catat log dengan `slog` alih-alih `fmt.Println`, dan buat Ctrl+C membiarkan request `/wait` yang sedang berjalan selesai.
Kerjakan semuanya di `run(logger) error`, dan keluar dengan kode 1 dari `main` kalau `run` mengembalikan error.

### Soal 2 — Tutup untuk perawatan

Buka `exercises/47/homework/05-maintenance.go`. Program ini mencatat setiap request dengan `logRequests`. Tulis pembungkus
kedua, `maintenance(next http.Handler, on bool) http.Handler`. Selama `on` bernilai true, pembungkus ini menjawab sendiri setiap
request, dengan status 503 (`http.StatusServiceUnavailable`) dan teks `Closed for maintenance. Back soon.`, dan tidak memanggil
`next`. Selama `on` bernilai false, setiap request diteruskan ke `next`. Flag `-maintenance` menyalakannya. Bungkus router-nya
sehingga baris log untuk request yang ditolak menyebut `status=503`.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](47a-stopping-cleanly-solutions.html).

Bab ini berlanjut di [47b. Merilis program](47b-shipping.html).
