# 39. select, timeout, dan context — Solusi PR

File solusi `.go` ada di `exercises/39/homework/solutions/`. Jalankan masing-masing dari
folder `go-work`. Kalau program mencetak dari beberapa goroutine, atau bergantung pada kapan
kamu menekan Ctrl+C, output yang ditampilkan adalah salah satu kemungkinan hasil.

## Soal 1 — Mirror tercepat

**Soal.** Bertanya ke tiga mirror sekaligus, dan ambil jawaban pertama, atau menyerah
setelah timeout.

**Cara berpikir.** "Yang mana pun yang siap lebih dulu" adalah tugas `select`. Ada empat hal
yang ditunggu: tiga channel jawaban dan satu jam. Itu satu `select` dengan empat case, dan
setiap case melakukan `return`. Tidak ada lagi yang dibutuhkan: tidak ada loop, tidak
ada WaitGroup. Dua mirror yang kalah tidak pernah diterima jawabannya, tetapi `askMirror`
memberi setiap channel buffer satu, jadi goroutine-nya tetap bisa mengirim dan selesai.

**Solusi yang dikerjakan.**

```go
// fastest asks the three mirrors, and waits at most limit.
func fastest(limit time.Duration) string {
	a := askMirror("mirror A", 400*time.Millisecond)
	b := askMirror("mirror B", 150*time.Millisecond)
	c := askMirror("mirror C", 900*time.Millisecond)

	select {
	case name := <-a:
		return name
	case name := <-b:
		return name
	case name := <-c:
		return name
	case <-time.After(limit):
		return "none"
	}
}
```

Output:

    With 1s: mirror B
    With 100ms: none

Mirror B menjawab setelah 150 milidetik. Dengan batas satu detik, dia menang. Dengan batas
100 milidetik, jamnya siap lebih dulu.

**Kesalahan umum.**

- Menerima dari ketiga channel satu per satu: `<-a`, lalu `<-b`, lalu `<-c`. Itu menunggu
  mirror A lebih dulu, apa pun yang dilakukan yang lain, dan mirror yang paling lambat yang
  menentukan berapa lama waktunya.
- Memanggil `time.After(limit)` sebelum mirror-mirror ditanya, lalu mengerjakan pekerjaan
  lambat lainnya. Jamnya mulai ketika `time.After` dipanggil. Di sini dia dipanggil saat
  `select` dimulai, dan itu sudah benar.

## Soal 2 — Unduhan dengan timeout

**Soal.** Beri unduhan sebuah context dengan timeout, yang dipilih lewat flag, dan
berhenti ketika context itu selesai.

**Cara berpikir.** Tiga perubahan, masing-masing dari bab tadi. Flag-nya adalah
`flag.Duration`, seperti di Bab 35. Context-nya berasal dari `context.WithTimeout`, dengan
`defer cancel()` tepat sesudahnya. Dan `download` menerima `ctx` sebagai parameter
pertamanya, dan `time.Sleep`-nya menjadi `select` antara `ctx.Done()` dan `time.After`,
persis seperti `countSlowly` di `exercises/39/05-with-timeout.go`. Error-nya ditulis ke
stderr dengan kode keluar 1, seperti di Bab 32. `os.Exit` melewatkan `cancel` yang
di-`defer`, jadi panggil fungsi itu lebih dulu.

**Solusi yang dikerjakan.**

```go
// download fetches the chunks one after another, and stops early if ctx is
// done.
func download(ctx context.Context) error {
	for i := 1; i <= chunks; i++ {
		select {
		case <-ctx.Done():
			return ctx.Err()
		case <-time.After(300 * time.Millisecond):
			fmt.Printf("chunk %d of %d\n", i, chunks)
		}
	}
	return nil
}

func main() {
	timeout := flag.Duration("timeout", time.Second, "how long to wait for the download")
	flag.Parse()

	ctx, cancel := context.WithTimeout(context.Background(), *timeout)
	defer cancel()

	err := download(ctx)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Download stopped:", err)
		cancel() // os.Exit skips deferred calls
		os.Exit(1)
	}
	fmt.Println("Download complete.")
}
```

Dengan nilai bawaan satu detik:

    chunk 1 of 8
    chunk 2 of 8
    chunk 3 of 8
    Download stopped: context deadline exceeded
    exit status 1

Dengan `-timeout 3s`, kedelapan potongan tiba dalam 2,4 detik, dan baris terakhirnya
`Download complete.`

**Kesalahan umum.**

- Membuat context di dalam `download`. Pemanggil lalu tidak bisa memilih batasnya, dan
  tidak bisa menghentikan unduhan karena alasan lain, seperti Ctrl+C. Context dibuat di
  atas, di `main`, lalu diteruskan ke bawah.
- Tetap memakai `time.Sleep` dan memeriksa `ctx.Err()` sesudahnya. Itu berfungsi, tetapi
  unduhan baru menyadari deadline-nya di akhir satu potongan. Dengan potongan yang panjang,
  program akan terus berjalan jauh melewati batasnya. `select` langsung berhenti.
- Menulis `-timeout 3` tanpa satuan. `flag.Duration` butuh satuan, seperti `3s`, dan
  berhenti dengan `invalid value "3" for flag -timeout`.

## Soal 3 — Hitung mundur yang bisa dihentikan

**Soal.** Hitung mundur yang digerakkan oleh ticker, dan bisa dihentikan dengan Ctrl+C.

**Cara berpikir.** Pertahankan loop `for` dari starter-nya, yang menghitung dari 5
sampai 1. Hanya cara menunggunya yang berubah: sebagai ganti `time.Sleep(time.Second)`,
`select` menunggu detak berikutnya atau context-nya selesai. Angkanya sudah dicetak ketika
penantian dimulai, jadi saat Ctrl+C, `n` adalah angka terakhir yang ditampilkan.
Context-nya berasal dari `signal.NotifyContext`, seperti di `exercises/39/08-ctrl-c.go`.

**Solusi yang dikerjakan.**

```go
func main() {
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	defer stop()

	ticker := time.NewTicker(time.Second)
	defer ticker.Stop()

	for n := 5; n >= 1; n-- {
		fmt.Println(n)

		select {
		case <-ctx.Done():
			fmt.Printf("Countdown stopped at %d.\n", n)
			return
		case <-ticker.C:
		}
	}
	fmt.Println("Liftoff!")
}
```

Kalau dibiarkan, program mencetak `5` sampai `1` dengan jarak satu detik, lalu `Liftoff!`.
Dengan Ctrl+C ditekan setelah `3`:

    5
    4
    3
    Countdown stopped at 3.

`case <-ticker.C:` punya badan yang kosong. Menerima detaknya itulah intinya: artinya satu
detik sudah berlalu, dan loop lanjut ke angka berikutnya.

**Kesalahan umum.**

- Tetap memakai `time.Sleep(time.Second)` dan menambahkan `select` dengan `default`.
  `select` itu tidak pernah menunggu, jadi Ctrl+C hanya disadari di antara tidur, dan
  program baru bereaksi setelah sampai satu detik.
- Mencetak `n` setelah `select`. Ctrl+C setelah `3` lalu akan melaporkan angka yang salah,
  atau angka pertama baru muncul setelah satu detik.

## Tantangan — Pool dengan baris progres

**Soal.** Worker pool yang bisa dihentikan dengan Ctrl+C, dengan `main` mencetak progres
dua kali per detik.

**Cara berpikir.** Sebagian besar ini adalah `exercises/39/07-pool-with-context.go`, dengan
`signal.NotifyContext` sebagai ganti `WithTimeout`. `doJob` menunggu `n` kali 100 milidetik
atau sampai context-nya selesai. Worker selesai ketika `doJob` gagal. Pengirim punya
`select` supaya dia berhenti ketika context-nya selesai, dan selalu menutup `jobs`. Sebuah
goroutine penutup menutup `results` setelah para worker selesai.

Bagian yang baru ada di `main`. Ada dua hal yang ditunggunya, hasil dan detak, jadi dia
berputar dengan `select` atas keduanya. Dia menghitung hasilnya, dan loop-nya berakhir
ketika kedua belas hasil sudah masuk. Bagaimana `main` tahu tentang Ctrl+C? Dia tidak perlu
mengawasi `ctx.Done()` sendiri. Setelah Ctrl+C, setiap worker selesai, jadi penutup
menutup `results`, dan penerimaan dari channel yang tertutup memberi `ok == false`. Kalau
itu terjadi sebelum kedua belas pekerjaan selesai, pool-nya dihentikan.

**Solusi yang dikerjakan.**

```go
// doJob pretends to work for n times 100 milliseconds, and gives up if ctx is
// done first.
func doJob(ctx context.Context, n int) error {
	select {
	case <-ctx.Done():
		return ctx.Err()
	case <-time.After(time.Duration(n) * 100 * time.Millisecond):
		return nil
	}
}

func worker(ctx context.Context, jobs <-chan int, results chan<- int) {
	for n := range jobs {
		err := doJob(ctx, n)
		if err != nil {
			return
		}
		results <- n
	}
}

func sendJobs(ctx context.Context, jobs chan<- int) {
	defer close(jobs)
	for n := 1; n <= jobCount; n++ {
		select {
		case <-ctx.Done():
			return
		case jobs <- n:
		}
	}
}
```

dan `main`, setelah memulai empat worker, pengirim, dan penutup:

```go
ticker := time.NewTicker(500 * time.Millisecond)
defer ticker.Stop()

done := 0
for done < jobCount {
	select {
	case _, ok := <-results:
		if !ok {
			// Every worker has stopped before all the jobs were done.
			fmt.Printf("Stopped by Ctrl+C after %d of %d jobs.\n", done, jobCount)
			return
		}
		done = done + 1
	case <-ticker.C:
		fmt.Printf("progress: %d of %d done\n", done, jobCount)
	}
}

fmt.Printf("All %d jobs done.\n", jobCount)
fmt.Println("Took about", time.Since(start).Round(100*time.Millisecond))
```

Kalau dibiarkan, satu kali jalan mencetak:

    progress: 4 of 12 done
    progress: 6 of 12 done
    progress: 8 of 12 done
    progress: 10 of 12 done
    All 12 jobs done.
    Took about 2.4s

Keempat worker memulai pekerjaan 1 sampai 4. Setiap worker yang selesai mengambil pekerjaan
berikutnya, dan yang terakhir, pekerjaan 12, berakhir di 2,4 detik. Beberapa pekerjaan
berakhir tepat bersamaan dengan sebuah detak, seperti pekerjaan 7 di satu detik, jadi baris
progres di komputermu bisa lebih tinggi satu. Dengan Ctrl+C ditekan setelah sekitar 1,3
detik:

    progress: 4 of 12 done
    progress: 6 of 12 done
    Stopped by Ctrl+C after 8 of 12 jobs.

`case _, ok := <-results:` adalah penerimaan dua nilai dari Bab 37, di dalam `select`.
Nilainya, nomor pekerjaan, tidak dibutuhkan, jadi dibuang ke `_`.

**Kesalahan umum.**

- Menulis `case r := <-results:` tanpa `ok`. Setelah Ctrl+C, `results` tertutup, dan
  channel yang tertutup selalu siap, jadi `select` mengambil case itu lagi dan lagi,
  menghitung nol-nol, sampai `done` mencapai 12. Program lalu mengaku `All 12 jobs done.`
- Menambahkan `case <-ctx.Done():` di `main` dan langsung `return`. Itu berfungsi, tetapi
  hitungannya mungkin belum mutakhir, karena sebuah worker bisa saja masih menyerahkan
  pekerjaan yang sudah selesai. Menunggu `results` ditutup berarti setiap worker benar-benar
  sudah berhenti.
- Tidak memakai `select` di `sendJobs`. Setelah Ctrl+C, para worker berhenti mengambil
  pekerjaan, pengirimnya menunggu di pengirimannya selamanya, dan `jobs` tidak pernah
  ditutup. Di sini programnya tetap berakhir, tetapi di program yang lebih panjang goroutine
  itu akan bocor.

## Selesai?

Sekarang kamu bisa menunggu beberapa channel sekaligus, menyerah pada pekerjaan yang lambat,
dan menghentikan sekelompok goroutine dengan satu context, entah dari timer atau dari Ctrl+C.
Itu bagian terakhir dari Bagian 8. [Pencari Duplikat](project-07-duplicate-finder.html)
menyatukan semuanya: dia menelusuri folder, membandingkan file dengan pool berisi para
worker, dan berhenti dengan rapi ketika kamu menekan Ctrl+C.
