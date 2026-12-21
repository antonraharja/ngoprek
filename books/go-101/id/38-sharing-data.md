# 38. Berbagi data dengan aman

Di Bab 37, setiap variabel punya satu pemilik. Goroutine lain mengirim nilai kepadanya
lewat channel, dan hanya pemiliknya yang mengubahnya. Aturan itu menjaga semuanya tetap
aman, tetapi tidak selalu praktis. Server web, misalnya, menyimpan satu daftar pengunjung,
dan setiap request ingin menambahkan ke daftar itu.

Bab ini menunjukkan apa yang salah ketika beberapa goroutine mengubah variabel yang sama,
cara menemukan masalahnya, dan cara memperbaikinya dengan **mutex**. Bab ini ditutup
dengan **worker pool**, yang menjalankan banyak pekerjaan hanya dengan beberapa goroutine.

## Update yang hilang

Di sini sepuluh goroutine masing-masing menambahkan 1 ke penghitung yang sama, seratus
ribu kali. Jawabannya seharusnya satu juta. Ini `exercises/38/01-lost-updates.go`:

```go
func main() {
	count := 0

	var wg sync.WaitGroup
	for range 10 {
		wg.Go(func() {
			for range 100000 {
				count = count + 1
			}
		})
	}
	wg.Wait()

	fmt.Println("Expected: 1000000")
	fmt.Println("Got:     ", count)
}
```

Salah satu kemungkinan hasil jalannya.

Output:

    Expected: 1000000
    Got:      418273

Jalankan lagi, dan kamu mendapat angka salah yang lain. Sesekali hasilnya bahkan bisa
mendekati jawaban yang benar. Itu lebih buruk, bukan lebih baik: program yang hanya
kadang-kadang salah sulit ditangkap.

Ke mana perginya penambahan yang hilang? `count = count + 1` tampak seperti satu langkah,
tetapi komputer mengerjakannya dalam tiga: **membaca** `count`, **menambah** 1, lalu
**menulis** hasilnya kembali. Dua goroutine bisa mengerjakan langkah-langkah itu pada saat
yang sama:

| Goroutine A | Goroutine B | `count` |
|-------------|-------------|---------|
| membaca 10 | | 10 |
| | membaca 10 | 10 |
| menulis 11 | | 11 |
| | menulis 11 | 11 |

Keduanya menambah 1, tetapi `count` hanya naik satu. Satu penambahan hilang. Ini disebut
**update yang hilang** (*lost update*), dan dalam satu kali jalan seperti di atas, hal ini
terjadi ribuan kali.

Ketika dua goroutine menyentuh variabel yang sama pada saat yang sama, dan setidaknya satu
di antaranya mengubahnya, itulah **data race**. Data race selalu merupakan bug, meskipun
output-nya kebetulan tampak benar.

## Pendeteksi race

Go punya alat yang menemukan data race untukmu: **pendeteksi race** (*race detector*).
Tambahkan `-race` ke `go run`:

```bash
go run -race exercises/38/01-lost-updates.go
```

Programnya berjalan lebih lambat, dan Go mengawasi setiap pembacaan dan penulisan. Ketika
dua goroutine menyentuh memori yang sama tanpa perlindungan, Go mencetak laporan.
Laporannya panjang, tetapi awalnya kira-kira seperti ini.

Output:

    ==================
    WARNING: DATA RACE
    Read at 0x00c000012108 by goroutine 8:
      main.main.func1()
          C:/Workspace/Go/exercises/38/01-lost-updates.go:20 +0x84
    ...
    Previous write at 0x00c000012108 by goroutine 7:
      main.main.func1()
          C:/Workspace/Go/exercises/38/01-lost-updates.go:20 +0x96
    ...

Laporannya berakhir seperti ini.

Output:

    Found 2 data race(s)
    exit status 66

Jumlahnya bisa berbeda di setiap kali jalan: di sini satu goroutine membaca `count`
sementara goroutine lain menulisnya, dan dua goroutine juga menulisnya bersamaan, jadi
pendeteksi melaporkan dua race. `WARNING: DATA RACE` mengatakan apa yang ditemukan. Baris-baris di bawahnya mengatakan di
mana: dua goroutine yang berbeda memakai memori yang sama, keduanya di baris 20, baris
`count = count + 1`. `main.main.func1` adalah nama yang diberikan Go untuk function literal pertama di dalam `main`. Di Ubuntu, path-nya diawali `/home/` dan nama penggunamu, sebagai ganti `C:/`.

Pendeteksi ini hanya menemukan race yang benar-benar terjadi selama dia mengawasi, jadi
jalankan program seperti cara program itu sungguh dipakai. Kalau tidak ada yang
dilaporkan, itu kabar baik, tetapi bukan bukti.

::: note
Di Windows, `-race` butuh compiler C, seperti gcc dari MinGW-w64, dan installer Go dari
Bab 6 tidak menyertakannya. Tanpa compiler itu, Go berhenti dengan error yang menyebut
`cgo`, alih-alih menjalankan programnya. Kamu tidak butuh pendeteksi ini untuk mengikuti
bab ini: aturan-aturan di bawah menjaga programmu bebas dari race. Di Ubuntu, pasang compiler C dengan `sudo apt install gcc`, dan `-race` pun berfungsi. Tanpa compiler itu, Go berhenti dengan `-race requires cgo; enable cgo by setting CGO_ENABLED=1`.
:::

## `sync.Mutex`: satu per satu

Solusinya adalah memastikan hanya satu goroutine pada satu waktu yang bisa membaca,
menambah, dan menulis. **Mutex** (kependekan dari *mutual exclusion*) adalah lock untuk
ini. `sync.Mutex` punya dua method:

- `mu.Lock()` mengambil lock. Kalau goroutine lain sedang memegangnya, `Lock` menunggu
  sampai lock itu bebas.
- `mu.Unlock()` mengembalikan lock, supaya goroutine yang sedang menunggu bisa
  mengambilnya.

Karena itu, kode di antara `Lock` dan `Unlock` hanya bisa berjalan di satu goroutine pada
satu waktu. Ini `exercises/38/02-mutex-counter.go`:

```go
func main() {
	// mu protects count. Any code that reads or changes count must hold mu.
	var mu sync.Mutex
	count := 0

	var wg sync.WaitGroup
	for range 10 {
		wg.Go(func() {
			for range 100000 {
				mu.Lock()
				count = count + 1
				mu.Unlock()
			}
		})
	}
	wg.Wait()

	fmt.Println("Expected: 1000000")
	fmt.Println("Got:     ", count)
}
```

Output-nya sama di setiap kali jalan.

Output:

    Expected: 1000000
    Got:      1000000

Seperti `sync.WaitGroup`, `sync.Mutex` siap dipakai begitu dideklarasikan. Nilai nolnya
adalah mutex yang tidak di-lock.

Lihat komentar di atas `mu`. Mutex tidak tahu apa yang dilindunginya. Tidak ada apa pun di
Go yang menghubungkan `mu` dengan `count`. Cara ini berhasil hanya karena **setiap** bagian
kode yang menyentuh `count` mengambil `mu` lebih dulu. Satu baris yang mengubah `count`
tanpa lock, dan race-nya kembali. Komentar itu memberi tahu pembaca berikutnya aturannya.

`fmt.Println` terakhir membaca `count` tanpa lock. Itu aman, karena dia berjalan setelah
`wg.Wait()`, ketika setiap goroutine sudah selesai, dan tidak ada lagi yang bisa menyentuh
`count`.

::: try-this
Buka `exercises/38/02-mutex-counter.go` dan pindahkan `mu.Lock()` dan `mu.Unlock()` supaya
keduanya mengapit seluruh loop `for` bagian dalam, bukan hanya satu baris itu. Apakah
jawabannya masih benar? Lebih lambat atau lebih cepat? (Jawabannya benar, dan biasanya
lebih cepat, karena setiap goroutine mengambil lock sekali, bukan 100.000 kali. Tetapi sekarang
goroutine-goroutine itu bergiliran, dan tidak ada yang berjalan bersamaan. Program yang
sebenarnya menjaga bagian yang di-lock tetap kecil.)
:::

## Map yang dipakai bersama tanpa lock

Pada penghitung, data race memberi angka yang salah. Pada map, Go menyadarinya dan
menghentikan seluruh program. Ini `exercises/38/03-map-crash.go`:

```go
func main() {
	counts := map[string]int{}

	var wg sync.WaitGroup
	for range 2 {
		wg.Go(func() {
			for range 100000 {
				counts["apple"] = counts["apple"] + 1
			}
		})
	}
	wg.Wait()

	fmt.Println(counts["apple"])
}
```

Program ini hampir selalu berhenti dengan error ini.

Output:

    fatal error: concurrent map writes

diikuti daftar panjang goroutine. Kadang pesannya
`fatal error: concurrent map read and map write`, karena baris itu juga membaca map. Map
menyimpan datanya dalam susunan internal yang cermat, dan dua goroutine yang mengubahnya
bersamaan bisa merusak susunan itu. Go memeriksa hal ini, dan memilih berhenti daripada
melanjutkan dengan map yang rusak.

Ini bukan panic yang bisa kamu tangkap atau abaikan. Program langsung berakhir. Di server
web, ini akan menjatuhkan seluruh situs, untuk setiap pengunjung, hanya karena dua request
datang bersamaan. Setiap map yang diubah oleh beberapa goroutine butuh mutex.

## Mutex di dalam struct

Di program yang sebenarnya, mutex tinggal di sebelah data yang dilindunginya, di struct
yang sama, dan method dari struct itu yang mengambil lock. Kode di luar struct tidak pernah
menyentuh lock atau datanya. Kode itu memanggil method-nya. Ini `exercises/38/04-tally.go`:

```go
// tally counts words. Make one with newTally. It is safe to use from many
// goroutines at once.
type tally struct {
	mu     sync.Mutex     // mu protects counts
	counts map[string]int // word -> how many times it was seen
}

func newTally() *tally {
	return &tally{counts: map[string]int{}}
}

// add counts one more of word.
func (t *tally) add(word string) {
	t.mu.Lock()
	defer t.mu.Unlock()

	t.counts[word] = t.counts[word] + 1
}

// count returns how many times word was seen.
func (t *tally) count(word string) int {
	t.mu.Lock()
	defer t.mu.Unlock()

	return t.counts[word]
}

// snapshot returns a copy of all the counts. The caller can use the copy for
// as long as it likes, without the lock.
func (t *tally) snapshot() map[string]int {
	t.mu.Lock()
	defer t.mu.Unlock()

	return maps.Clone(t.counts)
}
```

`main` memulai satu goroutine per baris teks. Masing-masing memecah barisnya menjadi kata
dan memanggil `words.add` untuk setiap kata:

```go
words := newTally()

var wg sync.WaitGroup
for _, line := range lines {
	wg.Go(func() {
		for _, w := range strings.Fields(line) {
			words.add(w)
		}
	})
}
wg.Wait()

fmt.Println("the:", words.count("the"))
```

Lalu `main` mengurutkan key dari snapshot dan mencetaknya.

Output:

    the: 4
    a    2
    and  1
    cat  2
    dog  2
    log  1
    mat  1
    on   2
    sat  2
    the  4

Goroutine-goroutine itu berjalan dalam urutan apa saja, tetapi hitungannya selalu sama.
Ini bentuk yang diajarkan Bab 30 untuk tipe kecil, dengan satu tambahan: lock.

- **Mutex adalah sebuah field, di sebelah datanya**, dengan komentar yang mengatakan apa
  yang dilindunginya. Siapa pun yang membaca struct itu melihat aturannya.
- **Setiap method dimulai dengan `t.mu.Lock()` dan `defer t.mu.Unlock()`.** `defer`, dari
  Bab 31, mengembalikan lock di setiap jalan keluar dari method. Tanpanya, satu `return`
  awal yang lupa memanggil `Unlock` membuat mutex di-lock selamanya, dan `Lock`
  berikutnya menunggu selamanya.
- **Method-nya memakai receiver pointer**, `(t *tally)`. Dengan receiver nilai, setiap
  pemanggilan akan mendapat salinan struct, dan bersamanya salinan mutex. Setiap
  pemanggilan akan me-lock salinannya sendiri, yang tidak melindungi apa-apa. `go vet`
  menangkap ini, dengan pesan yang mengatakan method-nya `passes lock by value`. Untuk
  alasan yang sama, `newTally` mengembalikan pointer, dan program meneruskan pointer itu,
  tidak pernah salinan struct-nya.
- **Membaca juga mengambil lock.** `count` hanya membaca map, tetapi membaca pada saat
  goroutine lain menulis tetap merupakan data race, seperti yang ditunjukkan crash map
  tadi.
- **`snapshot` mengembalikan salinan.** `maps.Clone`, dari package `maps`, membuat map baru
  dengan key dan nilai yang sama. Kalau `snapshot` mengembalikan `t.counts` itu sendiri,
  pemanggil akan memegang map yang asli tanpa lock, dan bisa membacanya saat goroutine lain
  sedang menambahkan ke dalamnya. Salinannya hanya milik pemanggil. Untuk slice,
  `slices.Clone` melakukan tugas yang sama.

::: warn
Method yang memegang lock tidak boleh memanggil method lain yang me-lock mutex yang sama.
Kalau `add` memanggil `t.count(word)`, `count` akan menunggu `add` mengembalikan lock, dan
`add` akan menunggu `count` selesai. Keduanya menunggu selamanya. Mutex Go tidak
mengizinkan satu goroutine me-lock-nya dua kali. Jaga method yang mengambil lock tetap
kecil, dan biarkan mereka memakai field-nya secara langsung.
:::

::: try-this
Buka `exercises/38/04-tally.go` dan tambahkan method `total() int` yang mengembalikan jumlah
kata yang sudah dihitung, dengan menjumlahkan nilai-nilai di map. Pakai lock seperti method
lainnya, dan cetak totalnya di akhir `main`. Ada 17 kata.
:::

## Atau jangan berbagi sama sekali

Ada cara lain untuk menyelesaikan masalah yang sama, cara yang dipakai Bab 37: serahkan map
kepada **satu** goroutine, dan biarkan goroutine lain mengirim kata kepadanya lewat channel.
Hanya pemiliknya yang pernah menyentuh map, jadi tidak ada yang perlu di-lock. Ini
`exercises/38/05-owner.go`:

```go
// countWords is the owner. It reads words until the channel is closed, then
// sends the finished map on result.
func countWords(words <-chan string, result chan<- map[string]int) {
	counts := map[string]int{}
	for w := range words {
		counts[w] = counts[w] + 1
	}
	result <- counts
}

func main() {
	lines := []string{
		"the cat sat on the mat",
		"the dog sat on the log",
		"a cat and a dog",
	}

	words := make(chan string)
	result := make(chan map[string]int)
	go countWords(words, result)

	var wg sync.WaitGroup
	for _, line := range lines {
		wg.Go(func() {
			for _, w := range strings.Fields(line) {
				words <- w
			}
		})
	}
	wg.Wait()
	close(words)

	counts := <-result
```

Output-nya tabel yang sama seperti tadi. `main` menunggu para pengirim, menutup `words`
supaya `for range` milik si pemilik berakhir, lalu menerima map yang sudah jadi. Setelah
pemiliknya mengirim map itu, dia tidak lagi menyentuhnya, jadi `main` bebas memakainya.

Cara mana yang lebih baik? Keduanya benar. Panduan kasarnya:

- Pakai **mutex** ketika beberapa goroutine perlu membaca dan mengubah data kapan saja
  mereka mau, seperti daftar pesan di server web. Struct dengan mutex dan beberapa method
  kecil itu pendek dan jelas.
- Pakai **goroutine pemilik dan channel** ketika pekerjaannya mengalir ke satu arah: banyak
  goroutine menghasilkan nilai, dan satu goroutine mengumpulkannya.

## Worker pool

Bab 36 memulai satu goroutine per pekerjaan. Itu tidak masalah untuk tiga unduhan. Tetapi
bagaimana dengan sepuluh ribu file? Sepuluh ribu goroutine bukan masalah bagi Go sendiri,
tetapi sepuluh ribu file yang terbuka pada saat yang sama bisa terlalu banyak untuk sistem
operasi, dan sebuah disk atau server web hanya sanggup mengerjakan sekian banyak hal
sekaligus.

**Worker pool** menyelesaikan ini. Sejumlah goroutine yang tetap, para **worker**,
mengambil pekerjaan dari satu channel, satu per satu, dan mengirim hasilnya ke channel
lain. Dengan tiga worker, tidak lebih dari tiga pekerjaan berjalan sekaligus, berapa pun
banyaknya pekerjaan. Ini `exercises/38/06-worker-pool.go`:

```go
// result is what a worker sends back for one job.
type result struct {
	job    int
	square int
	worker int
}

// worker takes jobs until the jobs channel is closed and empty.
func worker(id int, jobs <-chan int, results chan<- result) {
	for n := range jobs {
		time.Sleep(100 * time.Millisecond) // pretend this is slow work
		results <- result{job: n, square: n * n, worker: id}
	}
}

func main() {
	start := time.Now()

	jobs := make(chan int)
	results := make(chan result)

	// Start the workers.
	var wg sync.WaitGroup
	for id := 1; id <= 3; id++ {
		wg.Go(func() {
			worker(id, jobs, results)
		})
	}

	// Send the jobs, then close the channel so the workers know there are no
	// more. This runs in its own goroutine, so main can read results meanwhile.
	go func() {
		for n := 1; n <= 8; n++ {
			jobs <- n
		}
		close(jobs)
	}()

	// Close results once every worker has finished.
	go func() {
		wg.Wait()
		close(results)
	}()

	total := 0
	for r := range results {
		fmt.Printf("worker %d: %d squared is %d\n", r.worker, r.job, r.square)
		total = total + r.square
	}

	fmt.Println("Sum of the squares:", total)
	fmt.Println("Took about", time.Since(start).Round(100*time.Millisecond))
}
```

Salah satu kemungkinan hasil jalannya.

Output:

    worker 3: 1 squared is 1
    worker 1: 3 squared is 9
    worker 2: 2 squared is 4
    worker 2: 4 squared is 16
    worker 3: 5 squared is 25
    worker 1: 6 squared is 36
    worker 1: 7 squared is 49
    worker 3: 8 squared is 64
    Sum of the squares: 204
    Took about 300ms

Worker mana yang mendapat pekerjaan mana berubah dari satu kali jalan ke kali berikutnya,
begitu juga urutan barisnya. Jumlahnya selalu 204. Delapan pekerjaan masing-masing 100
milidetik, tiga sekaligus, butuh tiga putaran: sekitar 300 milidetik. Satu per satu,
semuanya akan butuh 800.

Ada empat jenis goroutine di sini, dan masing-masing punya satu tugas:

1. **Tiga worker.** Masing-masing berputar atas `jobs` dengan `for range`. Worker mana pun
   yang sedang bebas mengambil pekerjaan berikutnya. Ketika `jobs` sudah ditutup dan
   kosong, loop-nya berakhir, dan worker itu selesai.
2. **Satu pengirim.** Dia mengirim kedelapan pekerjaan, lalu menutup `jobs`. Dia menjadi
   goroutine tersendiri karena setiap pengiriman menunggu worker yang bebas, dan worker
   menunggu `main` mengambil hasilnya. Kalau `main` sendiri yang mengirim semua pekerjaan
   sebelum membaca hasil apa pun, semua akan saling menunggu: deadlock.
3. **Satu penutup.** Dia menunggu para worker dengan WaitGroup, lalu menutup `results`.
   Ini pola "tunggu, lalu tutup" dari Bab 37.
4. **`main`**, yang berputar atas `results` sampai channel itu ditutup, dan menjumlahkan
   totalnya.

Perhatikan bahwa `total` hanya diubah oleh `main`, jadi tidak butuh mutex. Para worker
mengirim nilai, dan tidak berbagi variabel apa pun. Kalau para worker memang perlu
memperbarui data bersama, seperti hitungan kata, mereka akan memanggil method dari
struct dengan mutex, seperti `tally` di atas.

Jumlah worker adalah tombol pengaturnya. Satu worker mengerjakan pekerjaan satu per satu.
Seratus worker untuk delapan pekerjaan sama saja dengan satu goroutine per pekerjaan. Di
antaranya ada jumlah yang membuat komputer tetap sibuk tanpa kewalahan. Untuk pekerjaan
yang membaca file, beberapa worker per core adalah awal yang baik. Pencari Duplikat di
akhir bagian ini membiarkanmu memilihnya dengan flag.

::: try-this
Buka `exercises/38/06-worker-pool.go`. Ubah jumlah worker menjadi 1, lalu menjadi 8, dan
bandingkan waktunya. Lalu kembalikan ke 3, dan kirim 20 pekerjaan, bukan 8. Kira-kira
berapa lama waktunya?
:::

## PR

Starter PR ada di `exercises/38/homework/`. Jalankan semuanya dari folder `Go`-mu.
Masing-masing bisa langsung dijalankan, tetapi Soal 1 memberi jawaban yang salah sampai
kamu memperbaikinya.

::: homework
### Soal 1 — Perbaiki saldo

Buka `exercises/38/homework/01-fix-the-balance.go`. Empat goroutine masing-masing menyetor 1,
seratus ribu kali, dan empat lagi menarik 1 sebanyak itu juga, jadi saldonya seharusnya
berakhir di 1000. Jalankan: ternyata tidak. Lindungi `balance` dengan `sync.Mutex`, supaya
program mencetak `Balance: 1000` setiap kali.

### Soal 2 — Daftar tamu

Buka `exercises/38/homework/02-guest-list.go`. Tulis tipe `guestList`: struct dengan
`sync.Mutex` dan slice nama, dan tiga method dengan receiver pointer, `add`, `size`, dan
`sorted`. Masing-masing me-lock mutex dan melepasnya dengan `defer`. `sorted`
mengembalikan salinan yang terurut, dan membiarkan daftarnya sendiri tidak berubah. `main`
sudah selesai.

### Soal 3 — Pool berisi empat

Buka `exercises/38/homework/03-slow-lengths.go`. Mengukur sepuluh kata satu per satu butuh
dua detik. Pakai worker pool dengan empat worker, lalu cetak kata-katanya beserta panjangnya
dalam urutan aslinya. Waktunya seharusnya sekitar 600 milidetik. Kirim setiap pekerjaan
dengan indeksnya di slice, dan kirim indeks itu kembali bersama hasilnya.

### Tantangan — Menghitung kata dengan pool

Buka `exercises/38/homework/04-word-count-pool.go`. Hitung setiap kata di lima dokumen
pendek dengan pool berisi tiga worker, yang semuanya menambahkan ke satu tally bersama:
struct dengan mutex dan map. Ubah setiap kata menjadi huruf kecil dengan `strings.ToLower`.
Lalu cetak lima kata yang paling sering muncul, yang paling sering lebih dulu, dan kata-kata
dengan hitungan yang sama dalam urutan abjad.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](38-sharing-data-solutions.html).
