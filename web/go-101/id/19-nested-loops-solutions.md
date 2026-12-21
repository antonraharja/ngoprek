# 19. Nested loop — Solusi PR

File solusi `.go` ada di `exercises/19/homework/solutions/`.

## Soal 1 — Persegi panjang dari tanda pagar

**Soal.** Blok `#` selebar 5 dan setinggi 3.

**Cara berpikir.** Loop luar = baris (3). Loop dalam = kolom (5): bangun satu
baris berisi lima `#`, lalu cetak.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	for row := 1; row <= 3; row++ {
		line := ""
		for col := 1; col <= 5; col++ {
			line += "#"
		}
		fmt.Println(line)
	}
}
```

Output:

    #####
    #####
    #####

## Soal 2 — Pasangan koordinat

**Soal.** Cetak setiap `(x, y)` untuk x dan y dari 1 sampai 3.

**Cara berpikir.** Untuk setiap `x`, telusuri setiap `y`. Isi loop mencetak satu
pasangan per baris, jadi soal ini tidak butuh pembangunan string.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	for x := 1; x <= 3; x++ {
		for y := 1; y <= 3; y++ {
			fmt.Printf("(%d, %d)\n", x, y)
		}
	}
}
```

Output:

    (1, 1)
    (1, 2)
    (1, 3)
    (2, 1)
    (2, 2)
    (2, 3)
    (3, 1)
    (3, 2)
    (3, 3)

**Kesalahan umum.**

- Memakai `x` untuk kedua loop. `x` di dalam menyembunyikan `x` di luar, jadi
  pasangannya menjadi `(1, 1)`, `(2, 2)`, `(3, 3)`, sebanyak tiga kali. Setiap loop
  butuh namanya sendiri.

## Soal 3 — Setengah tabel perkalian

**Soal.** Kisi perkalian 5×5, hanya pada diagonal dan di bawahnya.

**Cara berpikir.** Mulai dari kisi di bab ini: loop luar menangani baris, dan loop dalam
membangun satu baris sebagai string. Lalu lihat panjang setiap baris. Baris 1 berisi satu
angka dan baris 5 berisi lima, jadi baris `row` berisi `row` angka. Itulah trik segitiga
dari bab ini: loop dalam berhenti di `row`, bukan di 5.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"strconv"
)

func main() {
	for row := 1; row <= 5; row++ {
		line := ""
		for col := 1; col <= row; col++ {
			line += strconv.Itoa(row*col) + "\t"
		}
		fmt.Println(line)
	}
}
```

Output:

    1
    2       4
    3       6       9
    4       8       12      16
    5       10      15      20      25

**Kesalahan umum.**

- Tetap memakai `col <= 5` di loop dalam. Itu mencetak kisi lengkap.
- Menulis `col < row`. Baris 1 lalu tidak berisi angka sama sekali, dan setiap baris
  kehilangan angka terakhirnya, yaitu angka di diagonal.
- Menulis `line += row * col`. String dan int tidak bisa digabungkan, jadi Go berhenti
  dengan error `mismatched types`. Konversi dengan `strconv.Itoa`.

## Tantangan — Segitiga rata kanan

**Soal.** Segitiga 6 baris dengan baris `n` berisi `n` bintang, berjajar rata di kanan.

**Cara berpikir.** Setiap baris terdiri dari dua bagian yang digabung: beberapa spasi, lalu
beberapa bintang. Hitung dulu di kertas. Baris 1 berisi 5 spasi dan 1 bintang, baris 2
berisi 4 dan 2, baris 6 berisi 0 dan 6. Jumlah spasi dan bintang selalu 6, jadi baris
`row` berisi `6 - row` spasi. Di dalam loop luar, pakai dua loop dalam berurutan: yang
pertama menambahkan spasi ke `line`, yang kedua menambahkan bintang. Menyimpan tingginya
di variabel berarti angka `6` cukup ditulis sekali.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	height := 6

	for row := 1; row <= height; row++ {
		line := ""
		for space := 1; space <= height-row; space++ {
			line += " "
		}
		for star := 1; star <= row; star++ {
			line += "*"
		}
		fmt.Println(line)
	}
}
```

Output:

         *
        **
       ***
      ****
     *****
    ******

Ganti `height` menjadi `3` dan segitiganya ikut mengecil, tetap rata di kanan.

**Kesalahan umum.**

- Menaruh loop spasi *di dalam* loop bintang. Loop itu lalu berjalan sekali untuk setiap
  bintang, dan barisnya keluar dengan spasi di antara bintang.
- Memulai spasi dari `row`, bukan `height - row`. Spasinya lalu bertambah seiring
  bintangnya, dan tepi kanannya tidak lurus.
- Lupa bahwa spasi sebelum bintang adalah karakter sungguhan. Baris `"*"` tanpa spasi
  selalu rata di kiri.

## Selesai?

Kamu bisa membuat kisi dan bentuk dari loop di dalam loop. Bab terakhir Bagian
4, **Pola loop**, menamai pekerjaan yang paling sering dilakukan loop:
menjumlahkan, menghitung, mencari, menandai, dan membaca input sampai benar.
