# 11. Variabel dan tipe — Solusi PR

File solusi `.go` ada di `exercises/11/homework/solutions/`.
Penjelasan di bawah menguraikan cara berpikirnya.

## Soal 1 — Data pemain

**Soal.** Deklarasikan empat variabel dengan tipe yang benar dan cetak
masing-masing dengan label.

**Cara berpikir.** Empat deklarasi, empat baris cetak. Cocokkan tipe dengan nilainya:
string untuk `name`, bilangan bulat untuk `level` dan `hitPoints`, bool untuk
`alive`. Setiap label adalah string biasa, diberikan sebagai argumen pertama ke
`fmt.Println`.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	name := "Keiko"
	level := 7
	hitPoints := 95
	alive := true

	fmt.Println("Name:", name)
	fmt.Println("Level:", level)
	fmt.Println("Hit points:", hitPoints)
	fmt.Println("Alive:", alive)
}
```

Output:

    Name: Keiko
    Level: 7
    Hit points: 95
    Alive: true

`fmt.Println` mencetak bool `true` sebagai teks `true`, jadi tidak perlu langkah
tambahan.

Bentuk `fmt.Printf` juga bisa dipakai:

```go
alive := true
fmt.Printf("Alive: %v\n", alive)
```

**Kesalahan umum.**

- Memberi tanda kutip pada `true` atau `false`. Output-nya terlihat sama, tapi
  `"true"` sekarang string, bukan bool, sehingga tidak bisa dipakai nanti di tempat
  yang membutuhkan bool.
- Menulis `True` atau `False` dengan huruf kapital. Go berhenti dengan
  `undefined: True` karena `True` bukan nama yang dikenalnya.

## Soal 2 — Pemeriksa tipe

**Soal.** Cetak tipe dari lima nilai dengan `%T`.

**Cara berpikir.** Lima panggilan `fmt.Printf`, masing-masing dengan `"%T\n"` dan
satu nilai; tidak perlu variabel.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	fmt.Printf("%T\n", "world")
	fmt.Printf("%T\n", 42)
	fmt.Printf("%T\n", 3.14)
	fmt.Printf("%T\n", false)
	fmt.Printf("%T\n", 7.0)
}
```

Output:

    string
    int
    float64
    bool
    float64

`7.0` adalah `float64` meskipun nilainya bulat, karena ditulis dengan titik desimal.

**Kesalahan umum.**

- Lupa `\n`. `fmt.Printf` tidak menambahkan baris baru, jadi kata-katanya menyambung
  menjadi `stringintfloat64boolfloat64`.
- Memakai `%t`, bukan `%T`. Huruf kapital juga berpengaruh di sini. `%t` adalah
  penanda lain, untuk mencetak bool.

## Soal 3 — Ganti nama dan ubah nilai

**Soal.** Ganti nama tiga variabel yang namanya buruk, cetak, ubah nilainya, cetak
lagi.

**Cara berpikir.** Soal ini tentang membaca kode. Nilai di starter memberi petunjuk
arti setiap variabel: `a := "Sword of Light"` adalah nama barang, jadi ganti namanya
menjadi `itemName`. Lalu ubah nilainya dengan `=` dan cetak.

**Solusi yang dikerjakan.** Dari baris-baris starter ini:

```go
a := "Sword of Light"
b := 12
c := true
fmt.Println("TODO: replace this line", a, b, c)
```

Satu penulisan ulang yang masuk akal:

```go
package main

import "fmt"

func main() {
	itemName := "Sword of Light"
	itemLevel := 12
	isEquipped := true

	fmt.Println("Before:", itemName, itemLevel, isEquipped)

	itemName = "Shield of Ages"
	itemLevel = 5
	isEquipped = false

	fmt.Println("After: ", itemName, itemLevel, isEquipped)
}
```

Output:

    Before: Sword of Light 12 true
    After:  Shield of Ages 5 false

**Kesalahan umum.**

- Memakai `:=` untuk nilai putaran kedua. Namanya sudah ada, jadi Go berhenti dengan
  `no new variables on left side of :=`.
- Mengubah variabel ke nilai bertipe lain, seperti `itemLevel = "five"`. Tipenya
  sudah ditetapkan saat dideklarasikan.
- Menamai variabel dengan kata kunci seperti `type` atau `range`. Go berhenti dengan
  `syntax error`, karena kata-kata itu punya arti khusus.

## Tantangan — Misteri nilai nol

**Soal.** Deklarasikan string tanpa nilai, lihat nilai dan tipenya, lalu beri nilai
dan lihat lagi.

**Cara berpikir.** Deklarasikan dengan `var treasure string`. `:=` tidak bisa
melakukannya, karena `:=` butuh nilai. Cetak dengan penanda `%s` dan `%T`, tulis
`treasure = "Gold Coin"`, lalu cetak lagi. Kurung siku adalah bagian dari teks yang
kamu cetak, dan membuat string kosong terlihat.

**Solusi yang dikerjakan.**

```go
// A zero value is what a Go variable holds when you declare it without
// giving it a value. Every type has one: 0 for numbers, false for bool,
// and the empty string for string. So a variable always holds a real value
// of its type. The type stays the same for the whole program.

package main

import "fmt"

func main() {
	var treasure string
	fmt.Printf("Before assignment: [%s] %T\n", treasure, treasure)

	treasure = "Gold Coin"
	fmt.Printf("After assignment:  [%s] %T\n", treasure, treasure)
}
```

Output:

    Before assignment: [] string
    After assignment:  [Gold Coin] string

Nilainya berubah, dan tipenya tidak.

**Kesalahan umum.**

- Mengira nilai nol dari int tidak mencetak apa-apa. Nilai nol adalah angka
  sungguhan, jadi `var score int` mencetak `0`.
- Mengira string kosong berarti "tidak ada nilai". `""` adalah string sungguhan yang
  tidak berisi karakter. Bab 12 mengukurnya: panjangnya `0`.

## Selesai?

Berikutnya — **String** — menggali tipe yang paling sering kamu pakai. Lalu angka,
bekerja dengan teks, input dari keyboard, dan mini-proyek Bagian 3.
