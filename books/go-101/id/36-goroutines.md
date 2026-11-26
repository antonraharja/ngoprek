# 36. Goroutine

Setiap program sejauh ini mengerjakan satu hal dalam satu waktu. Alat Daftar Tugas membaca
filenya, mengubah satu tugas, dan menulis filenya kembali, dan memang begitulah seharusnya
alat itu bekerja. Tetapi ada pekerjaan yang sebagian besar waktunya dipakai untuk
**menunggu**: menunggu file dibaca, menunggu halaman web menjawab, menunggu perhitungan
lambat selesai. Mengerjakannya satu per satu membuang waktu tunggu itu.

Bagian 8 membahas cara mengerjakan beberapa hal pada waktu yang sama. Bab ini memulainya
dengan **goroutine**. Bab 37 membuat goroutine bisa saling menyerahkan hasil dengan
**channel**. Bab 38 menunjukkan cara berbagi data di antara goroutine dengan aman, dan
Bab 39 cara menghentikannya dengan timeout dan Ctrl+C. Bagian ini diakhiri dengan
Pencari Duplikat, alat yang menelusuri sebuah folder untuk mencari file yang identik dan
memeriksa beberapa file sekaligus.

## Satu per satu

Ini program dengan tiga pekerjaan lambat, `exercises/36/01-one-after-another.go`. Setiap
`download` berpura-pura mengambil sebuah file. Fungsi ini tidak benar-benar mengambil
apa-apa: `time.Sleep` menggantikan setengah detik waktu tunggu yang akan dialami unduhan
sungguhan.

```go
// Chapter 36 example: three slow jobs, one after another.
// Run with: go run exercises/36/01-one-after-another.go

package main

import (
	"fmt"
	"time"
)

// download pretends to fetch a file. time.Sleep stands in for the waiting.
func download(name string) {
	fmt.Println("Start", name)
	time.Sleep(500 * time.Millisecond)
	fmt.Println("Done ", name)
}

func main() {
	start := time.Now()

	download("a.txt")
	download("b.txt")
	download("c.txt")

	fmt.Println("Took", time.Since(start).Round(100*time.Millisecond))
}
```

Output:

    Start a.txt
    Done  a.txt
    Start b.txt
    Done  b.txt
    Start c.txt
    Done  c.txt
    Took 1.5s

`time.Since(start)` mengukur waktunya, seperti di Bab 35.
`.Round(100*time.Millisecond)` membulatkan durasinya ke sepersepuluh detik terdekat,
supaya yang tercetak `1.5s`, bukan sesuatu seperti `1.502113s`.

Tiga pekerjaan masing-masing setengah detik memakan waktu satu setengah detik. Selama
program menunggu `a.txt`, dia sama sekali tidak mengerjakan hal lain, padahal `b.txt` dan
`c.txt` sebenarnya sudah bisa mulai diambil.

## Apa arti "pada waktu yang sama"

Komputermu punya beberapa **core**: bagian-bagian prosesor yang masing-masing bisa
menjalankan kode. Komputer itu benar-benar bisa mengerjakan beberapa hal pada saat yang
sama. Bahkan satu core pun bisa menjaga beberapa pekerjaan tetap berjalan, dengan beralih
ke pekerjaan lain setiap kali pekerjaan yang sedang berjalan harus menunggu.

Go menangani keduanya untukmu. Kamu memberi tahu pekerjaan mana yang boleh berjalan pada
waktu yang sama, dan Go memutuskan pekerjaan mana yang berjalan di core mana, dan kapan.
Ini disebut **konkurensi** (concurrency): beberapa pekerjaan sedang berlangsung sekaligus,
bukan satu setelah yang lain.

## `go`: memulai goroutine

**Goroutine** adalah pemanggilan fungsi yang berjalan pada waktu yang sama dengan bagian
program lainnya. Untuk memulainya, taruh kata `go` di depan pemanggilannya:

```go
go count("goroutine")
```

Pemanggilan itu dimulai, dan baris itu langsung selesai, tanpa menunggu `count` selesai.
Baris berikutnya di `main` berjalan selagi `count` masih berlangsung.

`main` juga sebuah goroutine: yang pertama, yang dimulai Go untukmu. Ini `main` dan satu
goroutine lagi, keduanya menghitung, di `exercises/36/03-two-at-once.go`:

```go
func count(name string) {
	for i := 1; i <= 3; i++ {
		fmt.Println(name, i)
		time.Sleep(100 * time.Millisecond)
	}
}

func main() {
	go count("goroutine")
	count("main")
}
```

Satu kali jalan mencetak:

    main 1
    goroutine 1
    goroutine 2
    main 2
    goroutine 3
    main 3

Jalankan beberapa kali, dan urutannya berubah. Kedua goroutine mencetak lalu tidur
sepersepuluh detik, jadi keduanya bangun pada saat yang hampir sama, dan mana pun bisa
duluan. **Urutan berjalannya goroutine tidak tetap.** Setiap output di bagian buku ini
yang berasal dari beberapa goroutine adalah salah satu kemungkinan jalannya program.
Output-mu mungkin berbeda urutannya.

## Ketika `main` selesai, semuanya berhenti

Hapus `count` yang kedua, dan `main` tidak punya apa-apa lagi untuk dikerjakan. Ini
`exercises/36/02-main-ends.go`:

```go
func main() {
	go count("goroutine")
	fmt.Println("main is done")
}
```

Output:

    main is done

Goroutine itu tidak sempat mencetak. **Ketika `main` selesai, program berakhir**, dan
goroutine apa pun yang masih berjalan dihentikan saat itu juga. Tidak ada yang
menunggunya. (Sesekali, `goroutine 1` sempat menyelinap sebelum akhir. Itu keberuntungan,
bukan sesuatu yang bisa diandalkan.)

Kamu bisa menaruh `time.Sleep(time.Second)` di akhir `main`, dan goroutine itu biasanya
akan selesai. Tetapi itu tebakan. Terlalu pendek, dan pekerjaan hilang. Terlalu panjang,
dan program menunggu tanpa alasan. Yang kamu butuhkan adalah cara menunggu tepat sampai
goroutine-goroutine itu selesai.

## Menunggu dengan `sync.WaitGroup`

**`sync.WaitGroup`** dari package `sync` mencatat jumlah goroutine yang masih berjalan,
dan membuatmu bisa menunggu sampai jumlah itu nol. Ini `exercises/36/04-waitgroup.go`:

```go
// Chapter 36 example: wait for goroutines with a sync.WaitGroup.
// Run with: go run exercises/36/04-waitgroup.go

package main

import (
	"fmt"
	"sync"
)

func greet(name string) {
	fmt.Println("Hello,", name)
}

func main() {
	var wg sync.WaitGroup

	wg.Go(func() {
		greet("Ana")
	})
	wg.Go(func() {
		greet("Budi")
	})
	wg.Go(func() {
		greet("Citra")
	})

	wg.Wait()
	fmt.Println("All done")

	// Try this: run the program several times and watch the order of the
	// names. Then add a fourth greeting.
}
```

Satu kali jalan mencetak:

    Hello, Citra
    Hello, Ana
    Hello, Budi
    All done

Ketiga nama bisa datang dalam urutan apa pun, tetapi `All done` selalu terakhir. Langkah
demi langkah:

- `var wg sync.WaitGroup` membuat sebuah WaitGroup. Nilai nolnya, hitungan nol, siap
  dipakai.
- `wg.Go(f)` memulai fungsi `f` di goroutine baru, dan menambah satu ke hitungannya.
  Ketika `f` selesai, hitungannya turun satu.
- `wg.Wait()` memblokir sampai hitungannya nol. **Memblokir** (block) berarti berhenti di
  baris itu dan menunggu. Di sini, `main` menunggu sampai ketiga sapaan selesai.

`wg.Go` ditambahkan di Go 1.25. Kalau `go run` mengatakan `wg.Go undefined`, Go-mu lebih
lama: pasang yang lebih baru, seperti di Bab 6.

::: try-this
Buka `exercises/36/04-waitgroup.go` dan jalankan beberapa kali. Apakah urutan nama-namanya
berubah? Tambahkan sapaan keempat, dan periksa bahwa `All done` tetap datang terakhir.
:::

## Fungsi tanpa nama

`wg.Go` menginginkan fungsi yang tidak menerima apa-apa dan tidak mengembalikan apa-apa.
`greet` menerima sebuah nama, jadi tidak cocok. Kode itu membungkus pemanggilannya dalam
**function literal**: fungsi tanpa nama, yang ditulis tepat di tempat dia dipakai.

```go
func() {
	greet("Ana")
}
```

Ini sama dengan fungsi yang akan kamu tulis di bagian atas file, hanya tanpa nama. Bab 24
memberikan fungsi bernama ke `slices.SortFunc`. Function literal diberikan dengan cara yang
sama, tetapi ditulis di tempat. Fungsi test yang diberikan ke `t.Run` di Bab 34 juga
function literal.

Function literal bisa memakai variabel di sekitarnya. Di contoh berikutnya, literal itu
memakai `name`, variabel loop, yang tidak pernah diberikan kepadanya sebagai argumen.

## Tiga unduhan sekaligus

Sekarang unduhan dari awal bab, pada waktu yang sama. Ini
`exercises/36/05-at-the-same-time.go`:

```go
func main() {
	start := time.Now()

	var wg sync.WaitGroup
	files := []string{"a.txt", "b.txt", "c.txt"}
	for _, name := range files {
		wg.Go(func() {
			download(name)
		})
	}
	wg.Wait()

	fmt.Println("Took", time.Since(start).Round(100*time.Millisecond))
}
```

Satu kali jalan mencetak:

    Start c.txt
    Start b.txt
    Start a.txt
    Done  a.txt
    Done  c.txt
    Done  b.txt
    Took 500ms

Ketiganya dimulai, ketiganya menunggu pada waktu yang sama, dan ketiganya selesai
bersama-sama. Semuanya memakan waktu kira-kira sama dengan **satu** unduhan, bukan tiga.
Dengan sepuluh file pun waktunya tetap sekitar setengah detik. Itulah alasan memakai
goroutine: ketika pekerjaan-pekerjaan menghabiskan waktunya untuk menunggu, semuanya bisa
menunggu bersama-sama.

::: note
Setiap putaran loop mendapat variabel `name` **miliknya sendiri**, jadi setiap
function literal melihat nama filenya sendiri. Ini berlaku sejak Go 1.22. Go yang lebih
lama memakai satu variabel bersama untuk seluruh loop, dan setiap goroutine bisa
berakhir dengan nama yang terakhir. Kamu mungkin melihat kode lama yang mengakalinya dengan
baris seperti `name := name` di dalam loop. Dengan Go 1.22 atau yang lebih baru,
baris itu tidak diperlukan.
:::

::: try-this
Buka `exercises/36/05-at-the-same-time.go`. Tambahkan lebih banyak nama ke `files`, sampai
sepuluh. Berapa lama waktunya sekarang? Lalu ganti pemanggilan `wg.Go(...)` di loop
dengan `download(name)` biasa, dan bandingkan.
:::

## Bentuk lama: `Add` dan `Done`

Sebelum Go 1.25 belum ada `wg.Go`, dan kamu akan melihat bentuk lama ini di banyak kode.
Bentuk ini melakukan tiga hal yang sama secara manual. Ini `exercises/36/06-add-and-done.go`:

```go
// download takes a pointer to the WaitGroup, so that Done changes the one
// that main waits on, not a copy.
func download(name string, wg *sync.WaitGroup) {
	defer wg.Done()

	time.Sleep(500 * time.Millisecond)
	fmt.Println("Done", name)
}

func main() {
	var wg sync.WaitGroup
	files := []string{"a.txt", "b.txt", "c.txt"}
	for _, name := range files {
		wg.Add(1)
		go download(name, &wg)
	}
	wg.Wait()
	fmt.Println("All done")
}
```

Satu kali jalan mencetak:

    Done c.txt
    Done b.txt
    Done a.txt
    All done

- `wg.Add(1)` menambah satu ke hitungan. Panggil **sebelum** baris `go`, di `main`. Kalau
  dia berada di dalam goroutine, `wg.Wait()` bisa berjalan lebih dulu dan menemukan
  hitungan nol.
- `go download(name, &wg)` memulai goroutine-nya.
- `defer wg.Done()` mengurangi satu dari hitungan ketika `download` selesai, di setiap
  jalan keluar dari fungsi, seperti `defer` untuk menutup file di Bab 31.

Parameternya berupa pointer, `*sync.WaitGroup`, seperti di Bab 27. Kalau `download`
menerima `sync.WaitGroup` biasa, dia akan mendapat salinan, dan `Done`-nya akan mengurangi
hitungan salinan itu. Yang ada di `main` tidak akan pernah mencapai nol, dan program akan
berhenti dengan `fatal error: all goroutines are asleep - deadlock!`. Bab 37 menjelaskan
pesan itu.

`wg.Go` melakukan `Add`, `go`, dan `Done` untukmu, dan kamu tidak bisa melupakan satu pun
dari ketiganya. Pakai itu di kodemu sendiri.

## Satu slot untuk masing-masing

Goroutine sering menghitung sesuatu, dan program membutuhkan jawabannya. Salah satu cara
yang aman adalah memberi setiap goroutine **slot miliknya sendiri** di sebuah slice, yang
dibuat sebelum goroutine-goroutine itu dimulai. Ini `exercises/36/07-one-slot-each.go`:

```go
// slowSquare pretends that squaring a number takes a while.
func slowSquare(n int) int {
	time.Sleep(300 * time.Millisecond)
	return n * n
}

func main() {
	start := time.Now()

	numbers := []int{2, 3, 4, 5, 6}
	results := make([]int, len(numbers))

	var wg sync.WaitGroup
	for i, n := range numbers {
		wg.Go(func() {
			results[i] = slowSquare(n)
		})
	}
	wg.Wait()

	for i, n := range numbers {
		fmt.Printf("%d squared is %d\n", n, results[i])
	}
	fmt.Println("Took", time.Since(start).Round(100*time.Millisecond))
}
```

Output:

    2 squared is 4
    3 squared is 9
    4 squared is 16
    5 squared is 25
    6 squared is 36
    Took 300ms

Goroutine-goroutine itu selesai dalam urutan apa pun, tetapi jawabannya keluar dalam urutan
semula, karena masing-masing menulis ke `results[i]` dengan `i` miliknya sendiri.
Pencetakan terjadi setelah `wg.Wait()`, ketika setiap slot sudah terisi.

Ini berhasil karena tidak ada dua goroutine yang menyentuh elemen yang sama. Kalau beberapa
goroutine mengubah variabel yang **sama**, seperti satu total bersama, jawabannya bisa
hilang. Bab 38 menunjukkan masalah itu dan cara memperbaikinya. Bab 37 menunjukkan cara
lain untuk mendapatkan jawaban kembali: goroutine mengirimkannya lewat channel.

## PR

Starter PR ada di `exercises/36/homework/`. Masing-masing bisa langsung dijalankan.
Jalankan semuanya dari folder `go-work`.

::: homework
### Soal 1 — Tiga penyapa

Buka `exercises/36/homework/01-three-greeters.go`. Dengan `sync.WaitGroup` dan `wg.Go`,
mulai tiga goroutine yang memanggil `sayHello` dengan 1, 2, dan 3. Tunggu ketiganya, lalu
cetak `All greeters finished`. Jalankan beberapa kali dan bandingkan urutannya.

### Soal 2 — Tunggu mereka

Buka `exercises/36/homework/02-wait-for-them.go`. Program ini memulai tiga goroutine
dengan `go`, tetapi `main` tidak menunggu, jadi laporannya jarang muncul. Buat `main`
menunggu ketiganya sebelum mencetak `All reports in`. Jangan pakai `time.Sleep` di `main`.

### Soal 3 — Sarapan

Buka `exercises/36/homework/03-breakfast.go`. Tiga pekerjaan dapur berjalan satu per satu,
dan sarapan memakan waktu sekitar 1,2 detik. Jalankan ketiganya pada waktu yang sama,
supaya sarapan memakan waktu kira-kira selama pekerjaan yang paling lambat.

### Tantangan — Penghitung baris

Buka `exercises/36/homework/04-line-counter.go`. Hitung baris dari setiap file di slice
`files` pada waktu yang sama, satu goroutine per file, dengan fungsi `countLines` yang sudah
disediakan. Beri setiap goroutine slot miliknya sendiri di sebuah slice berisi nilai
`result`, lalu cetak setiap file dalam urutan semula, dengan jumlah barisnya atau
error-nya, dan akhiri dengan totalnya.
:::

Stuck atau sudah selesai? Buka [halaman solusi PR](36-goroutines-solutions.html).
