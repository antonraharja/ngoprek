# 39a. Menghentikan pekerjaan dengan context

Bab 39 memakai `select` dan `time.After` untuk menghentikan satu penantian. Halaman ini
melanjutkan dari sana dengan **context**, yang membawa satu pesan ke setiap goroutine yang
mengerjakan suatu pekerjaan: *berhenti sekarang*. Isinya: batas waktu untuk seluruh pekerjaan,
berhenti saat diminta, worker pool yang berhenti lebih awal, dan Ctrl+C. Dengan semua ini,
kamu punya semua yang dibutuhkan Pencari Duplikat di akhir bagian ini.

## Mengapa context

Timeout di satu `select`, seperti di Bab 39, sudah cukup untuk satu penantian. Tetapi pekerjaan yang
sebenarnya biasanya berupa rantai: `main` memanggil sebuah fungsi, yang memulai para worker,
yang masing-masing mengerjakan banyak langkah. Ketika pengguna menekan Ctrl+C, atau waktunya
habis, **semuanya** harus berhenti. Meneruskan channel `stop` tersendiri ke setiap fungsi
secara manual akan jadi berantakan.

Package `context` menyelesaikan ini. **Context**, bertipe `context.Context`, adalah nilai
yang kamu teruskan ke setiap fungsi yang mengerjakan sebagian pekerjaan. Dia menjawab dua
pertanyaan:

- `ctx.Done()` mengembalikan channel yang **ditutup** ketika pekerjaan harus berhenti.
  Channel yang tertutup langsung siap untuk menerima, seperti yang ditunjukkan Bab 37, jadi
  `select` dengan `case <-ctx.Done():` langsung menyadarinya. Dan karena channel yang
  tertutup siap untuk *setiap* penerima, satu context bisa menghentikan goroutine sebanyak
  apa pun.
- `ctx.Err()` mengatakan alasannya. Nilainya `nil` selama pekerjaan boleh berlanjut. Setelah
  itu, nilainya `context.DeadlineExceeded` (waktunya habis) atau `context.Canceled` (ada yang
  bilang berhenti). Saat dicetak, keduanya berbunyi `context deadline exceeded` dan
  `context canceled`.

Kamu tidak pernah menutup channel `Done` sendiri. Kamu membuat context dengan aturan kapan
dia selesai, dan package `context` yang menutup channel-nya untukmu.

## Timeout: `context.WithTimeout`

Ini `exercises/39/05-with-timeout.go`:

```go
// countSlowly prints the numbers from 1 to n, one every 300 milliseconds. It
// stops early, and returns ctx.Err(), if ctx is done first.
func countSlowly(ctx context.Context, n int) error {
	for i := 1; i <= n; i++ {
		select {
		case <-ctx.Done():
			return ctx.Err()
		case <-time.After(300 * time.Millisecond):
			fmt.Println(" ", i)
		}
	}
	return nil
}

// run counts to n, with limit as the time limit.
func run(n int, limit time.Duration) {
	fmt.Printf("Counting to %d, with %v:\n", n, limit)

	ctx, cancel := context.WithTimeout(context.Background(), limit)
	defer cancel()

	err := countSlowly(ctx, n)
	if err != nil {
		fmt.Println("Stopped:", err)
		return
	}
	fmt.Println("Finished.")
}

func main() {
	run(3, 2*time.Second)
	run(10, time.Second)
}
```

Output:

    Counting to 3, with 2s:
      1
      2
      3
    Finished.
    Counting to 10, with 1s:
      1
      2
      3
    Stopped: context deadline exceeded

Menghitung sampai 3 butuh 900 milidetik, di dalam batas dua detik. Menghitung sampai 10 akan
butuh tiga detik, dan setelah `3`, di 900 milidetik, angka berikutnya baru datang di 1,2
detik. Context-nya selesai di 1 detik, jadi `countSlowly` mengembalikan
`context.DeadlineExceeded`.

Langkah demi langkah:

- **`context.Background()`** adalah context kosong, yang tidak pernah selesai. Setiap
  context dimulai dari sini. Dialah puncak rantainya.
- **`context.WithTimeout(parent, limit)`** membuat context baru yang selesai setelah
  `limit` berlalu. Fungsi ini mengembalikan context-nya dan sebuah **fungsi cancel**.
- **`defer cancel()`** memanggil fungsi cancel ketika `run` selesai. Itu membebaskan apa
  yang dipegang context, seperti timer-nya, bahkan ketika pekerjaannya selesai lebih awal.
  Selalu lakukan ini. `go vet` memperingatkan kalau fungsi cancel tidak pernah dipanggil.
- **`countSlowly(ctx, n)`** menerima context sebagai **parameter pertamanya**, bernama
  `ctx`. Ini kebiasaan Go yang kuat: fungsi apa pun yang mungkin makan waktu, atau yang
  memanggil fungsi seperti itu, menerima `ctx context.Context` lebih dulu.
- Di dalamnya, setiap langkah adalah `select` antara pekerjaan dan `ctx.Done()`. Ketika
  context-nya selesai, fungsi itu mengembalikan `ctx.Err()`, sebuah `error` biasa yang
  ditangani pemanggil seperti error lainnya.

Karena `ctx.Err()` mengembalikan dua nilai error ini, kamu bisa memeriksanya dengan
`errors.Is`, seperti di Bab 33: `errors.Is(err, context.DeadlineExceeded)` bernilai true
ketika waktunya habis, dan `errors.Is(err, context.Canceled)` ketika ada yang membatalkan.

::: try-this
Buka `exercises/39/05-with-timeout.go`. Ubah pemanggilan kedua menjadi
`run(10, 4*time.Second)` dan pastikan program itu selesai. Lalu cari batas terkecil, sampai
100 milidetik terdekat, yang masih membuat hitungan sampai 5 selesai.
:::

## Berhenti saat diminta: `context.WithCancel`

Kadang tidak ada jam. Kamu hanya ingin bilang "berhenti" kapan pun kamu memutuskan.
`context.WithCancel` membuat context yang selesai ketika kamu memanggil fungsi cancel-nya.
Ini `exercises/39/06-cancel.go`:

```go
// worker does one step of work every 400 milliseconds, until ctx is cancelled.
func worker(ctx context.Context, id int) {
	for step := 1; ; step++ {
		select {
		case <-ctx.Done():
			fmt.Printf("worker %d: stopping (%v)\n", id, ctx.Err())
			return
		case <-time.After(400 * time.Millisecond):
			fmt.Printf("worker %d: step %d\n", id, step)
		}
	}
}

func main() {
	ctx, cancel := context.WithCancel(context.Background())
	defer cancel()

	var wg sync.WaitGroup
	for id := 1; id <= 3; id++ {
		wg.Go(func() {
			worker(ctx, id)
		})
	}

	time.Sleep(time.Second)
	fmt.Println("main: cancel")
	cancel()

	wg.Wait()
	fmt.Println("main: every worker has stopped")
}
```

Salah satu kemungkinan hasil jalannya.

Output:

    worker 1: step 1
    worker 3: step 1
    worker 2: step 1
    worker 2: step 2
    worker 1: step 2
    worker 3: step 2
    main: cancel
    worker 3: stopping (context canceled)
    worker 1: stopping (context canceled)
    worker 2: stopping (context canceled)
    main: every worker has stopped

Urutan worker-nya berbeda di setiap kali jalan, tetapi setiap worker mengerjakan dua langkah,
di 400 dan 800 milidetik, sebelum `main` membatalkan di satu detik. **Satu** pemanggilan
`cancel` menghentikan ketiganya, karena mereka semua mengawasi channel `ctx.Done()` yang
sama, dan menutupnya membangunkan setiap worker.

`for step := 1; ; step++` adalah loop `for` tanpa kondisi, jadi dia terus berjalan
sampai ada `return`. Memanggil `cancel` untuk kedua kalinya, seperti yang dilakukan `defer`
di sini, tidak apa-apa.

## Worker pool dengan timeout

Worker pool dari Bab 38 berjalan sampai setiap pekerjaan selesai. Ini pool yang sama dengan
context, supaya dia berhenti ketika waktunya habis. Pengirim dan para worker sama-sama
mengawasi context-nya. Ini `exercises/39/07-pool-with-context.go`:

```go
// doJob pretends to work on job n for 200 milliseconds. It gives up if ctx is
// done first.
func doJob(ctx context.Context, n int) (int, error) {
	select {
	case <-ctx.Done():
		return 0, ctx.Err()
	case <-time.After(200 * time.Millisecond):
		return n * n, nil
	}
}

// worker takes jobs until the channel is closed, or until ctx is done.
func worker(ctx context.Context, jobs <-chan int, results chan<- int) {
	for n := range jobs {
		square, err := doJob(ctx, n)
		if err != nil {
			return
		}
		results <- square
	}
}

// sendJobs sends the numbers from 1 to count, and stops early if ctx is done.
// Either way, it closes jobs.
func sendJobs(ctx context.Context, count int, jobs chan<- int) {
	defer close(jobs)
	for n := 1; n <= count; n++ {
		select {
		case <-ctx.Done():
			return
		case jobs <- n:
		}
	}
}
```

`main` membuat context dengan batas setengah detik, memulai tiga worker dan pengirimnya,
menutup `results` ketika para worker selesai, lalu menghitung hasilnya:

```go
done := 0
for range results {
	done = done + 1
}

fmt.Printf("Finished %d of 20 jobs.\n", done)
if ctx.Err() != nil {
	fmt.Println("Stopped early:", ctx.Err())
}
```

Output:

    Finished 6 of 20 jobs.
    Stopped early: context deadline exceeded

Tiga worker menyelesaikan tiga pekerjaan di 200 milidetik dan tiga lagi di 400. Putaran
ketiga akan berakhir di 600, tetapi context-nya selesai di 500, jadi tiga pekerjaan itu
menyerah di tengah jalan, dan worker-nya selesai. Ikuti bagaimana semuanya berhenti:

- **Pengirim** sedang menunggu untuk mengirim pekerjaan 10, karena tidak ada worker yang
  bebas. `select`-nya punya dua case, pengiriman dan `ctx.Done()`, jadi dia berhenti
  menunggu, selesai, dan `defer close(jobs)`-nya menutup channel. Pengiriman di dalam
  `select` sama bergunanya dengan penerimaan.
- **Setiap worker** sedang berada di dalam `doJob`, yang mengembalikan `ctx.Err()`. Worker
  itu ikut selesai. Bahkan kalau dia sedang di antara pekerjaan, channel `jobs` yang
  tertutup akan mengakhiri loop-nya.
- **Penutup** melihat WaitGroup mencapai nol dan menutup `results`, yang mengakhiri
  loop di `main`.

Tidak ada yang tertinggal menunggu, dan tidak ada goroutine yang bocor. Setiap tempat yang
mungkin menunggu lama, entah pengiriman, penerimaan, atau pekerjaan yang lambat, punya jalan
keluar lewat `ctx.Done()`.

Worker juga bisa memeriksa context tanpa `select`: `if ctx.Err() != nil` adalah cara cepat
untuk bertanya "apakah aku masih boleh memulai pekerjaan ini?" sebelum memulai pekerjaan
yang tidak bisa disela, seperti membaca file. Pencari Duplikat melakukan itu.

::: try-this
Buka `exercises/39/07-pool-with-context.go`. Ubah batasnya menjadi 2 detik. Berapa pekerjaan
yang selesai sekarang? Lalu coba 5 worker dengan batas 500 milidetik.
:::

## Ctrl+C: `signal.NotifyContext`

Ketika kamu menekan Ctrl+C di terminal, sistem operasi mengirim **sinyal interupsi** ke
program yang sedang berjalan. Biasanya, Go langsung mengakhiri program saat itu juga. Apa pun
yang belum disimpan hilang, dan file yang sedang ditulis bisa tertinggal setengah jadi.

`signal.NotifyContext`, dari package `os/signal`, mengubah Ctrl+C menjadi context yang
selesai. Programmu lalu bisa berhenti seperti saat timeout habis: dengan sopan, setelah
membereskan semuanya. Ini `exercises/39/08-ctrl-c.go`:

```go
func main() {
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	defer stop()

	fmt.Println("Working. Press Ctrl+C to stop.")

	ticker := time.NewTicker(time.Second)
	defer ticker.Stop()

	seconds := 0
	for {
		select {
		case <-ticker.C:
			seconds = seconds + 1
			fmt.Println("Still working, second", seconds)
		case <-ctx.Done():
			stop() // a second Ctrl+C now ends the program at once
			fmt.Println("Ctrl+C pressed. Saving and closing...")
			time.Sleep(500 * time.Millisecond) // pretend to save
			fmt.Printf("Stopped cleanly after %d seconds.\n", seconds)
			return
		}
	}
}
```

Jalankan, tunggu beberapa detik, lalu tekan Ctrl+C.

Output:

    Working. Press Ctrl+C to stop.
    Still working, second 1
    Still working, second 2
    Still working, second 3
    Ctrl+C pressed. Saving and closing...
    Stopped cleanly after 3 seconds.

- **`signal.NotifyContext(parent, os.Interrupt)`** mengembalikan context yang selesai
  ketika program menerima interupsi, dan sebuah fungsi, di sini bernama `stop`.
  `os.Interrupt` adalah sinyal yang dikirim Ctrl+C, di Windows maupun di Ubuntu.
- **`stop()`** mengembalikan keadaan seperti semula: setelahnya, Ctrl+C kembali langsung
  mengakhiri program. `defer stop()` melakukan itu di akhir. Memanggilnya begitu Ctrl+C
  pertama datang berarti pengguna yang tidak sabar bisa menekan Ctrl+C sekali lagi untuk
  keluar tanpa menunggu proses beres-beres.
- Sisanya adalah loop dari contoh ticker di Bab 39, dengan `ctx.Done()` sebagai ganti
  batas waktu.

Karena hasilnya context biasa, semua yang ada di halaman ini bisa dipakai dengannya. Teruskan
`ctx` ke para worker-mu, dan Ctrl+C menghentikan seluruh pool. `ctx.Err()` bernilai
`context.Canceled` setelah Ctrl+C.

::: warn
`os.Exit`, dari Bab 32, mengakhiri program tanpa menjalankan pemanggilan yang di-`defer`.
Kalau `main` keluar dengan kode error setelah context-nya selesai, panggil `stop()` (atau
`cancel()`) sendiri lebih dulu, seperti ini:

```go
if err != nil {
	fmt.Fprintln(os.Stderr, "Error:", err)
	stop() // os.Exit skips deferred calls
	os.Exit(1)
}
```

Programnya toh sedang berakhir, jadi tidak ada yang rusak kalau kamu lupa. Tetapi aturannya
jadi tetap sederhana: setiap context yang kamu buat dibereskan, di setiap jalan.
:::

## Aturannya, di satu tempat

- Fungsi yang mungkin makan waktu menerima `ctx context.Context` sebagai parameter
  **pertama**, dan meneruskannya ke fungsi-fungsi yang dipanggilnya.
- Buat context dengan `context.WithTimeout`, `context.WithCancel`, atau
  `signal.NotifyContext`, dan langsung panggil fungsi cancel-nya dengan `defer`.
- Di mana pun goroutine mungkin menunggu (pengiriman, penerimaan, pekerjaan yang lambat),
  pakai `select` dengan `case <-ctx.Done():` sebagai jalan keluar. Sebelum memulai
  pekerjaan yang tidak bisa disela, periksa `ctx.Err()`.
- Ketika context-nya selesai, kembalikan `ctx.Err()`, dan biarkan pemanggil memutuskan apa
  yang dikatakan kepada pengguna. `errors.Is(err, context.Canceled)` membedakan Ctrl+C dari
  error lainnya.
- Goroutine yang mengirim hasil yang mungkin tidak ditunggu siapa pun mendapat channel
  dengan buffer satu, supaya dia selalu bisa selesai.

## PR

Starter PR ada di `exercises/39/homework/`. Jalankan dari folder `Go`-mu. Masing-masing
bisa langsung dijalankan, tetapi belum ada yang bisa dihentikan lebih awal.

::: homework
### Soal 1 — Unduhan dengan timeout

Buka `exercises/39/homework/02-download.go`. Unduhannya butuh 2,4 detik. Tambahkan flag
`-timeout` dengan `flag.Duration`, seperti di Bab 35a, dengan nilai bawaan satu detik. Buat
context dengan timeout itu, teruskan ke `download` sebagai parameter pertamanya, dan
berhenti ketika context-nya selesai. Kalau berhasil, cetak `Download complete.` Kalau
dihentikan, cetak `Download stopped: ` dan error-nya ke stderr, lalu keluar dengan kode 1.

### Soal 2 — Hitung mundur yang bisa dihentikan

Buka `exercises/39/homework/03-countdown.go`. Hitung mundur dari 5 sampai 1, satu angka per
detik, memakai `time.NewTicker`, lalu cetak `Liftoff!`. Kalau pengguna menekan Ctrl+C
selama hitung mundur, cetak `Countdown stopped at N.`, dengan `N` adalah angka terakhir yang
ditampilkan.

### Tantangan — Pool dengan baris progres

Buka `exercises/39/homework/04-progress.go`. Dua belas pekerjaan, empat worker, dan pekerjaan
`n` butuh `n` kali 100 milidetik. Selama para worker berjalan, `main` mencetak baris progres
setiap setengah detik, seperti `progress: 5 of 12 done`, lalu `All 12 jobs done.` di akhir.
Ctrl+C menghentikan para worker, bahkan di tengah pekerjaan, dan `main` mencetak
`Stopped by Ctrl+C after N of 12 jobs.`
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](39a-stopping-with-context-solutions.html).

Itulah akhir Bab 39. Berikutnya adalah [Mini-proyek: Pencari Duplikat](project-07-duplicate-finder.html).
