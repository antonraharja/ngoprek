# 09. Perintah cetak — Solusi PR

File solusi `.go` ada di `exercises/09/homework/solutions/`.

## Soal 1 — Baris stat

**Soal.** Cetak tiga nilai dalam satu baris, dipisahkan koma.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	fmt.Println("Keiko", 7, 95)
}
```

Ada spasi di antara nilai.

Output:

    Keiko 7 95

**Kesalahan umum.**

- Memberi tanda kutip pada angka. `7` dan `"7"` terlihat serupa tapi berbeda
  tipe; soalnya menginginkan angka.

## Soal 2 — Baris yang rapi

**Soal.** Buat satu kalimat yang tepat dengan `fmt.Printf`.

**Cara berpikir.** Taruh penanda `%s` dan `%d` di posisi yang tepat, dengan teks
di sekitarnya (spasi, kata-kata) sebagai karakter literal di dalam string. Lalu
tuliskan nilainya dalam urutan yang sama dengan penandanya.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	fmt.Printf("%s has %d HP at level %d\n", "Keiko", 95, 7)
}
```

Output:

    Keiko has 95 HP at level 7

**Kesalahan umum.**

- Lupa spasi di sekitar kata-kata, menghasilkan `Keikohas95HPatlevel7`. Spasi di
  antara penanda adalah bagian dari string — taruh tepat di tempat yang kamu inginkan.
- Lupa `\n`. Barisnya tercetak, tapi apa pun yang muncul berikutnya di terminal
  menempel di ujungnya.
- Memakai penanda yang salah. `%d` butuh bilangan bulat. Go tetap mengompilasi
  `fmt.Printf("%d\n", "Keiko")`, dan hasil cetaknya `%!d(string=Keiko)`.

## Soal 3 — Berikan jarak

**Soal.** Tiga baris, satu baris kosong di antara masing-masing, lima panggilan
`fmt.Println`.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	fmt.Println("Line one")
	fmt.Println()
	fmt.Println("Line two")
	fmt.Println()
	fmt.Println("Line three")
}
```

**Kesalahan umum.**

- Menulis `fmt.Println(" ")` (sebuah spasi) bukan `fmt.Println()` (tidak ada apa-apa).
  Keduanya terlihat kosong, tapi `fmt.Println()` dengan jelas berkata "baris kosong".

## Tantangan — Kwitansi

**Soal.** Cetak kwitansi kecil: baris-baris item, satu baris kosong, lalu total.

**Solusi yang dikerjakan.**

```go
package main

import "fmt"

func main() {
	fmt.Printf("%s: %d\n", "apple", 3)
	fmt.Printf("%s: %d\n", "bread", 2)
	fmt.Printf("%s: %d\n", "milk", 4)
	fmt.Println()
	fmt.Printf("Total: %d\n", 3+2+4)
}
```

Output:

    apple: 3
    bread: 2
    milk: 4

    Total: 9

**Kesalahan umum.**

- Mengetik total sebagai angka `9` secara langsung, bukan menghitungnya. Total yang
  dihitung menunjukkan apa yang dijumlahkan, dan tetap benar saat penjumlahannya kamu
  ubah; yang diketik tidak.

## Selesai?

Kamu sekarang bisa menampilkan nilai persis seperti yang kamu inginkan. Bab terakhir
di bagian ini — **Membaca pesan error** — membahas teks yang dicetak Go saat ada
yang rusak.
