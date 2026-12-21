# 37. Channel — Solusi PR

File solusi `.go` ada di `exercises/37/homework/solutions/`. Jalankan masing-masing dari
folder `Go`-mu.

## Soal 1 — Serahkan sebuah jumlah

**Soal.** Sebuah goroutine menghitung sebuah jumlah dan mengirimkannya ke `main`.

**Cara berpikir.** Ini contoh pertama di bab tadi dengan fungsi yang berbeda. Buat channel
lebih dulu, supaya kedua pihak bisa memakainya. Goroutine-nya adalah function literal yang
mengirim hasil `sumUpTo(100)`. `main` mencetak barisnya lalu menerima. Penerimaan menunggu
jawabannya, jadi `WaitGroup` tidak diperlukan.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"time"
)

// sumUpTo adds 1 + 2 + ... + n, slowly.
func sumUpTo(n int) int {
	time.Sleep(300 * time.Millisecond)
	sum := 0
	for i := 1; i <= n; i++ {
		sum += i
	}
	return sum
}

func main() {
	answers := make(chan int)

	go func() {
		answers <- sumUpTo(100)
	}()

	fmt.Println("Working on it...")
	answer := <-answers
	fmt.Println("The sum of 1 to 100 is", answer)
}
```

Output:

    Working on it...
    The sum of 1 to 100 is 5050

`Working on it...` langsung muncul, dan jawabannya sekitar sepertiga detik kemudian.

**Kesalahan umum.**

- Lupa `()` setelah function literal. Go berhenti dengan
  `expression in go must be function call`.
- Menulis `go sumUpTo(100)`. Itu menjalankan fungsinya di sebuah goroutine, tetapi nilai
  kembaliannya dibuang. Goroutine tidak bisa menyerahkan nilai dengan `return`. Dia harus
  mengirimkannya.

## Soal 2 — Daftar belanja

**Soal.** Sebuah fungsi mengirim setiap barang dan menutup channel. `main` mencetaknya
dengan nomor.

**Cara berpikir.** `sendItems` hanya mengirim, jadi parameternya `chan<- string`. Fungsi
ini melakukan loop pada barang-barangnya, mengirim masing-masing, dan memanggil
`close(out)` setelah loop, ketika tidak ada lagi yang akan datang. `main` tidak bisa
tahu berapa banyak barangnya dengan melihat channel, jadi dia memakai `for range`, yang
berhenti saat channel ditutup. Nomornya adalah penghitung yang disimpan `main`, seperti di
Bab 20.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

// sendItems sends each item on out, then closes out.
func sendItems(items []string, out chan<- string) {
	for _, item := range items {
		out <- item
	}
	close(out)
}

func main() {
	items := []string{"rice", "eggs", "tea", "bananas"}

	list := make(chan string)
	go sendItems(items, list)

	number := 1
	for item := range list {
		fmt.Printf("%d. %s\n", number, item)
		number++
	}
	fmt.Println("That is all")
}
```

Output:

    1. rice
    2. eggs
    3. tea
    4. bananas
    That is all

Hanya ada satu pengirim, jadi barang-barangnya tiba dalam urutan pengirimannya.

**Kesalahan umum.**

- Lupa `close(out)`. Keempat barang tercetak, lalu loop menunggu barang kelima yang
  tidak pernah datang, dan program berhenti dengan
  `fatal error: all goroutines are asleep - deadlock!` dan `[chan receive]`.
- Menaruh `close(out)` di dalam loop. Barang pertama terkirim, channel ditutup, dan
  pengiriman kedua crash dengan `panic: send on closed channel`.
- Memanggil `sendItems(items, list)` tanpa `go`. Maka `main` sendiri yang mengirim barang
  pertama, dan belum ada yang menerima: deadlock dengan `[chan send]`.

## Soal 3 — Perbaiki deadlock-nya

**Soal.** Program mengirim tiga nilai pada channel tanpa buffer, lalu menerimanya,
semuanya di `main`.

**Cara berpikir.** Telusuri seperti di Bab 4. `main` mencapai `scores <- 70`. Channel-nya
tanpa buffer, jadi pengirimannya menunggu penerima. Penerimanya adalah loop di
bawahnya, juga di `main`, dan `main` macet di pengiriman, jadi loop itu tidak pernah
tercapai. Tidak ada goroutine lain. Itulah deadlock.

Ada dua jalan keluar. Beri channel ruang untuk nilai-nilainya, supaya pengirimannya tidak
butuh penerima: buffer berukuran 3. Atau biarkan pihak lain yang mengirim, supaya `main`
mencapai loop selagi pengirimnya menunggu: sebuah goroutine.

**Solusi yang dikerjakan.** Perbaikan 1, channel dengan buffer. Hanya baris `make` yang
berubah:

```go
	scores := make(chan int, 3)
```

Perbaikan 2, pengiriman di dalam goroutine, dengan channel tetap tanpa buffer:

```go
	scores := make(chan int)

	go func() {
		scores <- 70
		scores <- 80
		scores <- 75
	}()
```

File solusinya menjalankan kedua perbaikan, satu setelah yang lain. Masing-masing
mencetak baris-baris ini.

Output:

    Score: 70
    Score: 80
    Score: 75
    Total: 225

Perbaikan 1 hanya berhasil karena tepat tiga nilai dikirim dan buffer-nya menampung tiga.
Dengan nilai keempat, deadlock terjadi lagi. Perbaikan 2 tidak butuh buffer dengan ukuran yang pas, karena penerimanya berjalan pada waktu yang sama. Cara ini berhasil selama penerima mengambil nilai sebanyak yang dikirim. Itulah sebabnya bab
tadi mengatakan bahwa buffer secara umum bukan perbaikan: buffer hanya memindahkan
batasnya.

**Kesalahan umum.**

- Buffer berukuran 2. Dua pengiriman muat, yang ketiga menunggu, dan deadlock-nya kembali,
  sekarang pada pengiriman ketiga.
- Memindahkan loop penerima ke dalam goroutine, dan membiarkan pengiriman tetap di
  `main`. Itu juga berhasil, tetapi lalu `main` harus menunggu loop-nya selesai
  sebelum berakhir, atau nilai-nilainya mungkin tidak pernah tercetak. Perbaikan 2
  menghindari hal itu, karena `main` yang menjadi penerima.

## Tantangan — Panjang kata

**Soal.** Pipeline tiga tahap: kata, panjang kata, dan pencetakan.

**Cara berpikir.** Salin bentuk pipeline dari bab tadi. Setiap tahap menerima dari channel
sebelumnya, mengirim ke channel sesudahnya, dan menutup channel tempat dia mengirim ketika
input-nya habis. Kamu butuh dua channel: satu berisi `string` dari `words` ke `lengths`,
dan satu berisi `wordLength` dari `lengths` ke `main`. Kata terpanjang adalah pola "simpan
yang terbaik sejauh ini" dari Bab 20. Mulai dengan `wordLength` kosong, dan ganti setiap
kali kata yang lebih panjang tiba.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"strings"
)

// wordLength is one word and how many letters it has.
type wordLength struct {
	word   string
	length int
}

// words sends each word of text on out, then closes out.
func words(text string, out chan<- string) {
	for _, w := range strings.Fields(text) {
		out <- w
	}
	close(out)
}

// lengths receives words from in, and sends each with its length to out.
func lengths(in <-chan string, out chan<- wordLength) {
	for w := range in {
		out <- wordLength{word: w, length: len(w)}
	}
	close(out)
}

func main() {
	text := "goroutines send values over channels to each other"

	wordsCh := make(chan string)
	lengthsCh := make(chan wordLength)

	go words(text, wordsCh)
	go lengths(wordsCh, lengthsCh)

	longest := wordLength{}
	for wl := range lengthsCh {
		fmt.Println(wl.word, wl.length)
		if wl.length > longest.length {
			longest = wl
		}
	}
	fmt.Println("Longest:", longest.word)
}
```

Output:

    goroutines 10
    send 4
    values 6
    over 4
    channels 8
    to 2
    each 4
    other 5
    Longest: goroutines

`len(w)` menghitung byte, yang sama dengan huruf untuk kata-kata bahasa Inggris ini
(Bab 12).

**Kesalahan umum.**

- Menutup `wordsCh` di `lengths`. Sebuah tahap hanya menutup channel tempat dia
  **mengirim**. Dengan `in <-chan string`, Go bahkan tidak mengizinkannya: `close` pada
  channel yang hanya-terima tidak bisa dikompilasi.
- Memberi kedua tahap channel yang sama untuk input dan output. Setiap mata rantai butuh
  channel-nya sendiri.
- Lupa `go` di depan `words` atau `lengths`. Tahap itu lalu berjalan di `main`, mengirim
  nilai pertamanya, dan menunggu penerima yang belum dimulai: deadlock.

## Selesai?

Kamu bisa mengoper nilai di antara goroutine dengan channel, menutupnya untuk mengatakan
bahwa kamu sudah selesai, dan merangkai goroutine menjadi pipeline. Sejauh ini, setiap
nilai hanya punya satu pemilik dalam satu waktu. Bab berikutnya, **Berbagi data dengan
aman**, membahas apa yang salah ketika beberapa goroutine mengubah variabel yang sama, dan
bagaimana mutex mencegahnya.
