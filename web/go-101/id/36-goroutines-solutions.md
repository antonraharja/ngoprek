# 36. Goroutine — Solusi PR

File solusi `.go` ada di `exercises/36/homework/solutions/`. Jalankan masing-masing dari
folder `Go`-mu. Output program dengan goroutine adalah salah satu kemungkinan jalannya
program. Output-mu mungkin datang dalam urutan yang berbeda.

## Soal 1 — Tiga penyapa

**Soal.** Tiga goroutine, masing-masing menyapa dengan nomornya sendiri, dan satu baris
terakhir setelah ketiganya selesai.

**Cara berpikir.** Tiga pekerjaan yang sama dengan nomor yang berbeda adalah sebuah
loop. Di dalam loop, `wg.Go` memulai setiap pemanggilan di goroutine-nya
sendiri. `sayHello` menerima sebuah nomor, jadi bungkus pemanggilannya dalam function
literal. Setelah loop, `wg.Wait()` menahan `main` sampai ketiganya selesai, dan baru
setelah itu baris terakhir tercetak.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"sync"
)

func sayHello(n int) {
	fmt.Println("Hello from goroutine", n)
}

func main() {
	var wg sync.WaitGroup
	for n := 1; n <= 3; n++ {
		wg.Go(func() {
			sayHello(n)
		})
	}
	wg.Wait()
	fmt.Println("All greeters finished")
}
```

Salah satu kemungkinan hasil jalannya.

Output:

    Hello from goroutine 3
    Hello from goroutine 1
    Hello from goroutine 2
    All greeters finished

Ketiga sapaan datang dalam urutan apa pun. `All greeters finished` selalu terakhir.

**Kesalahan umum.**

- Menulis `wg.Go(sayHello(n))`. Itu *memanggil* `sayHello` saat itu juga, di `main`, dan
  memberikan hasilnya ke `wg.Go`. Karena `sayHello` tidak mengembalikan apa-apa, Go berhenti
  dengan `sayHello(n) (no value) used as value`. Berikan sebuah fungsi, bukan pemanggilan.
- Menaruh `wg.Wait()` di dalam loop. Maka `main` menunggu setiap goroutine sebelum
  memulai yang berikutnya, dan tidak ada yang berjalan pada waktu yang sama.

## Soal 2 — Tunggu mereka

**Soal.** `main` harus menunggu tiga goroutine yang sudah dimulainya.

**Cara berpikir.** Ketiga baris `go` memulai pekerjaannya tetapi tidak menyisakan cara
untuk menunggunya. Ganti setiap `go report(...)` dengan `wg.Go(func() { report(...) })`,
dan panggil `wg.Wait()` sebelum baris terakhir. Function literal sependek ini boleh ditulis
dalam satu baris.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"sync"
	"time"
)

func report(room string) {
	time.Sleep(200 * time.Millisecond)
	fmt.Println(room, "is clean")
}

func main() {
	var wg sync.WaitGroup
	wg.Go(func() { report("Kitchen") })
	wg.Go(func() { report("Bedroom") })
	wg.Go(func() { report("Bathroom") })
	wg.Wait()

	fmt.Println("All reports in")
}
```

Salah satu kemungkinan hasil jalannya.

Output:

    Bathroom is clean
    Kitchen is clean
    Bedroom is clean
    All reports in

**Kesalahan umum.**

- Mempertahankan `go` dan menambahkan `wg.Go` juga: `wg.Go(func() { go report("Kitchen") })`.
  Function literal itu memulai goroutine *lain* dan langsung selesai, jadi hitungannya
  turun ke nol sebelum laporannya selesai. `wg.Go` sudah memulai goroutine-nya.
- Memakai `time.Sleep(300 * time.Millisecond)` di `main`. Di sini kebetulan cukup lama,
  tetapi kalau sebuah laporan butuh waktu lebih lama, laporan itu akan hilang.

## Soal 3 — Sarapan

**Soal.** Tiga pekerjaan yang memakan waktu 0,5, 0,4, dan 0,3 detik seharusnya memakan
waktu sekitar 0,5 detik bersama-sama.

**Cara berpikir.** Pekerjaan-pekerjaan itu tidak saling bergantung: telur tidak membutuhkan
air. Jadi masing-masing bisa berjalan di goroutine-nya sendiri. Pengukur waktu dimulai
sebelum pekerjaan pertama dan berhenti setelah `wg.Wait()`, jadi dia mengukur seluruh
sarapan. Totalnya adalah waktu pekerjaan yang paling lambat, karena yang lain selesai
selagi pekerjaan itu masih berlangsung.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"sync"
	"time"
)

// cook pretends to do a kitchen job that takes the given time.
func cook(job string, d time.Duration) {
	time.Sleep(d)
	fmt.Println("Finished:", job)
}

func main() {
	start := time.Now()

	var wg sync.WaitGroup
	wg.Go(func() { cook("boil the water", 500*time.Millisecond) })
	wg.Go(func() { cook("fry the egg", 400*time.Millisecond) })
	wg.Go(func() { cook("toast the bread", 300*time.Millisecond) })
	wg.Wait()

	fmt.Println("Breakfast took", time.Since(start).Round(100*time.Millisecond))
}
```

Output:

    Finished: toast the bread
    Finished: fry the egg
    Finished: boil the water
    Breakfast took 500ms

Di sini urutannya sama di hampir setiap kali jalan, karena waktu pekerjaan-pekerjaannya
jelas berbeda. Pekerjaan yang paling singkat selesai lebih dulu.

**Kesalahan umum.**

- Mencetak waktunya sebelum `wg.Wait()`. Goroutine-goroutine itu baru saja dimulai, dan
  program melaporkan `Breakfast took 0s`.

## Tantangan — Penghitung baris

**Soal.** Hitung baris dari beberapa file sekaligus, dan cetak jawabannya dalam urutan
semula.

**Cara berpikir.** Ini pola "satu slot untuk masing-masing" dari bab tadi. Buat slice
`results` dengan satu `result` per file **sebelum** memulai goroutine mana pun. Goroutine
untuk file `i` hanya menulis `results[i]`, jadi tidak ada dua goroutine yang menyentuh
elemen yang sama. Sebuah file bisa gagal, jadi setiap slot menyimpan hitungan *dan*
error-nya. Setelah `wg.Wait()`, setiap slot sudah terisi, dan loop biasa
mencetaknya berurutan dan menjumlahkan totalnya.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"os"
	"strings"
	"sync"
)

// countLines returns how many lines the file has.
func countLines(path string) (int, error) {
	data, err := os.ReadFile(path)
	if err != nil {
		return 0, err
	}
	return strings.Count(string(data), "\n"), nil
}

// result holds the answer for one file.
type result struct {
	lines int
	err   error
}

func main() {
	files := []string{
		"exercises/36/01-one-after-another.go",
		"exercises/36/04-waitgroup.go",
		"exercises/36/07-one-slot-each.go",
		"exercises/36/missing.go",
	}

	results := make([]result, len(files))

	var wg sync.WaitGroup
	for i, path := range files {
		wg.Go(func() {
			n, err := countLines(path)
			results[i] = result{lines: n, err: err}
		})
	}
	wg.Wait()

	total := 0
	for i, path := range files {
		r := results[i]
		if r.err != nil {
			fmt.Printf("%s: %v\n", path, r.err)
			continue
		}
		fmt.Printf("%s: %d lines\n", path, r.lines)
		total += r.lines
	}
	fmt.Println("Total:", total, "lines")
}
```

Output:

    exercises/36/01-one-after-another.go: 26 lines
    exercises/36/04-waitgroup.go: 33 lines
    exercises/36/07-one-slot-each.go: 36 lines
    exercises/36/missing.go: open exercises/36/missing.go: The system cannot find the file specified.
    Total: 95 lines

Di Ubuntu, baris untuk file yang hilang diakhiri dengan `no such file or directory`. Hitungan itu untuk file-file sebagaimana adanya di buku. Kalau kamu mengubah sebuah file
saat mengerjakan "Try this", hitunganmu untuk file itu akan berbeda. Output-nya dalam
urutan yang sama di setiap kali jalan, meskipun goroutine-goroutine itu selesai dalam
urutan apa pun.

**Kesalahan umum.**

- Mencetak di dalam goroutine. Ini berjalan, tetapi baris-barisnya keluar dalam urutan yang
  berbeda setiap kali, dan totalnya harus dijumlahkan di suatu tempat bersama. Jaga
  pekerjaan goroutine tetap kecil: hitung, simpan di slotnya, selesai.
- Menambah `total` di dalam goroutine dengan `total += n`. Beberapa goroutine lalu mengubah
  variabel yang sama, dan totalnya bisa salah. Bab 38 menunjukkan alasannya.
- Menghentikan seluruh program pada error pertama. Satu file yang tidak ada tidak boleh
  menyembunyikan hitungan file-file lainnya.

## Selesai?

Kamu bisa memulai goroutine, menunggunya, dan mengumpulkan jawabannya di slot. Bab
berikutnya, **Channel**, membuat goroutine bisa saling mengirim nilai selagi berjalan.
