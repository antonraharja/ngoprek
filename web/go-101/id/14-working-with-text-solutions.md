# 14. Bekerja dengan teks — Solusi PR

File solusi `.go` ada di `exercises/14/homework/solutions/`.

## Soal 1 — Keras dan pelan

**Soal.** Cetak nama tiga kali: asli, huruf besar, huruf kecil.

**Cara berpikir.** Kamu butuh dua fungsi dari `strings`: `ToUpper` dan `ToLower`.
Keduanya tidak mengubah variabel aslinya, jadi ketiga baris cetak memakai `name` yang
sama.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"strings"
)

func main() {
	name := "Keiko"

	fmt.Println(name)
	fmt.Println(strings.ToUpper(name))
	fmt.Println(strings.ToLower(name))
}
```

Output:

    Keiko
    KEIKO
    keiko

**Kesalahan umum.**

- Menulis `name = strings.ToUpper(name)` di antara baris cetak. Itu menimpa nilai
  aslinya, jadi baris cetak sesudahnya memakai teks yang sudah berubah, bukan
  `"Keiko"`. Biarkan aslinya dan ubah hanya di dalam setiap panggilan cetak.
- Memanggil `strings.ToUpper(name)` di baris tersendiri. Kodenya bisa dikompilasi, tapi
  string barunya terbuang.

## Soal 2 — Berisi

**Soal.** Cetak apakah sebuah kalimat berisi `go`, dan apakah berisi `cake`.

**Cara berpikir.** `strings.Contains` memberikan `true` kalau potongan teksnya
ditemukan. `fmt.Println` bisa mencetak bool secara langsung.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"strings"
)

func main() {
	sentence := "i am learning go this year"

	fmt.Println(strings.Contains(sentence, "go"))
	fmt.Println(strings.Contains(sentence, "cake"))
}
```

Output:

    true
    false

Bab 16 memakai bool seperti ini untuk memilih apa yang dilakukan program berikutnya.

**Kesalahan umum.**

- Menukar argumen. `strings.Contains("go", sentence)` bertanya apakah `"go"` berisi
  seluruh kalimat, dan jawabannya `false`. String yang dicari isinya ditulis lebih dulu.
- Mengira fungsi ini mencari kata utuh. `strings.Contains("dragon", "go")` hasilnya
  `true`, karena huruf-huruf itu ada di dalam katanya.

## Soal 3 — Sensor

**Soal.** Ganti setiap salinan kata terlarang dengan satu `*` per huruf.

**Cara berpikir.** Dua langkah. Pertama, buat penggantinya: deretan `*` sepanjang kata
terlarang, yaitu `strings.Repeat("*", len(banned))`. Lalu tukar setiap salinan kata itu
dengan deretan tersebut memakai `strings.ReplaceAll`. Kedua fungsi mengembalikan string
baru, jadi simpan setiap hasilnya di variabel.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"strings"
)

func main() {
	message := "this level is darn hard and darn long"
	banned := "darn"

	stars := strings.Repeat("*", len(banned))
	censored := strings.ReplaceAll(message, banned, stars)
	fmt.Println(censored)
}
```

Output:

    this level is **** hard and **** long

Ganti `banned` menjadi `"hard"` dan output-nya menjadi
`this level is darn **** and darn long`, tanpa mengubah baris lain.

**Kesalahan umum.**

- Mengetik `"****"` sendiri. Itu bekerja untuk `darn`, tapi kata terlarang dengan
  panjang lain mendapat jumlah bintang yang salah.
- Menukar urutan argumen, seperti `strings.ReplaceAll(message, stars, banned)`. Itu
  mencari `****` di pesan, tidak menemukannya, dan mencetak pesan tanpa perubahan.
- Mengira `strings.ReplaceAll` mengubah `message`. String di Go tidak bisa diubah;
  fungsi ini memberikan string baru. Simpan hasilnya di variabel untuk memakainya.

## Tantangan — Blok judul

**Soal.** Cetak judul dengan border tanda hubung di atas dan di bawah. Panjang border
dihitung dari panjang judul, bukan diketik.

**Cara berpikir.** Baris tengah adalah judul dengan `-- ` di depannya dan ` --` di
belakangnya, yang menambah enam karakter. Jadi panjang border harus `len(title)+6`
karakter. Buat baris tanda hubung sepanjang itu dengan `strings.Repeat`, dan buat baris
tengah dengan `fmt.Sprintf`.

**Solusi yang dikerjakan.**

```go
package main

import (
	"fmt"
	"strings"
)

func main() {
	title := "INVENTORY"

	border := strings.Repeat("-", len(title)+6)
	middle := fmt.Sprintf("-- %s --", title)

	fmt.Println(border)
	fmt.Println(middle)
	fmt.Println("Inside text goes here")
	fmt.Println(middle)
	fmt.Println(border)
}
```

Run ini memakai `title := "INVENTORY"`.

Output:

    ---------------
    -- INVENTORY --
    Inside text goes here
    -- INVENTORY --
    ---------------

Ubah `title` menjadi `"SHOP"` dan border-nya memendek. Itulah sebabnya kamu memakai
`len(title)`, bukan menghitung tanda hubung secara manual.

**Kesalahan umum.**

- Menulis jumlah tanda hubung secara langsung. Tantangannya adalah menghitung panjang
  dari `len(title)`.
- Menulis `strings.Repeat("-", len(title)) + 6`, dengan `+ 6` di luar tanda kurung. Itu
  menambahkan angka 6 ke string, yang menghasilkan error `mismatched types`.
- Memakai judul dengan huruf beraksen. `len` menghitung byte, jadi border-nya terlalu
  panjang. Bab 12 menjelaskan alasannya.

## Selesai?

Sekarang kamu bisa mencari, mengganti, memformat, dan mengonversi teks. Bab terakhir
Bagian 3 — **Mendapatkan input** — membuat pengguna bisa mengetik nilai, yang tiba
sebagai string untuk dirapikan dan dikonversi.
