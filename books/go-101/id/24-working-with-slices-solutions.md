# 24. Bekerja dengan slice — Solusi PR

File solusi `.go` ada di `exercises/24/homework/solutions/`.

## Soal 1 — Daftar belanja

**Soal.** Cetak slice berisi nama dalam satu baris yang dipisahkan koma.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"strings"
)

func main() {
	items := []string{"milk", "bread", "eggs", "apples"}
	fmt.Println(strings.Join(items, ", "))
}
```

Output:

    milk, bread, eggs, apples

**Kesalahan umum.**

- Menyusun barisnya dengan tangan memakai perulangan dan `+=`. Itu berjalan, tetapi
  `strings.Join` adalah alat satu baris untuk ini, dan tidak menaruh pemisah setelah item
  terakhir.
- Membalik urutan argumen, seperti `strings.Join(", ", items)`. Slice ditulis lebih dulu.
  Go berhenti dengan
  `cannot use ", " (untyped string constant) as []string value in argument to strings.Join`.

## Soal 2 — Tinggi ke rendah

**Soal.** Urutkan angka dari tertinggi ke terendah, lalu cetak.

**Cara berpikir.** `slices.Sort`, lalu `slices.Reverse`. `strings.Join` butuh string, jadi
ubah setiap angka menjadi teks di dalam perulangan.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"slices"
	"strconv"
	"strings"
)

func main() {
	nums := []int{30, 12, 7, 24}
	slices.Sort(nums)
	slices.Reverse(nums)

	parts := []string{}
	for _, n := range nums {
		parts = append(parts, strconv.Itoa(n))
	}

	fmt.Println(strings.Join(parts, " "))
}
```

Output:

    30 24 12 7

**Kesalahan umum.**

- Hanya memanggil `slices.Sort`, yang memberikan urutan dari terendah ke tertinggi.
- Memberikan `[]int` ke `strings.Join`. Go berhenti dengan
  `cannot use nums (variable of type []int) as []string value in argument to strings.Join`.

## Soal 3 — Papan peringkat

**Soal.** Urutkan nama menurut abjad dan cetak daftar bernomor.

**Cara berpikir.** `slices.Sort` mengurutkan teks menurut abjad. Lalu telusuri slice
dengan `range`, dan cetak posisi ditambah 1, serta namanya.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"slices"
)

func main() {
	players := []string{"Ben", "Ada", "Cara", "Dan"}
	slices.Sort(players)

	for i, name := range players {
		fmt.Printf("%d. %s\n", i+1, name)
	}
}
```

Output:

    1. Ada
    2. Ben
    3. Cara
    4. Dan

## Tantangan — Tiga teratas

**Soal.** Urutkan dari tertinggi dan cetak tiga teratas.

**Cara berpikir.** Urutkan, balik, lalu ulangi tiga yang pertama saja dengan `scores[:3]`,
dan ubah masing-masing menjadi teks.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"slices"
	"strconv"
	"strings"
)

func main() {
	scores := []int{30, 12, 45, 7, 24, 50}
	slices.Sort(scores)
	slices.Reverse(scores)

	parts := []string{}
	for _, score := range scores[:3] {
		parts = append(parts, strconv.Itoa(score))
	}

	fmt.Println(strings.Join(parts, " "))
}
```

Output:

    50 45 30

**Kesalahan umum.**

- Mencetak ketiga angka yang digabung dengan `+` tanpa spasi, yang menghasilkan `504530`.
  Pakai `strings.Join` dengan `" "`.
- Mengira selalu ada setidaknya tiga skor. Pada slice yang hanya berisi dua, `scores[:3]`
  bisa crash dengan
  `panic: runtime error: slice bounds out of range [:3] with capacity 2`. Data sungguhan
  bisa saja pendek, jadi periksa `len(scores)` lebih dulu kalau kamu tidak yakin.

## Selesai?

Sekarang kamu punya alat slice Go yang paling berguna: `slices.Sort`, `slices.Reverse`,
`slices.Index`, `slices.Contains`, `strings.Join`, dan `copy`, ditambah menghapus item
dengan pemotongan dan membuat slice baru dengan perulangan. Bab terakhir Bagian 5,
**Package dan modul**, menunjukkan cara memecah program ke beberapa file.
