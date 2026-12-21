# 14. Bekerja dengan teks

Bab 12 membahas apa yang disediakan Go secara langsung untuk string: menggabungkan
dengan `+`, panjang dengan `len`, indeks, dan memotong string. Bab ini menambahkan alat untuk
mengubah huruf besar-kecil, mengulang, mencari, dan mengganti, yang ada di package
**`strings`**. Bab ini juga membahas `fmt.Sprintf` dan penanda-penanda `fmt`, serta
package **`strconv`**, yang berpindah antara teks dan angka.

## Memakai package `strings`

Impor `strings` di samping `fmt`:

```go
import (
	"fmt"
	"strings"
)
```

Fungsi di dalamnya menerima string yang akan diolah sebagai argumen. Fungsi yang
menghasilkan teks mengembalikan string *baru*. Aslinya tidak pernah berubah, karena di Go string tidak
bisa diubah.

## Mengubah huruf besar dan kecil

`strings.ToUpper` dan `strings.ToLower` memberikan string baru dalam huruf besar atau
huruf kecil:

```go
name := "Keiko"
fmt.Println(strings.ToUpper(name)) // KEIKO
fmt.Println(strings.ToLower(name)) // keiko
fmt.Println(name)                  // Keiko  (still the original)
```

## Mengulang string

`strings.Repeat` mengulang string sebanyak yang diminta:

```go
fmt.Println(strings.Repeat("-", 20))
fmt.Println(strings.Repeat("ab", 3))
fmt.Println(strings.Repeat("=", 4) + " TITLE " + strings.Repeat("=", 4))
```

Output:

    --------------------
    ababab
    ==== TITLE ====

Ini alat yang tepat untuk menggambar border atau mengisi teks dengan spasi. Contoh-contoh
ini ada di `exercises/14/02-case-and-repeat.go`.

## Mencari dengan `Contains` dan `Index`

Cara paling sederhana untuk memeriksa apakah string berisi sesuatu adalah
`strings.Contains`, yang memberikan `true` atau `false`:

```go
fmt.Println(strings.Contains("hello world", "world")) // true
fmt.Println(strings.Contains("hello world", "z"))     // false
```

Karena hasilnya bool, fungsi ini cocok dipasangkan dengan `if`, yang diajarkan di
Bab 16. Untuk sekarang, cetak hasilnya.

Kalau kamu juga perlu tahu *di mana* kecocokannya, gunakan `strings.Index`. Fungsi ini
memberikan indeks kecocokan pertama, atau `-1` kalau tidak ada:

```go
fmt.Println(strings.Index("hello world", "world")) // 6
fmt.Println(strings.Index("hello world", "z"))     // -1
```

::: note
Untuk memeriksa keberadaan, gunakan `strings.Contains` — lebih jelas. Gunakan
`strings.Index` kalau kamu butuh nomor posisinya.
:::

## Mengganti dengan `ReplaceAll`

`strings.ReplaceAll(s, old, new)` memberikan string baru dengan **setiap** kemunculan
`old` diganti `new`:

```go
fmt.Println(strings.ReplaceAll("hello", "l", "L")) // heLLo
fmt.Println(strings.ReplaceAll("a-b-c", "-", " ")) // a b c
```

String aslinya tidak berubah. Kalau ingin menyimpan hasilnya, taruh di variabel:

```go
message := "meet me at noon"
dashed := strings.ReplaceAll(message, " ", "-")
fmt.Println(dashed) // meet-me-at-noon
```

Contoh mencari dan mengganti ini ada di `exercises/14/03-search-and-replace.go`.

`strings.Replace` melakukan hal yang sama tapi menerima jumlah sebagai argumen
keempat, yaitu batas penggantian. `strings.Replace("hello", "l", "L", 1)` memberikan
`heLlo`.

## Fungsi berguna lainnya

Package `strings` punya banyak fungsi. Beberapa yang akan sering kamu pakai:

| Fungsi                  | Kegunaannya                                 |
|-------------------------|---------------------------------------------|
| `strings.TrimSpace(s)`  | Menghapus spasi, tab, dan akhiran baris di awal dan akhir. |
| `strings.Fields(s)`     | Memisahkan berdasarkan spasi, tab, atau baris baru, menjadi daftar kata. |
| `strings.Split(s, sep)` | Memisahkan berdasarkan pemisah tertentu.    |
| `strings.HasPrefix(s, t)` | `true` kalau `s` diawali `t`.             |
| `strings.HasSuffix(s, t)` | `true` kalau `s` diakhiri `t`.            |

```go
padded := "  hello  "
fmt.Println(strings.TrimSpace(padded)) // hello

words := strings.Fields("one two three")
fmt.Println(words) // [one two three]

parts := strings.Split("a,b,c", ",")
fmt.Println(parts) // [a b c]
```

`strings.Fields` dan `strings.Split` mengembalikan daftar nilai, jenis nilai yang
disebut **slice**, dan dibahas di Bab 22. Nilai ini bukan string, dan tidak sama
dengan memotong string di Bab 12. Untuk sekarang, cetak saja.

## Memformat dengan `fmt.Printf` dan `fmt.Sprintf`

Kalau kamu perlu memasukkan angka atau teks ke tempat tertentu, `fmt.Printf` adalah
cara standarnya. Kamu sudah bertemu beberapa penandanya. Go menyebutnya **verb**:

| Verb    | Kegunaannya                     | Contoh output      |
|---------|---------------------------------|--------------------|
| `%s`    | string                          | `Keiko`            |
| `%d`    | bilangan bulat                  | `7`                |
| `%.2f`  | float64 dengan dua desimal      | `3.14`             |
| `%v`    | nilai apa pun, dalam bentuk biasanya | `Keiko` atau `7` |
| `%T`    | tipe nilainya                   | `float64`          |
| `%-10s` | string, diisi sampai lebar 10   | `Keiko     `       |
| `%5d`   | angka, diisi sampai lebar 5     | `    7`            |

```go
name := "Keiko"
level := 7
hp := 95
fmt.Printf("%s (Lv %d) HP %d\n", name, level, hp)
```

Output:

    Keiko (Lv 7) HP 95

**`fmt.Sprintf`** menerima argumen yang sama tapi tidak mencetak. Fungsi ini
memberimu string yang sudah jadi, untuk disimpan atau disambung (`S` berarti
"string"):

```go
name := "Keiko"
level := 7
line := fmt.Sprintf("%s is level %d", name, level)
fmt.Println(line) // Keiko is level 7
```

::: warn
Verb yang salah **bukan** error kompilasi, jadi program tetap berjalan dan mencetak
sesuatu yang aneh di tempat nilainya. `fmt.Printf("%d\n", "Keiko")` mencetak
`%!d(string=Keiko)`. Kalau kamu melihat `%!` di output, bandingkan verb-nya dengan
nilai-nilai sesudahnya.
:::

::: try-this
Buka `exercises/14/01-format.go`. Ubah `fmt.Printf` yang pertama supaya output-nya
menjadi `Keiko has 95 HP at level 7`.
:::

## Mengubah angka menjadi teks dan teks menjadi angka

Package `strconv` ("string conversion") berpindah di antara keduanya. `strconv.Itoa`
mengubah int menjadi string, sehingga kamu bisa memakai `+`:

```go
level := 7
fmt.Println("Level " + strconv.Itoa(level) + " complete") // Level 7 complete
```

`strconv.Atoi` melakukan sebaliknya, dan mengembalikan **dua** nilai: angkanya, dan
laporan apakah konversinya berhasil. Kamu sudah bertemu dua nilai dalam satu baris di
Bab 11. Bab 21a menjelaskan laporan itu, yang disebut error. Sampai saat itu, buang
laporannya dengan menulis `_`, yaitu **blank identifier**, di tempatnya. Berbeda dengan
variabel, `_` tidak pernah harus dipakai:

```go
n, _ := strconv.Atoi("42")
fmt.Println(n + 1) // 43
```

Untuk desimal, gunakan `strconv.ParseFloat`. Argument kedua, `64`, berarti kamu
menginginkan float64:

```go
x, _ := strconv.ParseFloat("3.14", 64)
fmt.Println(x * 2) // 6.28
```

Kalau teksnya tidak bisa menjadi angka, hasilnya `0`, tanpa crash:

```go
n, _ := strconv.Atoi("hello")
fmt.Println(n) // 0
```

Dengan membuang laporannya, programmu tidak bisa membedakan `0` ini dengan `0` yang
sungguhan. Untuk sekarang itu bisa diterima, dan Bab 21a memperbaikinya.

Kamu akan sering memakai konversi ini di bab berikutnya, saat program membaca input
keyboard. Apa pun yang diketik pengguna tiba sebagai string, meskipun yang diketik
adalah angka. Semua ini ada di `exercises/14/04-text-and-numbers.go`.

::: warn
`string(level)` terlihat seperti konversi yang benar, padahal bukan. Hasilnya adalah
karakter yang tersimpan di bawah angka itu, bukan digitnya. `strconv.Itoa` adalah yang
mengubah `7` menjadi `"7"`.
:::

## PR

File PR ada di `exercises/14/homework/`.

::: homework
### Soal 1 — Keras dan pelan

Buka `exercises/14/homework/01-loud-and-quiet.go`. Sebuah variabel starter menyimpan
sebuah nama. Cetak tiga kali: apa adanya, dalam huruf besar, lalu dalam huruf kecil.

### Soal 2 — Berisi

Buka `exercises/14/homework/02-contains.go`. Sebuah variabel menyimpan satu kalimat.
Gunakan `strings.Contains` untuk mencetak apakah kalimat itu berisi kata `go`, lalu
apakah berisi kata `cake`.

### Soal 3 — Sensor

Buka `exercises/14/homework/03-censor.go`. Sebuah variabel menyimpan pesan pendek, dan
variabel lain menyimpan kata terlarang. Ganti setiap salinan kata terlarang itu dengan
`*` sebanyak jumlah hurufnya, lalu cetak hasilnya. Buat bintangnya dengan
`strings.Repeat` dan `len`, supaya program tetap bekerja kalau kata terlarangnya kamu
ganti.

### Tantangan — Blok judul

Buka `exercises/14/homework/04-title-block.go`. Sebuah variabel menyimpan judul
(string apa pun yang kamu suka). Cetak blok seperti ini, dengan baris tanda hubung atas
dan bawah sama panjang dengan baris judul:

    ---------------
    -- INVENTORY --
    Inside text goes here
    -- INVENTORY --
    ---------------

Gunakan `strings.Repeat` dan `len` untuk menentukan ukuran border tanpa menghitung
manual. Mengubah judul harus mengubah panjang border secara otomatis.
:::

Buntu atau sudah selesai? Buka
[halaman solusi PR](14-working-with-text-solutions.html).
