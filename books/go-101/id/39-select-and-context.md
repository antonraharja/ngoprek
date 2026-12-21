# 39. select dan timeout

Goroutine di tiga bab terakhir berjalan sampai pekerjaannya selesai. Program yang
sebenarnya juga perlu menghentikan pekerjaan lebih awal: unduhan yang terlalu lama,
pencarian yang tidak lagi diinginkan pengguna, atau alat yang seharusnya selesai dengan
sopan ketika kamu menekan Ctrl+C.

Bab ini memberimu alat-alat pertama untuk itu. **`select`** menunggu beberapa channel
sekaligus. **Timeout** menyerah ketika sesuatu terlalu lama. `default` membuat program bisa
memeriksa channel tanpa menunggu, dan **ticker** memberinya ketukan tetap. Bab 39a lalu
menambahkan **context**, yang membawa satu pesan ke setiap goroutine yang mengerjakan suatu
pekerjaan: *berhenti sekarang*.

## `select`: menunggu beberapa channel

Penerimaan `<-ch` menunggu satu channel. `select` menunggu beberapa, dan melanjutkan dengan
yang mana pun yang siap lebih dulu. Ini `exercises/39/01-select.go`:

```go
func main() {
	tea := make(chan string)
	toast := make(chan string)

	go func() {
		time.Sleep(300 * time.Millisecond)
		tea <- "tea is ready"
	}()
	go func() {
		time.Sleep(100 * time.Millisecond)
		toast <- "toast is ready"
	}()

	for range 2 {
		select {
		case msg := <-tea:
			fmt.Println("Tea channel:", msg)
		case msg := <-toast:
			fmt.Println("Toast channel:", msg)
		}
	}
}
```

Output:

    Toast channel: toast is ready
    Tea channel: tea is ready

`select` mirip `switch` dari Bab 16, tetapi setiap `case` adalah operasi channel. Dia
menunggu sampai salah satunya bisa berjalan, menjalankan satu case itu, dan selesai. Yang
lain tidak disentuh. Di sini roti panggangnya siap setelah 100 milidetik, jadi `select`
pertama mengambilnya, dan `select` kedua, di putaran berikutnya, mengambil tehnya.

Kalau langsung menerima dari `tea` lebih dulu, program akan menunggu teh selama 300
milidetik sementara roti panggangnya sudah siap. `select` mengambil semuanya dalam urutan
kejadian yang sebenarnya.

Kalau beberapa case siap pada saat yang sama, `select` memilih salah satunya secara acak.
Jangan mengandalkan urutan case-nya.

## Menyerah: `time.After`

`time.After(d)` mengembalikan channel yang mendapat satu nilai setelah durasi `d`. Taruh di
`select` di sebelah pekerjaan yang sebenarnya, dan kamu punya timeout. Ini
`exercises/39/02-timeout.go`:

```go
// slowAnswer works for the given time, then sends its answer. The channel has
// room for one value, so the send never blocks, even if nobody is waiting any
// more.
func slowAnswer(work time.Duration) <-chan int {
	answer := make(chan int, 1)
	go func() {
		time.Sleep(work)
		answer <- 42
	}()
	return answer
}

// ask waits for an answer, but not for longer than limit.
func ask(work time.Duration, limit time.Duration) {
	select {
	case n := <-slowAnswer(work):
		fmt.Println("The answer is", n)
	case <-time.After(limit):
		fmt.Println("Gave up after", limit)
	}
}

func main() {
	ask(200*time.Millisecond, time.Second)
	ask(3*time.Second, time.Second)
}
```

Output:

    The answer is 42
    Gave up after 1s

Jawaban pertama butuh 200 milidetik, jauh di dalam batas satu detik. Yang kedua akan butuh
tiga detik, jadi setelah satu detik channel `time.After` siap lebih dulu, dan `ask`
menyerah. `slowAnswer` dan `time.After` sama-sama dipanggil ketika `select` dimulai, jadi
pekerjaan dan jamnya mulai bersamaan.

Lihat komentar di `slowAnswer`. Channel-nya **di-buffer**, dengan ruang untuk satu nilai.
Ketika `ask` menyerah, tidak ada yang akan pernah menerima jawabannya. Dengan channel tanpa
buffer, goroutine itu akan menunggu di pengirimannya selamanya. Itu **kebocoran goroutine**
(*goroutine leak*): goroutine yang macet, dan memakan memori, sampai program berakhir. Di
server yang berjalan berminggu-minggu, kebocoran ini menumpuk. Dengan buffer satu,
pengirimannya masuk ke buffer dan goroutine-nya selesai, entah ada yang mendengarkan atau
tidak.

::: try-this
Buka `exercises/39/02-timeout.go` dan tambahkan pemanggilan ketiga,
`ask(time.Second, time.Second)`, dengan pekerjaan dan batas yang sama. Jalankan beberapa
kali. Baris mana yang kamu dapat? Keduanya mungkin: ketika dua case siap pada saat yang
hampir bersamaan, yang mana pun bisa menang.
:::

## Tidak menunggu: `default`

`select` dengan case `default` tidak menunggu sama sekali. Kalau tidak ada case lain yang
siap saat itu juga, dia langsung menjalankan `default`. Ini `exercises/39/03-default.go`:

```go
// tryReceive takes a message if one is waiting, and does not wait otherwise.
func tryReceive(messages chan string) {
	select {
	case msg := <-messages:
		fmt.Println("Got:", msg)
	default:
		fmt.Println("Nothing yet.")
	}
}

// trySend sends if there is room, and reports if there is not.
func trySend(messages chan string, msg string) {
	select {
	case messages <- msg:
		fmt.Println("Sent:", msg)
	default:
		fmt.Println("Full, dropped:", msg)
	}
}

func main() {
	messages := make(chan string, 1)

	tryReceive(messages)
	trySend(messages, "hello")
	trySend(messages, "again")
	tryReceive(messages)
	tryReceive(messages)
}
```

Output:

    Nothing yet.
    Sent: hello
    Full, dropped: again
    Got: hello
    Nothing yet.

Sebuah `case` bisa mengirim, tidak hanya menerima. Channel-nya punya ruang untuk satu
pesan, jadi pengiriman pertama muat, dan yang kedua mendapati channel-nya penuh lalu
dibuang. Semua di program ini terjadi di `main`, dan tidak ada yang pernah menunggu, jadi
tidak ada deadlock.

Pakai `default` ketika menunggu justru salah, misalnya ketika membuang pesan progres lebih
baik daripada menahan pekerjaan. Hampir selalu, kamu ingin `select` menunggu, jadi jangan
pakai `default`.

## Ketukan tetap: `time.NewTicker`

`time.After` berbunyi sekali. **Ticker** berbunyi berulang-ulang, dengan jarak yang tetap,
di channel-nya `C`. Ini `exercises/39/04-ticker.go`:

```go
func main() {
	ticker := time.NewTicker(500 * time.Millisecond)
	defer ticker.Stop()

	stop := time.After(2200 * time.Millisecond)
	start := time.Now()

	for {
		select {
		case <-ticker.C:
			fmt.Println("tick at", time.Since(start).Round(100*time.Millisecond))
		case <-stop:
			fmt.Println("Done.")
			return
		}
	}
}
```

Output:

    tick at 500ms
    tick at 1s
    tick at 1.5s
    tick at 2s
    Done.

`for` dengan `select` di dalamnya adalah bentuk yang paling sering akan kamu lihat:
loop yang menangani apa pun yang terjadi berikutnya, lagi dan lagi, sampai satu case
mengakhirinya dengan `return`. Di sini ticker-nya berdetak setiap setengah detik, dan
setelah 2,2 detik channel `stop` mengakhiri loop-nya.

`defer ticker.Stop()` mematikan ticker ketika fungsinya selesai. Hentikan setiap ticker
yang kamu buat, supaya dia tidak terus berdetak tanpa ada yang mendengar.

Penerimaan `<-ticker.C` membuang nilainya. Ticker mengirim waktu saat itu, tetapi di sini
yang penting hanya ketukannya, seperti pada `time.After`.

## PR

Starter PR ada di `exercises/39/homework/`. Jalankan dari folder `Go`-mu. Masing-masing
bisa langsung dijalankan, dan mencetak placeholder sampai kamu menyelesaikannya.

::: homework
### Soal 1 — Mirror tercepat

Buka `exercises/39/homework/01-fastest-mirror.go`. File yang sama bisa diunduh dari tiga
mirror, dan `askMirror` sudah selesai. Tulis `fastest`, yang bertanya ke ketiganya sekaligus
dan mengembalikan nama mirror pertama yang menjawab, atau `"none"` kalau tidak ada jawaban
sebelum timeout-nya habis. Dengan satu detik, program mencetak `mirror B`. Dengan 100 milidetik,
`none`.

### Soal 2 — Bekerja sampai bel berbunyi

Buka `exercises/39/homework/05-until-the-bell.go`. `work` mengerjakan satu langkah pekerjaan,
yang butuh 200 milidetik, dan sebuah bel berbunyi sesudah 500 milidetik. Terus kerjakan
langkah sampai bel berbunyi, lalu cetak `Bell! Stopped after N steps.` Sebelum setiap langkah,
periksa bel dengan `select` yang punya case `default`, supaya pemeriksaannya tidak pernah
menunggu.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](39-select-and-context-solutions.html).

Bab ini berlanjut di [39a. Menghentikan pekerjaan dengan context](39a-stopping-with-context.html).
