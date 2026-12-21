# 37. Channel

Bab 36 memulai goroutine dan menunggunya. Untuk mendapatkan jawaban kembali, setiap
goroutine menulis ke slot miliknya sendiri di sebuah slice, dan `main` membaca slot-slot
itu setelah semuanya selesai. Cara itu berhasil kalau kamu tahu sebelumnya berapa banyak
jawaban yang akan ada, dan kamu bisa menunggu semuanya.

Sering kali kamu menginginkan lebih: memakai setiap jawaban begitu siap, atau membuat satu
goroutine meneruskan pekerjaan ke goroutine berikutnya selagi keduanya tetap berjalan.
**Channel** dibuat untuk ini. Channel adalah pipa di antara goroutine: satu goroutine
memasukkan nilai di satu ujung, dan goroutine lain mengambilnya di ujung yang lain.

## Membuat, mengirim, menerima

Channel dibuat dengan `make`, seperti map, dan dia membawa nilai dari satu tipe:

```go
answers := make(chan int)
```

`chan int` adalah tipenya: channel berisi `int`. Dua operasi memakai panah `<-`, yang
menunjuk ke arah nilai bergerak:

- **Kirim** (send): `answers <- 49` memasukkan nilai `49` ke channel.
- **Terima** (receive): `answer := <-answers` mengambil sebuah nilai dari channel.

Ini goroutine yang menghitung sebuah nilai dan mengirimkannya ke `main`,
`exercises/37/01-first-channel.go`:

```go
// Chapter 37 example: a goroutine sends a value, and main receives it.
// Run with: go run exercises/37/01-first-channel.go

package main

import (
	"fmt"
	"time"
)

// slowSquare pretends that squaring a number takes a while.
func slowSquare(n int) int {
	time.Sleep(300 * time.Millisecond)
	return n * n
}

func main() {
	answers := make(chan int)

	go func() {
		answers <- slowSquare(7)
	}()

	fmt.Println("Waiting for the answer...")
	answer := <-answers
	fmt.Println("The answer is", answer)
}
```

Output:

    Waiting for the answer...
    The answer is 49

`go func() { ... }()` memulai function literal (Bab 36) di goroutine baru. `()` di akhir
memanggilnya, seperti pada fungsi lain. Tanpa itu, Go berhenti dengan
`expression in go must be function call`.

Perhatikan bahwa tidak ada `sync.WaitGroup`. Penerimaan `<-answers` **menunggu** sampai
sebuah nilai tiba, jadi `main` tidak bisa melewati baris itu sebelum goroutine-nya
mengirimkan jawabannya. Channel membawa jawabannya, dan sekaligus melakukan penantiannya.

## Pengiriman menunggu penerima

Channel yang dibuat dengan `make(chan int)` adalah channel **tanpa buffer** (unbuffered):
dia tidak punya ruang untuk menyimpan apa pun. Sebuah nilai diserahkan langsung, dari satu
goroutine ke goroutine lain, jadi keduanya harus hadir pada saat yang sama. Penerimaan
menunggu pengirim, dan pengiriman menunggu penerima. Ini `exercises/37/02-send-waits.go`:

```go
func main() {
	start := time.Now()
	messages := make(chan string)

	var wg sync.WaitGroup
	wg.Go(func() {
		fmt.Println("Sender: sending")
		messages <- "hello"
		fmt.Println("Sender: sent, after", time.Since(start).Round(100*time.Millisecond))
	})

	time.Sleep(time.Second)
	fmt.Println("Main: receiving")
	msg := <-messages
	fmt.Println("Main: got", msg)

	wg.Wait()
}
```

Salah satu kemungkinan hasil jalannya.

Output:

    Sender: sending
    Main: receiving
    Main: got hello
    Sender: sent, after 1s

Pengirimnya langsung siap, tetapi pengirimannya memakan waktu satu detik penuh, karena
`main` sedang tidur dan tidak ada yang menerima. Baru ketika `main` mencapai `<-messages`
nilai itu bisa lewat. Setelah itu, kedua goroutine melanjutkan, jadi dua baris terakhir
bisa datang dalam urutan mana pun.

## Deadlock

Bagaimana kalau sebuah pengiriman menunggu penerima yang tidak pernah datang? Di sini
`main` mengirim pada channel tanpa buffer, dan satu-satunya penerimaan ada di baris
berikutnya, di goroutine yang sama. Ini `exercises/37/03-deadlock.go`, dan program ini
sengaja crash:

```go
// Chapter 37 example: a deadlock, on purpose. This program crashes.
// Run with: go run exercises/37/03-deadlock.go

package main

import "fmt"

func main() {
	messages := make(chan string)

	messages <- "hello" // nobody is receiving, so this waits forever
	fmt.Println(<-messages)
}
```

Menjalankannya berhenti dengan error.

Output:

    fatal error: all goroutines are asleep - deadlock!

    goroutine 1 [chan send]:
    main.main()
        C:/Workspace/Go/exercises/37/03-deadlock.go:11 +0x36
    exit status 2

`main` menunggu di pengiriman sampai ada yang menerima. Penerimaannya juga ada di `main`,
jadi tidak akan pernah tercapai. Setiap goroutine di program sedang menunggu goroutine
lain, dan tidak ada yang bisa melanjutkan. Itulah **deadlock**. Go menyadari ketika
*semua* goroutine macet, dan menghentikan program, alih-alih membiarkannya menggantung
selamanya.

Baca pesannya seperti di Bab 10. `goroutine 1` adalah `main`. `[chan send]` mengatakan dia
macet saat mengirim ke channel, dan baris-baris berikutnya memberikan file dan nomor
barisnya: baris 11, pengirimannya. (`+0x36` di akhir adalah detail untuk Go sendiri, dan
mungkin berbeda di komputermu. Di Ubuntu, path-nya diawali `/home/` dan nama penggunamu, sebagai ganti `C:/`.)

::: warn
Go hanya melaporkan deadlock ketika **setiap** goroutine macet. Kalau ada goroutine lain
yang masih berjalan, goroutine yang macet hanya menunggu, tanpa pesan. Di server web, yang
selalu punya goroutine yang menunggu pengunjung, request yang macet tidak pernah selesai
begitu saja.
:::

## Channel dengan buffer

Channel bisa punya ruang untuk menyimpan beberapa nilai. Beri `make` angka kedua, ukuran
**buffer**-nya:

```go
messages := make(chan string, 3)
```

Sekarang pengiriman hanya menunggu ketika buffer penuh, dan penerimaan hanya menunggu
ketika buffer kosong. Ini `exercises/37/04-buffered.go`:

```go
func main() {
	messages := make(chan string, 3)

	messages <- "one"
	messages <- "two"
	messages <- "three"
	fmt.Println("Waiting in the channel:", len(messages))

	fmt.Println(<-messages)
	fmt.Println(<-messages)
	fmt.Println(<-messages)
}
```

Output:

    Waiting in the channel: 3
    one
    two
    three

Ketiga pengiriman langsung masuk ke buffer, jadi `main` bisa mengirim lalu menerima
sendirian, hal yang tadi menyebabkan deadlock. Nilai-nilai keluar dalam urutan masuknya.
`len` memberikan berapa banyak nilai yang sedang menunggu.

::: try-this
Buka `exercises/37/04-buffered.go`. Tambahkan pengiriman keempat, `messages <- "four"`,
sebelum penerimaan-penerimaannya, lalu jalankan. Buffer-nya penuh, tidak ada yang
menerima, dan kamu mendapat error deadlock, kali ini untuk baris 14. Lalu buat buffer-nya
cukup besar.
:::

Buffer tidak membuat program menjadi benar. Buffer hanya membuat pengirim bisa berjalan
mendahului penerima sejauh beberapa nilai. Mulailah dengan channel tanpa buffer, dan
tambahkan buffer kalau kamu punya alasan, seperti tahu persis berapa banyak nilai yang
akan dikirim.

## Menutup channel, dan `for range`

Penerima sering tidak tahu berapa banyak nilai yang akan datang. Pengirim memberi tahunya
dengan `close`, yang berarti: *tidak akan ada nilai lagi yang dikirim di channel ini*.
Loop `for range` pada sebuah channel menerima nilai sampai channel itu ditutup dan
kosong, lalu berakhir. Ini `exercises/37/05-close-and-range.go`:

```go
// countdown sends from..1, then closes the channel to say it is finished.
func countdown(from int, out chan int) {
	for i := from; i >= 1; i-- {
		out <- i
		time.Sleep(200 * time.Millisecond)
	}
	close(out)
}

func main() {
	numbers := make(chan int)
	go countdown(5, numbers)

	for n := range numbers {
		fmt.Println(n)
	}
	fmt.Println("Liftoff!")

	// After close, a receive gives the zero value at once, and ok is false.
	n, ok := <-numbers
	fmt.Println(n, ok)
}
```

Output:

    5
    4
    3
    2
    1
    Liftoff!
    0 false

Angka-angka itu muncul satu per satu, berjarak seperlima detik. Masing-masing dicetak
begitu tiba, bukan di akhir.

Penerimaan dari channel yang sudah ditutup tidak menunggu. Dia langsung memberikan nilai
nol. Untuk membedakan `0` sungguhan dari "sudah ditutup", pakai bentuk dua nilai, dengan
bentuk `v, ok` yang sama seperti pencarian di map: `ok` bernilai `false` ketika channel
sudah ditutup dan kosong.

Tiga aturan tentang `close`:

- **Pengirim yang menutup**, bukan penerima. Hanya pengirim yang tahu kapan tidak ada lagi
  yang perlu dikirim.
- Mengirim ke channel yang sudah ditutup membuat program crash dengan
  `panic: send on closed channel`.
- Kamu tidak harus menutup setiap channel. Tutup sebuah channel ketika penerima perlu tahu
  bahwa nilai-nilainya sudah habis, seperti yang dibutuhkan loop `for range`. Kalau
  pengirim lupa menutupnya, loop menunggu nilai berikutnya selamanya, dan program
  berhenti dengan error deadlock, kali ini dengan `[chan receive]`.

## Mengumpulkan hasil dari beberapa goroutine

Beberapa goroutine bisa mengirim ke channel yang sama. Di sini empat unduhan masing-masing
mengirim sebuah `result`, dan `main` menerima tepat empat kali. Ini
`exercises/37/06-collect.go`:

```go
// result is what one download sends back.
type result struct {
	name  string
	bytes int
}

// download pretends to fetch a file. Longer names take longer.
func download(name string) result {
	time.Sleep(time.Duration(len(name)) * 100 * time.Millisecond)
	return result{name: name, bytes: len(name) * 1000}
}

func main() {
	start := time.Now()
	files := []string{"notes.txt", "a.txt", "photo.png", "song.mp3"}

	results := make(chan result)
	for _, name := range files {
		go func() {
			results <- download(name)
		}()
	}

	total := 0
	for range len(files) {
		r := <-results
		fmt.Printf("%-10s %5d bytes\n", r.name, r.bytes)
		total += r.bytes
	}
	fmt.Println("Total:", total, "bytes in", time.Since(start).Round(100*time.Millisecond))
}
```

Salah satu kemungkinan hasil jalannya.

Output:

    a.txt       5000 bytes
    song.mp3    8000 bytes
    photo.png   9000 bytes
    notes.txt   9000 bytes
    Total: 31000 bytes in 900ms

Hasilnya datang dalam urutan unduhan **selesai**, bukan urutan dimulainya: yang paling
singkat lebih dulu. `photo.png` dan `notes.txt` memakan waktu yang sama, jadi keduanya bisa
bertukar tempat dari satu kali jalan ke kali berikutnya.

Dua hal membuat ini aman:

- Hanya `main` yang mengubah `total`. Goroutine-goroutine itu tidak pernah menyentuhnya.
  Mereka mengirim sebuah nilai, dan `main` yang menjumlahkan. Bandingkan dengan peringatan
  Bab 36 tentang total bersama.
- `main` menerima tepat `len(files)` kali, sekali per goroutine, jadi setiap goroutine bisa
  menyelesaikan pengirimannya. Kalau `main` menerima lebih sedikit, goroutine yang tersisa
  akan menunggu selamanya di pengirimannya.

::: note
Struct `result` adalah cara yang lazim untuk mengirim kembali lebih dari satu nilai. Kalau
pekerjaannya bisa gagal, tambahkan field `err error`, seperti di tantangan Bab 36, dan
biarkan penerima memutuskan apa yang dilakukan terhadap setiap error.
:::

## Tunggu, lalu tutup

Kadang kamu tidak tahu berapa banyak nilai yang akan dikirim. Di
`exercises/37/07-wait-then-close.go`, dua puluh goroutine masing-masing memeriksa satu
angka, dan hanya bilangan prima yang dikirim. Untuk memakai `for range`, seseorang harus
menutup channel begitu **setiap** pengirim selesai. `sync.WaitGroup` tahu kapan itu:

```go
func main() {
	primes := make(chan int)

	var wg sync.WaitGroup
	for n := 1; n <= 20; n++ {
		wg.Go(func() {
			if isPrime(n) {
				primes <- n
			}
		})
	}

	go func() {
		wg.Wait()
		close(primes)
	}()

	count := 0
	for p := range primes {
		fmt.Print(p, " ")
		count++
	}
	fmt.Println()
	fmt.Println(count, "primes up to 20")
}
```

Salah satu kemungkinan hasil jalannya.

Output:

    2 11 3 5 7 13 17 19
    8 primes up to 20

Bilangan prima itu datang dalam urutan apa pun, dan jumlahnya selalu 8. Perhatikan
goroutine kecil di tengah. Dia menunggu semua pengirim, lalu menutup channel, dan itu
mengakhiri loop `for range` di `main`.

Mengapa goroutine terpisah? Kalau `main` sendiri memanggil `wg.Wait()`, sebelum
loop, dia akan menunggu pengirim-pengirim yang macet, karena belum ada yang
menerima. Itu deadlock. Penantiannya harus terjadi pada waktu yang sama dengan
penerimaannya. Ingat pola ini: **para pengirim dengan WaitGroup, satu goroutine yang
menunggu lalu menutup, dan penerima melakukan range pada channel.** Bab 38 memakainya
untuk worker pool.

## Arah channel

Fungsi yang hanya mengirim ke sebuah channel bisa menyatakannya di tipe parameternya:

| Tipe | Arti |
|------|------|
| `chan int` | kirim dan terima |
| `chan<- int` | hanya kirim: panahnya menunjuk ke dalam `chan` |
| `<-chan int` | hanya terima: panahnya menunjuk keluar dari `chan` |

Kamu memberikan `chan int` biasa, dan di dalam fungsi channel itu hanya bisa dipakai satu
arah. Kalau fungsinya mencoba arah yang lain, Go berhenti sebelum program berjalan.

Output:

    invalid operation: cannot send to receive-only channel <-chan int in (variable of type <-chan int)

Ini menangkap kesalahan, dan memberi tahu pembaca fungsi itu dalam sekali lihat ke arah
mana nilai-nilai mengalir. Pakai arah di parameter fungsi setiap kali sebuah fungsi hanya
mengirim atau hanya menerima.

## Pipeline kecil

**Pipeline** adalah rangkaian goroutine yang dihubungkan dengan channel. Setiap
**tahap** (stage) menerima nilai dari tahap sebelumnya, mengerjakan satu tugas kecil, dan
mengirim hasilnya ke tahap berikutnya. Ini `exercises/37/08-pipeline.go`:

```go
// Chapter 37 example: a pipeline of three stages joined by channels.
// Run with: go run exercises/37/08-pipeline.go

package main

import "fmt"

// generate sends each number, then closes out.
func generate(numbers []int, out chan<- int) {
	for _, n := range numbers {
		out <- n
	}
	close(out)
}

// square receives numbers from in, and sends their squares to out.
func square(in <-chan int, out chan<- int) {
	for n := range in {
		out <- n * n
	}
	close(out)
}

func main() {
	numbers := make(chan int)
	squares := make(chan int)

	go generate([]int{1, 2, 3, 4, 5}, numbers)
	go square(numbers, squares)

	sum := 0
	for s := range squares {
		fmt.Println(s)
		sum += s
	}
	fmt.Println("Sum:", sum)

	// Try this: add a stage, addOne, between square and main, that adds 1
	// to every number. It needs a third channel.
}
```

Output:

    1
    4
    9
    16
    25
    Sum: 55

Ketiga tahap berjalan pada waktu yang sama: selagi `main` mencetak `4`, `square` sudah bisa
mengerjakan `3`. Tetapi urutannya tetap, karena setiap tahap menangani satu nilai dalam
satu waktu, dalam urutan dia menerimanya.

Ikuti penutupan di sepanjang rangkaian. `generate` menutup `numbers` ketika sudah mengirim
semuanya. Itu mengakhiri `for range` di `square`, yang lalu menutup `squares`. Itu
mengakhiri loop di `main`. Setiap tahap hanya menutup channel tempat dia mengirim.

::: try-this
Buka `exercises/37/08-pipeline.go`. Tambahkan tahap `addOne(in <-chan int, out chan<- int)`
di antara `square` dan `main`, yang menambahkan 1 ke setiap angka. Tahap ini butuh channel
ketiga. Jumlahnya seharusnya menjadi 60.
:::

## Apa berikutnya

Di setiap program di bab ini, setiap variabel hanya diubah oleh satu goroutine. Goroutine
lain mengirimkan nilai kepadanya lewat channel, dan pemiliknya yang melakukan perubahan.
Itu sering kali cara yang paling sederhana. Tetapi kadang beberapa goroutine memang harus
mengubah data yang sama, seperti map berisi pengunjung di server web. Bab 38, **Berbagi
data dengan aman**, menunjukkan apa yang salah dalam keadaan itu, dan bagaimana
`sync.Mutex` mencegahnya. Bab itu juga memakai channel dan WaitGroup bersama-sama untuk
membuat worker pool.

## PR

Starter PR ada di `exercises/37/homework/`. Jalankan semuanya dari folder `Go`-mu.
Masing-masing bisa langsung dijalankan, kecuali Soal 3, yang sengaja crash sampai kamu
memperbaikinya.

::: homework
### Soal 1 — Serahkan sebuah jumlah

Buka `exercises/37/homework/01-hand-back-a-sum.go`. Mulai goroutine yang menghitung
`sumUpTo(100)` dan mengirim jawabannya ke sebuah channel. Di `main`, cetak
`Working on it...`, lalu terima jawabannya dan cetak `The sum of 1 to 100 is 5050`.

### Soal 2 — Daftar belanja

Buka `exercises/37/homework/02-shopping-list.go`. Tulis `sendItems`, yang mengirim setiap
barang ke sebuah channel dan menutupnya di akhir. Di `main`, jalankan fungsi itu di sebuah
goroutine dan pakai `for range` untuk mencetak setiap barang dengan nomornya (`1. rice`),
lalu `That is all`.

### Soal 3 — Perbaiki deadlock-nya

Buka `exercises/37/homework/03-fix-the-deadlock.go` dan jalankan. Program berhenti dengan
error deadlock. Cari tahu penyebabnya, lalu perbaiki dengan dua cara: pertama dengan hanya
mengubah baris yang membuat channel, lalu dengan mempertahankan baris itu dan mengirim
nilai-nilainya dari sebuah goroutine.

### Tantangan — Panjang kata

Buka `exercises/37/homework/04-word-lengths.go`. Buat sebuah pipeline: `words` mengirim
setiap kata dari teks, `lengths` mengubah setiap kata menjadi `wordLength`, dan `main`
mencetak masing-masing (`send 4`) lalu kata yang terpanjang. Pakai `chan<-` dan `<-chan` di
parameter `words` dan `lengths`.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](37-channels-solutions.html).
