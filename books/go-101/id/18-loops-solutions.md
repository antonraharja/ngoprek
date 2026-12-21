# 18. Loop — Solusi PR

File solusi `.go` ada di `exercises/18/homework/solutions/`.

## Soal 1 — Menghitung sampai 20

**Soal.** Cetak 1 sampai 20 dengan `for` yang hanya punya kondisi.

**Cara berpikir.** Bentuk ini butuh nilai awal sebelum loop, kondisi berhenti, dan
perubahan di dalam isi loop. Mulai dari 1, berhenti setelah 20, tambah 1 setiap
putaran.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	i := 1
	for i <= 20 {
		fmt.Println(i)
		i++
	}
}
```

**Kesalahan umum.**

- Lupa `i++`. Kondisinya tetap benar selamanya, jadi loop tidak pernah berakhir.
  Tekan **Ctrl + C** untuk menghentikannya.
- Memakai `i < 20`, lalu kehilangan 20. `<=` menyertakan titik akhirnya.

## Soal 2 — Tabel perkalian apa saja

**Soal.** Baca sebuah angka, lalu cetak tabelnya dari `n * 1` sampai `n * 12`.

**Cara berpikir.** Dua pekerjaan, berurutan. Pertama, baca angkanya sekali, dengan baris
pembacaan dari Bab 15. Lalu loop: `for` tiga bagian dari 1 sampai 12, dengan setiap
putaran mencetak satu baris dari `n`, `i`, dan `n*i`. Pembacaan ada sebelum loop, karena
tabelnya hanya butuh satu angka.

**Solusi yang dikerjakan.**

```go
package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Print("Which table? ")
	text, _ := reader.ReadString('\n')
	n, _ := strconv.Atoi(strings.TrimSpace(text))

	for i := 1; i <= 12; i++ {
		fmt.Printf("%d * %d = %d\n", n, i, n*i)
	}
}
```

Run ini mengetik `9`.

Input:

```text
9
```

Output:

    Which table? 9
    9 * 1 = 9
    9 * 2 = 18
    9 * 3 = 27
    9 * 4 = 36
    9 * 5 = 45
    9 * 6 = 54
    9 * 7 = 63
    9 * 8 = 72
    9 * 9 = 81
    9 * 10 = 90
    9 * 11 = 99
    9 * 12 = 108

**Kesalahan umum.**

- Menaruh pembacaan di dalam loop. Program lalu meminta angka dua belas kali, sekali untuk
  setiap baris.
- Menulis `i < 12`. Itu berhenti di 11 dan kehilangan baris terakhir.
- Mencetak `7` sebagai ganti `n`. Tabelnya lalu selalu tabel 7, apa pun yang diketik
  pengguna.

## Soal 3 — Berhenti di ambang batas

**Soal.** Tambahkan 1, 2, 3, ... ke sebuah total. Berhenti begitu melebihi 100. Cetak
penghitung dan totalnya.

**Cara berpikir.** Dua variabel: penghitung yang naik 1 setiap putaran, dan total yang
naik sebesar penghitung. Pemeriksaan keluar, `total > 100`, masuk ke dalam sebagai `if`
dengan `break`, yang cocok dengan `for` kosong. Kedua variabel dideklarasikan sebelum
loop, karena baris terakhir mencetaknya sesudah loop.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	i := 1
	total := 0

	for {
		total += i
		if total > 100 {
			break
		}
		i++
	}

	fmt.Printf("Stopped at i = %d with total = %d\n", i, total)
}
```

Jumlah `1+2+...+14 = 105` adalah total pertama di atas 100.

Output:

    Stopped at i = 14 with total = 105

**Kesalahan umum.**

- Menulis `i++` *sebelum* menambah ke `total`. Itu menambahkan `i` *berikutnya*, bukan
  yang sekarang. Urutkan dengan sengaja.
- Menaruh `break` setelah `i++`. Maka `i` yang tercetak adalah `15`, satu lebih besar
  dari `14` yang membuat total melewati 100, padahal soalnya meminta `14`.
- Menulis `for i := 1; ; i++` lalu mencetak `i` setelah loop. Variabel yang
  dideklarasikan di baris `for` tidak ada setelah loop, dan Go berhenti dengan
  `undefined: i`.

## Tantangan — Jumlah 1..N

**Soal.** Baca `n`, jumlahkan 1..n dengan loop `for`, bandingkan dengan rumus `n *
(n + 1) / 2`.

**Cara berpikir.** Loop `for` dari 1 sampai dan termasuk `n` menambahkan setiap
penghitung ke total. Rumus untuk `n` bilangan bulat positif pertama adalah `n * (n + 1) /
2`. Cetak keduanya, pastikan cocok.

**Solusi yang dikerjakan.**

```go
package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Print("Enter a positive whole number n: ")
	text, _ := reader.ReadString('\n')
	n, _ := strconv.Atoi(strings.TrimSpace(text))

	total := 0
	for i := 1; i <= n; i++ {
		total += i
	}

	fmt.Printf("Sum from 1 to %d is %d\n", n, total)
	fmt.Println("Formula gives", n*(n+1)/2)
}
```

Run ini mengetik `10`.

Input:

```text
10
```

Output:

    Enter a positive whole number n: 10
    Sum from 1 to 10 is 55
    Formula gives 55

Kedua angka adalah int, jadi `/` adalah pembagian bilangan bulat. Di sini itu aman, karena
`n * (n + 1)` selalu genap. Mengetik teks memberikan `0`, seperti peringatan Bab 15, dan
loop-nya sama sekali tidak berjalan.

Input:

```text
abc
```

Output:

    Enter a positive whole number n: abc
    Sum from 1 to 0 is 0
    Formula gives 0

**Kesalahan umum.**

- Menulis `i < n`. Itu berhenti di `n - 1` dan memberikan jawaban yang salah. Pakai `i <=
  n` untuk menyertakan `n`.
- Lupa mengisi `total` dengan `0` sebelum loop. Mendeklarasikannya di dalam
  loop juga salah, karena ia mulai lagi dari `0` setiap putaran dan tidak ada
  setelahnya.
- Menulis rumus tanpa tanda kurung. Urutan operasi itu penting, dan `1/2` bernilai `0`
  pada pembagian bilangan bulat:

```go
n := 10
fmt.Println(n*n + 1/2) // 100
```

## Selesai?

Sekarang kamu bisa mengulang pekerjaan dengan setiap bentuk `for`. Berikutnya,
**Nested loop** menyusun loop untuk membuat kisi, dan **Pola loop**
menamai pekerjaan yang paling sering dilakukan loop. Lalu mini-proyek Bagian 4,
[Game Tebak Angka](project-03-number-guess.html) dan
[Batu-Gunting-Kertas](project-rock-paper-scissors.html), menggabungkan keputusan dan
pengulangan.
