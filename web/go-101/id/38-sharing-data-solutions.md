# 38. Berbagi data dengan aman — Solusi PR

File solusi `.go` ada di `exercises/38/homework/solutions/`. Jalankan masing-masing dari
folder `Go`-mu. Kalau program mencetak dari beberapa goroutine, atau mengukur waktu,
output yang ditampilkan adalah salah satu kemungkinan hasil.

## Soal 1 — Perbaiki saldo

**Soal.** Delapan goroutine mengubah satu saldo. Hentikan update yang hilang.

**Cara berpikir.** Jalankan starter-nya dulu. Program itu mencetak saldo salah yang
berbeda setiap kali, seperti `Balance: 1734` atau `Balance: -2210`, karena setoran dan
penarikan hilang. Ini penghitung dari bab tadi, dua kali. Tambahkan `sync.Mutex` di
sebelah `balance`, dengan komentar yang mengatakan apa yang dilindunginya, dan pasang
`mu.Lock()` dan `mu.Unlock()` di sekitar **kedua** perubahan. Me-lock penambahan saja tidak
cukup: pengurangan tanpa lock tetap bisa bertabrakan dengan penambahan.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"sync"
)

func main() {
	// mu protects balance.
	var mu sync.Mutex
	balance := 1000

	var wg sync.WaitGroup
	for range 4 {
		wg.Go(func() {
			for range 100000 {
				mu.Lock()
				balance = balance + 1
				mu.Unlock()
			}
		})
		wg.Go(func() {
			for range 100000 {
				mu.Lock()
				balance = balance - 1
				mu.Unlock()
			}
		})
	}
	wg.Wait()

	fmt.Println("Balance:", balance)
}
```

Output-nya sama di setiap kali jalan.

Output:

    Balance: 1000

Di sini tidak ada `defer`, karena bagian yang di-lock hanya satu baris di dalam
loop, bukan seluruh fungsi. `defer` baru berjalan ketika function literal-nya
selesai, setelah 100.000 putaran, jadi `Lock` kedua di loop akan menunggu selamanya.

**Kesalahan umum.**

- Membuat dua mutex, satu untuk penambahan dan satu untuk pengurangan. Setiap lock hanya
  menahan goroutine yang memakai mutex yang *sama*, jadi penambahan dan pengurangan tetap
  bisa bertabrakan. Satu data, satu mutex.
- Mendeklarasikan mutex di dalam function literal. Setiap goroutine lalu punya mutex-nya
  sendiri, dan tidak ada yang pernah menunggu siapa pun.

## Soal 2 — Daftar tamu

**Soal.** Tipe yang menyimpan daftar nama, aman dipakai dari beberapa goroutine.

**Cara berpikir.** Ini `tally` dari bab tadi, dengan slice sebagai ganti map. Struct-nya
mendapat dua field: mutex, dengan komentarnya, dan slice. Setiap method dimulai dengan dua
baris yang sama, `g.mu.Lock()` dan `defer g.mu.Unlock()`, bahkan `size`, yang hanya
membaca. `sorted` tidak boleh mengurutkan `g.names` itu sendiri lalu mengembalikannya:
pemanggil akan memegang slice yang asli, tanpa lock. Method itu menyalin slice dengan
`slices.Clone`, yang melakukan untuk slice apa yang dilakukan `maps.Clone` untuk map, lalu
mengurutkan salinannya.

**Solusi yang dikerjakan.**

```go
// guestList holds names. Make one with newGuestList.
type guestList struct {
	mu    sync.Mutex // mu protects names
	names []string
}

func newGuestList() *guestList {
	return &guestList{}
}

func (g *guestList) add(name string) {
	g.mu.Lock()
	defer g.mu.Unlock()

	g.names = append(g.names, name)
}

func (g *guestList) size() int {
	g.mu.Lock()
	defer g.mu.Unlock()

	return len(g.names)
}

func (g *guestList) sorted() []string {
	g.mu.Lock()
	defer g.mu.Unlock()

	names := slices.Clone(g.names)
	slices.Sort(names)
	return names
}
```

Output:

    Guests: 9
    Ana, Arif, Budi, Joko, Keiko, Maya, Rina, Sari, Tom

Meja-meja menambahkan tamunya dalam urutan yang berbeda di setiap kali jalan, tetapi daftar
yang terurut selalu sama. `newGuestList` tidak perlu membuat slice-nya: slice `nil` punya
panjang 0, dan `append` bisa dipakai padanya.

**Kesalahan umum.**

- Receiver nilai, seperti `func (g guestList) add(name string)`. Setiap pemanggilan
  mendapat salinan struct, dengan salinan mutex dan salinan header slice-nya sendiri.
  Nama-namanya ditambahkan ke salinan itu lalu hilang, jadi hasilnya `Guests: 0`, dan
  `go vet` memperingatkan bahwa `add passes lock by value`.
- Tidak memakai lock di `size`, karena method itu "hanya membaca". Membaca saat goroutine
  lain sedang melakukan `append` tetap merupakan data race.
- Menulis `names := g.names` lalu mengurutkannya. Itu bukan salinan: keduanya berbagi item
  yang sama di bawahnya, jadi daftar yang asli ikut terurut, dan pemanggil bisa melihat
  perubahan berikutnya.

## Soal 3 — Pool berisi empat

**Soal.** Ukur sepuluh kata dengan empat worker, dan pertahankan urutan aslinya.

**Cara berpikir.** Tiru bentuk `exercises/38/06-worker-pool.go`: para worker, satu
pengirim, satu penutup, dan `main` yang membaca hasil. Hasil kembali dalam urutan
selesainya, bukan urutan kata-katanya, jadi setiap pekerjaan membawa **indeks**-nya, dan
setiap hasil membawanya kembali. Dua struct kecil, `job` dan `result`, menyimpan
pasangan-pasangan itu. `main` adalah satu-satunya goroutine yang menulis ke `lengths`, dan
dia menulis setiap panjang di indeksnya. Ini gagasan "satu slot untuk masing-masing" dari
Bab 36, dengan pool yang mengerjakannya.

**Solusi yang dikerjakan.**

```go
// job is one word, with its place in the slice.
type job struct {
	index int
	word  string
}

// result is the length of the word at index.
type result struct {
	index  int
	length int
}

func worker(jobs <-chan job, results chan<- result) {
	for j := range jobs {
		results <- result{index: j.index, length: measure(j.word)}
	}
}
```

dan di `main`, sebagai ganti loop yang lama:

```go
jobs := make(chan job)
results := make(chan result)

var wg sync.WaitGroup
for range 4 {
	wg.Go(func() {
		worker(jobs, results)
	})
}

go func() {
	for i, w := range words {
		jobs <- job{index: i, word: w}
	}
	close(jobs)
}()

go func() {
	wg.Wait()
	close(results)
}()

for r := range results {
	lengths[r.index] = r.length
}
```

Output:

    goroutine  9
    channel    7
    mutex      5
    worker     6
    pool       4
    select     6
    context    7
    deadline   8
    ticker     6
    signal     6
    Took about 600ms

Sepuluh pekerjaan, empat sekaligus, butuh tiga putaran masing-masing 200 milidetik: empat,
empat, lalu dua.

**Kesalahan umum.**

- Menulis `wg.Wait()` dan `close(results)` di `main`, sebelum loop
  `for range results`. Para worker menunggu untuk mengirim hasil yang belum dibaca siapa
  pun, dan `main` menunggu para worker: deadlock.
- Lupa `close(jobs)`. Loop `for range` para worker tidak pernah berakhir, jadi
  `wg.Wait()` tidak pernah kembali, `results` tidak pernah ditutup, dan program berhenti
  dengan error deadlock.
- Menambahkan setiap hasil ke slice begitu hasil itu datang. Panjang-panjangnya lalu keluar
  dalam urutan selesainya pekerjaan, yang berubah dari satu kali jalan ke kali berikutnya.

## Tantangan — Menghitung kata dengan pool

**Soal.** Tiga worker menghitung kata dari lima dokumen ke satu tally bersama, lalu
mencetak lima teratas.

**Cara berpikir.** Dua bagian dari bab tadi bisa digabungkan. Tally-nya adalah struct dari
`exercises/38/04-tally.go`, hanya dengan `add` dan `snapshot`. Pool-nya adalah pool dari
`exercises/38/06-worker-pool.go`, tetapi lebih sederhana: worker tidak mengirim hasil
kembali, dia memanggil `words.add`, dan mutex di dalam tally menjaga map tetap aman. Tanpa
channel hasil, tidak ada yang menunggu `main`, jadi `main` bisa mengirim dokumen-dokumennya
sendiri, menutup `jobs`, dan memanggil `wg.Wait()`.

Untuk lima teratas, ubah snapshot menjadi slice berisi baris-baris dan urutkan dengan
`slices.SortFunc`, seperti di Bab 28: hitungan yang lebih tinggi lebih dulu, dan untuk
hitungan yang sama `strings.Compare` menaruh kata-katanya dalam urutan abjad.

**Solusi yang dikerjakan.**

```go
// tally counts words. It is safe to use from many goroutines at once.
type tally struct {
	mu     sync.Mutex // mu protects counts
	counts map[string]int
}

func newTally() *tally {
	return &tally{counts: map[string]int{}}
}

func (t *tally) add(word string) {
	t.mu.Lock()
	defer t.mu.Unlock()

	t.counts[word] = t.counts[word] + 1
}

func (t *tally) snapshot() map[string]int {
	t.mu.Lock()
	defer t.mu.Unlock()

	return maps.Clone(t.counts)
}

func worker(documents <-chan string, words *tally) {
	for doc := range documents {
		for _, w := range strings.Fields(doc) {
			words.add(strings.ToLower(w))
		}
	}
}

// wordCount is one row of the result.
type wordCount struct {
	word  string
	count int
}

// mostFirst puts the higher count first, and equal counts in word order.
func mostFirst(a wordCount, b wordCount) int {
	if a.count != b.count {
		return b.count - a.count
	}
	return strings.Compare(a.word, b.word)
}
```

dan di `main`:

```go
words := newTally()
jobs := make(chan string)

var wg sync.WaitGroup
for range 3 {
	wg.Go(func() {
		worker(jobs, words)
	})
}

for _, doc := range documents {
	jobs <- doc
}
close(jobs)
wg.Wait()

rows := []wordCount{}
for w, n := range words.snapshot() {
	rows = append(rows, wordCount{word: w, count: n})
}
slices.SortFunc(rows, mostFirst)

for _, row := range rows[:5] {
	fmt.Printf("%-5s %d\n", row.word, row.count)
}
```

Output:

    the   7
    a     3
    cat   3
    dog   3
    on    3

`the` muncul tujuh kali setelah `The` diubah menjadi huruf kecil. Empat kata muncul tiga
kali, dan aturan pemecah serinya menaruh mereka dalam urutan abjad, jadi output-nya sama di
setiap kali jalan. `worker` menerima `*tally`, sebuah pointer, supaya ketiga worker
menambahkan ke tally yang sama.

**Kesalahan umum.**

- Memberi `worker` sebuah `tally`, bukan `*tally`. Setiap worker lalu mendapat salinan
  dengan mutex-nya sendiri. (Map yang tersalin tetap menunjuk ke data yang sama di
  bawahnya, jadi mutex-mutex itu tidak lagi melindunginya, dan program bisa crash dengan
  `concurrent map writes`.)
- Lupa `strings.ToLower`. `The` dan `the` lalu dihitung sebagai dua kata yang berbeda,
  `The 4` dan `the 3`.
- Mengurutkan hanya dengan `b.count - a.count`. Kata-kata dengan hitungan yang sama lalu
  keluar dalam urutan yang berbeda dari satu kali jalan ke kali berikutnya, karena map tidak
  punya urutan.
- Memotong `rows[:5]` padahal katanya mungkin kurang dari lima. Di sini aman, tetapi untuk
  teks apa pun, periksa `len(rows)` lebih dulu.

## Selesai?

Sekarang kamu bisa mengenali data race, melindungi data bersama dengan mutex di dalam
struct, dan membagi pekerjaan ke sejumlah worker yang tetap. Tinggal satu pertanyaan:
bagaimana menghentikan goroutine yang terlalu lama, atau ketika pengguna sudah tidak mau
menunggu? Bab berikutnya, **select dan timeout**, bersama Bab 39a sesudahnya, menjawabnya.
